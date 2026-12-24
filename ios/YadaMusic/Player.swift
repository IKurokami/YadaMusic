import AVFoundation
import MediaPlayer
import Observation
import UIKit

@MainActor @Observable
final class Player: NSObject, AVAudioPlayerDelegate {
    var library = Library()
    var queue = PlaybackQueue()
    private(set) var speed: Float = 1
    private(set) var playing = false
    private(set) var loaded = false
    private(set) var loadError: String?
    private(set) var importProgress: (done: Int, total: Int)?
    var message: String?

    @ObservationIgnored private var audio: AVAudioPlayer?
    @ObservationIgnored private var resumeAfterInterruption = false
    @ObservationIgnored private var systemArtwork: MPMediaItemArtwork?
    @ObservationIgnored private var checkpointTask: Task<Void, Never>?
    @ObservationIgnored private var loading = false
    private let writer = DispatchQueue(label: "YadaMusic.Storage", qos: .utility)
    private var stoppedAt: Double = 0

    var current: Track? {
        guard let id = queue.current?.trackID else { return nil }
        return library.tracks.first { $0.id == id }
    }

    var elapsed: Double { playing ? (audio?.currentTime ?? stoppedAt) : stoppedAt }

    func load() async {
        guard !loaded, !loading else { return }
        loading = true
        defer { loading = false }
        loadError = nil
        do {
            let (saved, resume) = try await Task.detached {
                let disk = Storage.local
                let library = try disk.load(Library.self, from: disk.libraryURL) ?? Library()
                let state = (try? disk.load(ResumeState.self, from: disk.resumeURL)) ?? ResumeState()
                return (library, state)
            }.value
            library = saved
            queue = resume.queue
            let valid = Set(library.tracks.map(\.id))
            for id in Set(queue.items.map(\.trackID)).subtracting(valid) { queue.remove(trackID: id) }
            speed = resume.speed
            if current?.id == resume.queue.current?.trackID { stoppedAt = resume.position }
            // Restoring a paused item must not take the audio session from another app.
            registerSystemControls()
            loaded = true
        } catch {
            loadError = error.localizedDescription
        }
    }

    func saveLibrary(removing folder: URL? = nil) {
        guard loaded else { return }
        let snapshot = library
        writer.async {
            do {
                try Storage.local.save(snapshot, to: Storage.local.libraryURL)
                if let folder { try FileManager.default.removeItem(at: folder) }
            } catch {
                Task { @MainActor in self.message = error.localizedDescription }
            }
        }
    }

    func checkpoint() {
        guard loaded else { return }
        let snapshot = ResumeState(queue: queue, position: elapsed, speed: speed)
        writer.async {
            do { try Storage.local.save(snapshot, to: Storage.local.resumeURL) }
            catch { Task { @MainActor in self.message = error.localizedDescription } }
        }
    }

    func importAudio(_ urls: [URL]) async {
        guard importProgress == nil else { return }
        importProgress = (0, urls.count)
        defer { importProgress = nil }
        var hashes = Set(library.tracks.map(\.digest))
        var issues: [String] = []
        for (offset, url) in urls.enumerated() {
            do {
                if let track = try await MediaFiles.shared.importAudio(url, existing: hashes) {
                    hashes.insert(track.digest)
                    library.tracks.insert(track, at: 0)
                    if offset % 10 == 0 { saveLibrary() }
                } else {
                    issues.append(url.lastPathComponent + " · " + String(localized: "Already imported"))
                }
            } catch {
                issues.append(url.lastPathComponent + " · " + error.localizedDescription)
            }
            importProgress = (offset + 1, urls.count)
        }
        saveLibrary()
        if !issues.isEmpty { message = issues.joined(separator: "\n") }
    }

    func favorite(_ track: Track) {
        guard let index = library.tracks.firstIndex(where: { $0.id == track.id }) else { return }
        library.tracks[index].favorite.toggle()
        saveLibrary()
    }

    func remove(_ track: Track) {
        let wasCurrent = current?.id == track.id
        let continuePlaying = playing && queue.upcoming.contains { $0.trackID != track.id }
        queue.remove(trackID: track.id)
        library.remove(track)
        if wasCurrent { switchItem(play: continuePlaying) }
        else { queueChanged() }
        saveLibrary(removing: track.folder)
    }

    func start(_ tracks: [Track], at index: Int = 0) {
        guard tracks.indices.contains(index) else { return }
        queue.start(tracks.map(\.id), at: index)
        switchItem(play: true)
    }

    func enqueue(_ track: Track, next: Bool) {
        queue.insert(track.id, next: next)
        queueChanged()
    }

    func jump(to item: QueueItem) {
        queue.select(item)
        switchItem(play: true)
    }

    func next(automatic: Bool = false) {
        if queue.advance(automatic: automatic) { switchItem(play: true) }
        else if automatic { switchItem(play: false) }
    }

    func previous(forceSkip: Bool = false) {
        if !forceSkip && elapsed > 3 { seek(0); return }
        queue.previous()
        switchItem(play: true)
    }

    func seek(_ seconds: Double) {
        guard let track = current, seconds.isFinite else { return }
        stoppedAt = max(0, min(seconds, track.duration - 0.01))
        audio?.currentTime = stoppedAt
        updateSystem()
        checkpoint()
    }

    func setSpeed(_ value: Float) {
        speed = value
        audio?.rate = value
        updateSystem()
        checkpoint()
    }

    func toggle() {
        if playing { pause() } else { play() }
    }

    private func switchItem(play shouldPlay: Bool) {
        checkpointTask?.cancel()
        resumeAfterInterruption = false
        audio?.stop()
        audio = nil
        systemArtwork = nil
        playing = false
        stoppedAt = 0
        if shouldPlay { play() }
        else { pause() }
    }

