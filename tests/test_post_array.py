import http.server
import socketserver
import struct
import subprocess
import threading
from urllib.parse import parse_qs, urlparse


class Handler(http.server.BaseHTTPRequestHandler):
    seen = {}

    def do_POST(self):
        length = int(self.headers.get("Content-Length", "0"))
        body = self.rfile.read(length)
        parsed = urlparse(self.path)
        query = parse_qs(parsed.query)

        self.__class__.seen = {
            "method": self.command,
            "path": parsed.path,
            "query": query,
            "body": body,
            "content_type": self.headers.get("Content-Type"),
        }

        self.send_response(207)
        self.send_header("Content-Type", "text/plain")
        self.end_headers()
        self.wfile.write(b"server-ok")

    def log_message(self, fmt, *args):
        return


def main():
    usage_missing = subprocess.run(
        ["./post_array"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert usage_missing.returncode != 0
    assert "Usage: post_array ENDPOINT_URL" in usage_missing.stdout

    usage_extra = subprocess.run(
        ["./post_array", "a", "b"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert usage_extra.returncode != 0
    assert "Usage: post_array ENDPOINT_URL" in usage_extra.stdout

    with socketserver.TCPServer(("127.0.0.1", 0), Handler) as server:
        thread = threading.Thread(target=server.handle_request, daemon=True)
        thread.start()
        endpoint = f"http://127.0.0.1:{server.server_address[1]}/postbox"
        completed = subprocess.run(
            ["./post_array", endpoint],
            capture_output=True,
            text=True,
            check=False,
        )
        thread.join(timeout=5)

    assert completed.returncode == 0, completed.stderr
    assert "server-ok" in completed.stdout, completed.stdout
    assert "HTTP status: 207" in completed.stdout, completed.stdout
    assert completed.stdout.index("server-ok") < completed.stdout.index("HTTP status: 207"), completed.stdout

    seen = Handler.seen
    assert seen.get("method") == "POST", seen
    assert seen.get("path") == "/postbox", seen
    assert seen.get("query") == {"shape": ["3,4"], "dtype": ["float32"]}, seen

    body = seen.get("body")
    assert body is not None, seen
    assert len(body) == 48, len(body)
    assert struct.unpack("=12f", body) == tuple(float(i) for i in range(12))

    assert not seen.get("content_type"), seen


if __name__ == "__main__":
    main()
