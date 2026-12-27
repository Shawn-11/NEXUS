import time
import socket
import json
import psutil
import shutil
from http.server import BaseHTTPRequestHandler, HTTPServer

PORT = 8765

psutil.cpu_percent(interval=None)


def get_local_ip():
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
            s.connect(("8.8.8.8", 80))
            return s.getsockname()[0]
    except OSError:
        return "127.0.0.1"


def get_stats():
    memory = psutil.virtual_memory()
    battery = psutil.sensors_battery()
    storage = shutil.disk_usage("/")

    return {
        "cpu": round(psutil.cpu_percent(interval=None), 1),
        "ram": round(memory.percent, 1),
        "battery": round(battery.percent, 1) if battery else -1,
        "storage": round(storage.free / (1024 ** 3), 1),
        "charging": int(battery.power_plugged) if battery else 0
    }


class NexusHandler(BaseHTTPRequestHandler):

    def do_GET(self):
        if self.path != "/stats":
            self.send_error(404)
            return

        data = json.dumps(get_stats()).encode("utf-8")

        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def log_message(self, format, *args):
        pass


if __name__ == "__main__":
    ip = get_local_ip()

    print("=" * 45)
    print("NEXUS MAC COMPANION V0.9.0")
    print("=" * 45)
    print(f"Mac IP: {ip}")
    print(f"Port: {PORT}")
    print(f"Endpoint: http://{ip}:{PORT}/stats")
    print("Waiting for NEXUS...")
    print("Press Ctrl+C to stop.")
    print("=" * 45)

    server = HTTPServer((ip, PORT), NexusHandler)

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nNEXUS companion stopped.")
    finally:
        server.server_close()
