# SPDX-License-Identifier: GPL-3.0-only
"""Export an offline YadaMusic deck set with FFmpeg. No third-party Python modules needed."""
import argparse
import json
import subprocess
import tempfile
from pathlib import Path


def metadata(project, duration):
    def escape(value):
        return ''.join(('\\' if c in '\\;#=\n' else '') + c for c in value)

    lines = [';FFMETADATA1', 'title=' + escape(project['title']),
             'artist=' + escape(' × '.join(deck['artist'] for deck in project['decks']))]
    scenes = project['scenes']
    for (start, name), (end, _) in zip(scenes, scenes[1:] + [[duration, '']]):
        if not 0 <= start < end <= duration:
            raise ValueError('Section times must increase within the track duration')
        lines.extend(['[CHAPTER]', 'TIMEBASE=1/1000', f'START={round(1000*start)}',
                      f'END={round(1000*end)}', 'title=' + escape(name)])
    return '\n'.join(lines) + '\n'


def render(options, work):
    project = json.loads(options.set.read_text(encoding='utf-8'))
    count, fps = len(project['frames']), project['fps']
    duration = count / fps
    samples = count * (48000 // fps)
    info = work / 'deck-metadata.txt'
    info.write_text(metadata(project, duration), encoding='utf-8')
    print(f'{count} frames at {fps} fps, {duration:.3f} seconds', flush=True)
    if options.master:
        # Require a lossless master that matches the deck clock, including the tail.
        params = json.loads(subprocess.check_output([
            'ffprobe', '-v', 'error', '-select_streams', 'a:0', '-show_entries',
            'stream=sample_rate,channels,duration', '-of', 'json', options.master]))['streams'][0]
        if (int(params['sample_rate']) != 48000 or params['channels'] != 2
                or abs(float(params['duration']) * 48000 - samples) > 1):
            raise ValueError('Master must match the timeline length and be 48 kHz stereo')
        audio = ['-i', options.master]
        processing = []
    else:
        raw = work / 'deck-mix.f32'
        with raw.open('wb') as out:
            subprocess.run([options.player, '--deck-audio', options.set], stdout=out, check=True)
        if raw.stat().st_size != samples * 8:
            raise ValueError('Truncated audio pass')
        audio = ['-f', 'f32le', '-ar', '48000', '-ac', '2', '-i', raw]
        processing = ['-af', 'volume=-1.5dB,alimiter=limit=0.84:level=0:latency=1']
    codec = (['h264_nvenc', '-preset', 'p5', '-tune', 'hq', '-rc', 'vbr', '-cq', '17', '-b:v', '0']
             if options.nvenc else ['libx264', '-preset', 'veryfast', '-crf', '16'])
    result = work / 'deck-video.mp4'
    command = [
        'ffmpeg', '-hide_banner', '-nostdin', '-loglevel', 'warning', '-nostats',
        '-stats_period', '5', '-progress', 'pipe:1', '-f', 'rawvideo',
        '-pix_fmt', 'bgra', '-video_size', '1920x1080', '-framerate', str(fps),
        '-i', 'pipe:0', *audio, '-f', 'ffmetadata', '-i', info,
        '-map', '0:v:0', '-map', '1:a:0', '-map_metadata', '2', '-map_chapters', '2',
        '-vf', 'scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p',
        '-color_primaries', 'bt709', '-color_trc', 'bt709', '-colorspace', 'bt709',
        '-c:v', *codec, '-g', str(2*fps), '-profile:v', 'high',
        *processing, '-c:a', 'aac', '-b:a', '320k', '-ar', '48000', '-movflags', '+faststart', result]
    # Pipe BGRA directly into the encoder. Do not write uncompressed video to disk.
    with subprocess.Popen([options.player, '--deck-video', options.set], stdout=subprocess.PIPE) as app:
        try:
            subprocess.run(command, stdin=app.stdout, check=True)
        finally:
            app.stdout.close()
    if app.returncode:
        raise RuntimeError(f'Deck video failed ({app.returncode})')
    actual = subprocess.check_output(['ffprobe', '-v', 'error', '-select_streams', 'v:0',
                                      '-show_entries', 'stream=nb_frames', '-of', 'csv=p=0', result])
    if int(actual) != count:
        raise ValueError('Incomplete video pass')
    result.rename(options.output)
    print(options.output, flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('set', type=Path, help='deck project JSON')
    parser.add_argument('output', type=Path, help='new MP4 file')
    parser.add_argument('--player', required=True, type=Path, help='path to YadaMusic.exe')
    parser.add_argument('--master', type=Path, help='optional 48 kHz master FLAC or WAV')
    parser.add_argument('--nvenc', action='store_true', help='use NVIDIA H.264 encoding')
    args = parser.parse_args()
    if args.output.exists():
        parser.error('Output already exists. Specify a new MP4 path.')
    args.player = args.player.resolve()
    with tempfile.TemporaryDirectory(dir=args.output.parent) as temporary:
        render(args, Path(temporary))
