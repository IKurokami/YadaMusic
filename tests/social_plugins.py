"""Exercise the compiled x64 social modules via the real public plugin ABI.

Pass the output directory of plugins/native/build-social.cmd.
Uses public YouTube discussion metadata only. Discord sharing remains off.
"""
from ctypes import (CDLL, CFUNCTYPE, Structure, POINTER, c_char_p, c_double, c_int,
                    c_void_p, c_uint32, c_float, memmove, sizeof)
from pathlib import Path
import sys
import threading

Query = CFUNCTYPE(c_uint32, c_void_p, c_char_p, c_void_p, c_uint32)
Send = CFUNCTYPE(c_int, c_void_p, c_char_p, c_char_p, c_char_p, c_double)
Wake = CFUNCTYPE(None, c_void_p)
Job = CFUNCTYPE(None, c_void_p, Wake, c_void_p)
Background = CFUNCTYPE(c_int, c_void_p, Job, c_void_p)


class Event(Structure):
    _fields_ = [('size', c_uint32), ('abi', c_uint32), ('name', c_char_p), ('target', c_char_p),
                ('context', c_void_p), ('query', Query), ('send', Send), ('draw', c_void_p),
                ('width', c_float), ('height', c_float), ('hover', c_float), ('press', c_float),
                ('seconds', c_double), ('background', Background)]


values = {b'track.videoId': b'N2TO4oRHD30', b'setting.share': b'Off', b'setting.replies': b'On'}
rows, threads = [], []
changed = threading.Event()


@Query
def query(ctx, key, out, size):
    v = values.get(key, b'')
    if size > len(v) and out:
        memmove(out, v + b'\0', len(v) + 1)
    return len(v) + 1 if v else 0


@Send
def send(ctx, op, label, text, number):
    rows.append((op, label, text, int(number)))
    return 1


@Wake
def wake(ctx):
    changed.set()


@Background
def background(ctx, job, data):
    task = threading.Thread(target=job, args=(data, wake, None))
    threads.append(task)
    task.start()
    return 1


def call(name, target=''):
    rows.clear()
    event = Event(sizeof(Event), 1, name.encode(), target.encode(), None, query, send,
                  None, 950, 720, 0, 0, 0, background)
    entry(event)


def load_page():
    changed.clear()
    call('panel')
    assert changed.wait(30), 'no wake after network completion'
    call('panel')
    count = sum(r[0] == b'item' for r in rows)
    assert count, [r[1] for r in rows if r[0] == b'status']
    print(count, 'public messages', flush=True)


for folder in ['native-discord', 'native-youtube-comments']:
    dll = CDLL(str(Path(sys.argv[1], folder, 'plugin.dll').resolve()))
    entry = dll.YadaPluginV1
    entry.argtypes = [POINTER(Event)]
    entry.restype = None
    call('startup')
    call('views')
    if folder == 'native-discord':
        assert [row[0] for row in rows] == [b'panel.available']
        call('panel')
        assert not threads and any(r[1] == b'Sharing is off' for r in rows)
        call('panel.action', '1')
        assert rows[0][0] == b'settings'
    else:
        assert rows[0][0] == b'sidebar.comments'
        call('activate', rows[0][1].decode())
        assert rows[0][0] == b'panel.open'
        load_page()
        values[b'panel.ui'] = b'2'
        call('views')
        assert rows[0][0] == b'sidebar.symbol.comments'
        call('panel')
        assert rows[0][0] == b'track.header'
        assert [r[1] for r in rows if r[0] == b'tab'] == [b'Top', b'Newest']
        authors = [r for r in rows if r[0] == b'byline']
        assert authors and len(authors) == sum(r[0] == b'post' for r in rows)
        print(len(authors), 'authors,', sum(r[2].startswith(b'https://') for r in authors), 'photos')
        reply = next(r[3] for r in rows if r[0] == b'foot' and r[3] >= 100)
        call('panel.action', '1000')
        call('panel')
        assert any(r[0] == b'post.expanded' and r[3] == 1000 for r in rows)
        del values[b'panel.ui']
        call('panel.action', str(reply))
        load_page()
        values[b'panel.ui'] = b'2'
        call('panel')
        assert any(r[0] == b'section' for r in rows)
        del values[b'panel.ui']
        call('panel.action', '4')
        call('panel')
        assert any(r[0] == b'item' for r in rows)
        call('panel.action', '6')
        load_page()
        call('panel.action', '2')
        load_page()
        call('panel.action', '3')
        call('panel')
        values[b'track.videoId'] = b'W7V2cM-Cn7k'
        values[b'track.title'] = b'Second song'
        call('track')
        load_page()
        assert any(r[0] == b'header' and b'Second song' in r[2] for r in rows)
        values[b'track.videoId'] = b'MLfG0Ga7Rj8'
        call('track')
        changed.clear()
        call('panel')
        assert changed.wait(30)
        call('panel')
        assert not any(r[0]==b'item' for r in rows)
        assert any(r[0]==b'status' and b'unavailable' in r[1] for r in rows)
        values[b'track.videoId'] = b''
        call('track')
        call('panel')
        assert not any(r[0] == b'item' for r in rows)
    call('shutdown')
    for t in threads:
        t.join(30)
        assert not t.is_alive()
    print(folder, 'OK', flush=True)