    func play() {
        guard !playing, let song = current else { return }
        do {
            let session = AVAudioSession.sharedInstance()
            try session.setCategory(.playback, mode: .default)
            try session.setActive(true)
            if audio == nil {
                let player = try AVAudioPlayer(contentsOf: song.audioURL)
                player.enableRate = true
                player.delegate = self
                player.currentTime = stoppedAt < player.duration ? stoppedAt : 0
                audio = player
                if song.hasCover, let image = UIImage(contentsOfFile: song.coverURL(small: false).path) {
                    systemArtwork = MPMediaItemArtwork(boundsSize: image.size) { _ in image }
                }
            }
            audio?.rate = speed
            guard audio?.play() == true else { throw MediaError.invalidAudio }
            playing = true
            if library.recentlyPlayed.first != song.id {
                library.heard(song.id)
                saveLibrary()
            }
            updateSystem()
            checkpoint()
            checkpointTask?.cancel()
            checkpointTask = Task { [weak self] in
                while !Task.isCancelled {
                    do { try await Task.sleep(for: .seconds(20)) } catch { return }
                    self?.checkpoint()
                }
            }
        } catch {
            pause()
            message = error.localizedDescription
        }
    }

    func pause(deactivate: Bool = true) {
        checkpointTask?.cancel()
        audio?.pause()
        stoppedAt = elapsed
        playing = false
        resumeAfterInterruption = false
        if deactivate {
            try? AVAudioSession.sharedInstance().setActive(false, options: .notifyOthersOnDeactivation)
        }
        updateSystem()
        checkpoint()
    }

    nonisolated func audioPlayerDidFinishPlaying(_ player: AVAudioPlayer, successfully flag: Bool) {
        Task { @MainActor in
            guard player === audio, playing else { return }
            if flag { next(automatic: true) }
            else { pause(); message = MediaError.invalidAudio.localizedDescription }
        }
    }

    nonisolated func audioPlayerDecodeErrorDidOccur(_ player: AVAudioPlayer, error: Error?) {
        Task { @MainActor in
            guard player === audio else { return }
            pause()
            message = error?.localizedDescription ?? MediaError.invalidAudio.localizedDescription
        }
    }
}

extension Player {
    private func updateSystem() {
        let center = MPRemoteCommandCenter.shared()
        center.nextTrackCommand.isEnabled = queue.canAdvance
        guard let song = current, audio != nil else {
            MPNowPlayingInfoCenter.default().nowPlayingInfo = nil
            return
        }
        var info: [String: Any] = [
            MPMediaItemPropertyTitle: song.title,
            MPMediaItemPropertyArtist: song.artist,
            MPMediaItemPropertyAlbumTitle: song.album,
            MPMediaItemPropertyPlaybackDuration: song.duration,
            MPNowPlayingInfoPropertyElapsedPlaybackTime: elapsed,
            MPNowPlayingInfoPropertyPlaybackRate: playing ? speed : Float(0),
            MPNowPlayingInfoPropertyDefaultPlaybackRate: speed
        ]
        info[MPMediaItemPropertyArtwork] = systemArtwork
        MPNowPlayingInfoCenter.default().nowPlayingInfo = info
    }

    func queueChanged() {
        updateSystem()
        checkpoint()
    }

    private func registerSystemControls() {
        let commands = MPRemoteCommandCenter.shared()
        bind(commands.playCommand) { $0.play() }
        bind(commands.pauseCommand) { $0.pause() }
        bind(commands.togglePlayPauseCommand) { $0.toggle() }
        bind(commands.nextTrackCommand) { $0.next() }
        bind(commands.previousTrackCommand) { $0.previous() }
        commands.changePlaybackPositionCommand.addTarget { @Sendable [weak self] event in
            guard let change = event as? MPChangePlaybackPositionCommandEvent else { return .commandFailed }
            let seconds = change.positionTime
            Task { @MainActor in self?.seek(seconds) }
            return .success
        }

        let center = NotificationCenter.default
        _ = center.addObserver(forName: AVAudioSession.interruptionNotification, object: nil, queue: .main) {
            [weak self] note in
            let raw = note.userInfo?[AVAudioSessionInterruptionTypeKey] as? UInt
            let options = note.userInfo?[AVAudioSessionInterruptionOptionKey] as? UInt ?? 0
            Task { @MainActor in
                guard let self, let raw, let type = AVAudioSession.InterruptionType(rawValue: raw) else { return }
                if type == .began {
                    let wasPlaying = self.playing
                    self.pause(deactivate: false)
                    self.resumeAfterInterruption = wasPlaying
                } else {
                    let resume = self.resumeAfterInterruption
                    self.resumeAfterInterruption = false
                    if resume && AVAudioSession.InterruptionOptions(rawValue: options).contains(.shouldResume) {
                        self.play()
                    }
                }
            }
        }
        _ = center.addObserver(forName: AVAudioSession.routeChangeNotification, object: nil, queue: .main) {
            [weak self] note in
            guard let raw = note.userInfo?[AVAudioSessionRouteChangeReasonKey] as? UInt,
                  raw == AVAudioSession.RouteChangeReason.oldDeviceUnavailable.rawValue else { return }
            Task { @MainActor in self?.pause() }
        }
    }

    private nonisolated func bind(_ command: MPRemoteCommand, action: @escaping @MainActor (Player) -> Void) {
        command.addTarget { [weak self] _ in
            guard let self else { return .commandFailed }
            Task { @MainActor in action(self) }
            return .success
        }
    }
}
