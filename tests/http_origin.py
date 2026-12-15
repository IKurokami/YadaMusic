"""Local fault-injection origin for real WinHTTP + Media Foundation integration tests."""
import http.server
import pathlib
import re
import subprocess
import sys
import threading
import time

audio = (pathlib.Path(sys.argv[1]).parent / 'test-signals/Sweep.m4a').read_bytes()
pattern = bytes(range(251))
sample = pattern * 37000

class Origin(http.server.BaseHTTPRequestHandler):
    dropped = False

    def handle(self):
        try:
            super().handle()
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            # A cancelled range may close before a new HTTP request is sent.
            pass

    def log_message(self, *args):
        pass

    def do_GET(self):
        try:
            if self.path == '/stall':
                time.sleep(2)
            if self.path == '/expired':
                self.send_error(403)
                return
            data = audio if self.path == '/audio.m4a' else sample
            mime = 'audio/mp4' if data is audio else 'application/octet-stream'
            query = self.headers.get('Range', '')
            ranged = re.fullmatch(r'bytes=(\d+)-(\d+)', query) if self.path != '/whole' else None
            start, end = 0, len(data)-1
            if ranged:
                start, end = map(int, ranged.groups())
                end = min(end, len(data)-1)
                self.send_response(206)
                if self.path == '/bad':
                    start += 5
                self.send_header('Content-Range', f'bytes {start}-{end}/{len(data)}')
            else:
                self.send_response(200)
            self.send_header('Content-Length', str(end-start+1))
            self.send_header('Content-Type', mime)
            self.send_header('ETag', '"test-file"')
            self.end_headers()
            if self.path == '/interrupt' and not Origin.dropped:
                Origin.dropped = True
                self.wfile.write(data[start:start+1200])
                self.close_connection = True
                return
            for i in range(start, end+1, 9831):
                self.wfile.write(data[i:min(end+1,i+9831)])
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            pass

with http.server.ThreadingHTTPServer(('127.0.0.1', 0), Origin) as server:
    threading.Thread(target=server.serve_forever, daemon=True).start()
    result = subprocess.run([sys.argv[1], 'http://127.0.0.1:' + str(server.server_port)], timeout=32)
    server.shutdown()
    sys.exit(result.returncode)
