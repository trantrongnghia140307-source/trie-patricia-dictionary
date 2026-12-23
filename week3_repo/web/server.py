import json
import subprocess
import threading
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ENGINE_EXE = ROOT / "web_engine.exe"
INDEX_HTML = Path(__file__).resolve().parent / "index.html"


class CppEngine:
    def __init__(self) -> None:
        self.lock = threading.Lock()
        self.proc = subprocess.Popen(
            [str(ENGINE_EXE)],
            cwd=str(ROOT),
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True,
            bufsize=1,
        )
        assert self.proc.stdout is not None
        ready_line = self.proc.stdout.readline()
        self.startup_data = json.loads(ready_line)

    def command(self, cmd: str) -> dict:
        with self.lock:
            assert self.proc.stdin is not None and self.proc.stdout is not None
            self.proc.stdin.write(cmd + "\n")
            self.proc.stdin.flush()
            resp = self.proc.stdout.readline()
            return json.loads(resp)


engine = CppEngine()


class Handler(BaseHTTPRequestHandler):
    def _send_json(self, data: dict, status: int = 200) -> None:
        body = json.dumps(data).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self) -> None:
        parsed = urllib.parse.urlparse(self.path)
        if parsed.path == "/" or parsed.path == "/index.html":
            html = INDEX_HTML.read_bytes()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(html)))
            self.end_headers()
            self.wfile.write(html)
        elif parsed.path == "/api/benchmark":
            self._send_json(engine.startup_data.get("benchmark", {}))
        elif parsed.path == "/api/query":
            qs = urllib.parse.parse_qs(parsed.query)
            q = qs.get("q", [""])[0].replace("\n", " ").strip()
            self._send_json(engine.command(f"QUERY {q}"))
        elif parsed.path == "/api/tree":
            qs = urllib.parse.parse_qs(parsed.query)
            words = qs.get("words", [""])[0].replace(",", " ").replace("\n", " ").strip()
            self._send_json(engine.command(f"TREE {words}"))
        else:
            self.send_error(404)

    def log_message(self, format: str, *args) -> None:
        pass


if __name__ == "__main__":
    server = ThreadingHTTPServer(("127.0.0.1", 8080), Handler)
    print("Trie Web Demo running at http://127.0.0.1:8080 (Press Ctrl+C to stop)")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()
        engine.proc.terminate()
