import SwiftUI

struct NewPlaylistButton: View {
    @Environment(Player.self) private var player
    @State private var showing = false
    @State private var name = ""
    var track: Track?
    var onCreate: () -> Void = {}

    var body: some View {
        Button("New playlist", systemImage: "plus") { name = ""; showing = true }
            .alert("New playlist", isPresented: $showing) {
                TextField("Name", text: $name)
                Button("Cancel", role: .cancel) {}
                Button("Create") {
                    let title = name.trimmingCharacters(in: .whitespacesAndNewlines)
                    let playlist = Playlist(name: title, tracks: track.map { [$0.id] } ?? [])
                    player.library.playlists.insert(playlist, at: 0)
                    player.saveLibrary()
                    onCreate()
                }
                .disabled(name.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty)
            }
    }
}

struct AddToPlaylist: View {
    @Environment(Player.self) private var player
    @Environment(\.dismiss) private var dismiss
    let track: Track

    var body: some View {
        NavigationStack {
            List {
                NewPlaylistButton(track: track) { dismiss() }
                ForEach(player.library.playlists) { list in
                    let added = list.tracks.contains(track.id)
                    Button {
                        guard let index = player.library.playlists.firstIndex(where: { $0.id == list.id }) else { return }
                        player.library.playlists[index].tracks.append(track.id)
                        player.saveLibrary()
                        dismiss()
                    } label: {
                        Label(list.name, systemImage: added ? "checkmark" : "music.note.list")
                    }
                    .disabled(added)
                }
            }
            .navigationTitle("Add to playlist")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
            }
        }
        .presentationDetents([.medium, .large])
    }
}

struct PlaylistPicker: View {
    @Environment(Player.self) private var player
    @Environment(\.dismiss) private var dismiss
    let playlistID: UUID
    @State private var selection: Set<UUID> = []
    @State private var query = ""

    var body: some View {
        NavigationStack {
            List(player.library.tracks.filter { query.isEmpty || $0.matches(query) }, selection: $selection) {
                TrackLabel(track: $0)
            }
            .environment(\.editMode, .constant(.active))
            .overlay {
                if player.library.tracks.isEmpty {
                    ContentUnavailableView {
                        Label("No songs", systemImage: "music.note")
                    } actions: {
                        ImportButton()
                    }
                }
            }
            .searchable(text: $query)
            .navigationTitle("Edit songs")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } }
                ToolbarItem(placement: .confirmationAction) {
                    Button("Done") {
                        if let index = player.library.playlists.firstIndex(where: { $0.id == playlistID }) {
                            let kept = player.library.playlists[index].tracks.filter(selection.contains)
                            let new = selection.subtracting(kept)
                            let appended = player.library.tracks.map(\.id).filter(new.contains)
                            player.library.playlists[index].tracks = kept + appended
                            player.saveLibrary()
                        }
                        dismiss()
                    }
                }
            }
            .onAppear {
                selection = Set(player.library.playlists.first { $0.id == playlistID }?.tracks ?? [])
            }
        }
    }
}
