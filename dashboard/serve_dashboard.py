#!/usr/bin/env python3
"""SENSECLOUD local dashboard server fixed to the Azure-CORS-approved port."""
import functools
import http.server
import pathlib
import sys

root = pathlib.Path(sys.argv[1]).resolve()
pid_file = pathlib.Path(sys.argv[2])

class NoCacheHandler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0")
        self.send_header("Pragma", "no-cache")
        self.send_header("Expires", "0")
        super().end_headers()

handler = functools.partial(NoCacheHandler, directory=str(root))
server = http.server.ThreadingHTTPServer(("127.0.0.1", 8000), handler)
server.daemon_threads = True

try:
    pid_file.write_text(str(__import__("os").getpid()), encoding="utf-8")
    server.serve_forever(poll_interval=0.4)
finally:
    server.server_close()
    try:
        pid_file.unlink(missing_ok=True)
    except OSError:
        pass
