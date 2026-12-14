#!/usr/bin/env python3
"""Serves the web build to other devices on the same network: python tools/serve_web.py build/web/bin [page]

It uses https, as browsers only allow VR and some other features on secure pages. The certificate is made here, so each
device warns about it once. Anyone on the network can open the page while this runs.
"""
import http.server
import shutil
import socket
import ssl
import subprocess
import sys
from pathlib import Path

PORT = 8443


def find_openssl():
    git = shutil.which("git")
    beside_git = [Path(git).resolve().parents[1] / "usr/bin/openssl.exe"] if git else []
    for path in [shutil.which("openssl"), *beside_git]:
        if path and Path(path).exists():
            return str(path)
    sys.exit("openssl wasn't found. It comes with Git for Windows, so install.bat adds it.")


def find_address():
    # Nothing is sent; this only asks which of our addresses faces the network
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        try:
            probe.connect(("192.0.2.1", 9))
            return probe.getsockname()[0]
        except OSError:
            sys.exit("This computer isn't on a network.")


def make_certificate(folder, address):
    folder.mkdir(parents=True, exist_ok=True)
    certificate, key = folder / f"{address}.pem", folder / f"{address}.key"
    if not (certificate.exists() and key.exists()):
        subprocess.run([find_openssl(), "req", "-x509", "-newkey", "rsa:2048", "-nodes", "-days", "365",
                        "-subj", "/CN=CppTemplate", "-addext", f"subjectAltName=IP:{address}",
                        "-keyout", str(key), "-out", str(certificate)], check=True, capture_output=True)
    return certificate, key


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    folder = Path(sys.argv[1]).resolve()
    page = sys.argv[2] if len(sys.argv) > 2 else ""
    address = find_address()
    certificate, key = make_certificate(folder.parent / "certificate", address)
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.load_cert_chain(certificate, key)

    def handler(*args):
        return http.server.SimpleHTTPRequestHandler(*args, directory=str(folder))

    server = http.server.ThreadingHTTPServer((address, PORT), handler)
    server.socket = context.wrap_socket(server.socket, server_side=True, do_handshake_on_connect=False)
    print(f"Open https://{address}:{PORT}/{page} on a device on the same network (Ctrl+C to stop).")
    print("It will warn that the page isn't trusted, as the certificate was made here: choose to go on.", flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
