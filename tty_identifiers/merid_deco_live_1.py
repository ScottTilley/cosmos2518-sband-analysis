#!/usr/bin/env python3
"""Collect complete 50-bit TTY frames from GNU Radio's unpacked binary UDP stream.

The 13-bit receiver sync includes the first three bits of the unknown B1 octet.
The framer makes no assumptions about spacecraft identifiers or XOR redundancy.
"""
import argparse
import csv
from collections import deque
from datetime import datetime, timezone
from pathlib import Path
import socket
import time

HOST = "127.0.0.1"
PORT = 10000
FRAME_BITS = 50
SYNC = tuple(int(b) for b in "1111111111000")


class Framer:
    def __init__(self):
        self.window = deque(maxlen=FRAME_BITS)

    def feed(self, data):
        """Accept one byte per decoded bit, retain alignment across datagrams."""
        for bit in data:
            if bit not in (0, 1):
                self.window.clear()
                continue
            self.window.append(bit)
            if len(self.window) == FRAME_BITS:
                frame = tuple(self.window)
                if frame[:len(SYNC)] == SYNC:
                    yield frame


def self_test():
    # Synthetic framing fixtures only; not independent RF observations.
    def make_frame(octets):
        return bytes([1] * 10 + [int(b) for v in bytes.fromhex(octets)
                                for b in f"{v:08b}"])
    first = make_frame("17 41 40 50 52")
    second = make_frame("17 42 46 53 57")
    f = Framer()
    assert list(f.feed(first[:13])) == []  # no incomplete sync-only frames
    assert list(f.feed(first[13:49])) == []
    assert list(f.feed(first[49:] + second[:8])) == [tuple(first)]
    assert list(f.feed(second[8:])) == [tuple(second)]
    assert list(Framer().feed(bytes([0, 1, 0]) + first + second)) == [tuple(first), tuple(second)]
    assert list(Framer().feed(first[:25] + bytes([255]) + first[25:])) == []
    print("PASS: complete frames, arbitrary alignment, split packets, consecutive frames, invalid input")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--host", default=HOST)
    p.add_argument("--port", type=int, default=PORT)
    p.add_argument("--output", type=Path, default=None)
    p.add_argument("--self-test", action="store_true")
    args = p.parse_args()
    if args.self_test:
        self_test()
        return
    output = args.output or Path(datetime.now(timezone.utc).strftime("%Y%m%d_%H%M%S_UTC_output.csv"))
    f = Framer()
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.bind((args.host, args.port))
        with output.open("x", newline="") as fp:
            writer = csv.writer(fp)
            writer.writerow(["Timestamp", "Bits", "UTC"])
            fp.flush()
            print(f"Listening on {args.host}:{args.port}; logging to {output}", flush=True)
            try:
                while True:
                    data, _ = sock.recvfrom(65535)
                    now = time.time_ns()
                    utc = datetime.fromtimestamp(now / 1e9, timezone.utc).isoformat(timespec="milliseconds")
                    for frame in f.feed(data):
                        bits = " ".join(map(str, frame))
                        writer.writerow([now // 1_000_000_000, bits, utc])
                        fp.flush()
                        print(f"{utc}  {''.join(map(str, frame))}", flush=True)
            except KeyboardInterrupt:
                print("\nStopped.")


if __name__ == "__main__":
    main()
