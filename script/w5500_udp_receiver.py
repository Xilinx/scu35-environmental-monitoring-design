#!/usr/bin/env python3

# Copyright (c) 2025 - 2026 Advanced Micro Devices Inc.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.

import argparse
import socket
import struct
import datetime as _dt
import csv
import os
import sys
import signal
from typing import Optional

def parse_args():
    p = argparse.ArgumentParser(
        description=(
            "Listen for UDP packets from a W5500 sender.\n"
            "Supports:\n"
            "  - legacy: 4 bytes => two uint16 (temp, humidity), big-endian\n"
            "  - extended: 24 bytes => f32 temp_degc, f32 hum_perrh, f32 temp_degf, f32 hygro_temp, f64 celsius (big-endian)"
        )
    )
    p.add_argument("-b", "--bind", default="0.0.0.0", help="Bind address (default: 0.0.0.0)")
    p.add_argument("-p", "--port", type=int, default=5000, help="UDP port to listen on (default: 5000)")
    p.add_argument("--scale", type=float, default=100.0,
                   help="Legacy mode: divide raw uint16 integers by this to print human units (default: 100.0)")
    p.add_argument("--csv", type=str, default="", help="Optional path to append CSV logs")
    p.add_argument("--units", type=str, default="C,%RH",
                   help="Comma-separated units for temp and humidity displays")
    return p.parse_args()

def open_csv(path: str):
    if not path:
        return None, None
    f = open(path, "a", newline="")
    w = csv.writer(f)
    # Only write header if new file
    try:
        if os.stat(path).st_size == 0:
            w.writerow([
                "timestamp","sender_ip","sender_port","format",
                "temp_degc","hum_perrh","temp_degf","hygro_temp","celsius",
                "legacy_temp_raw","legacy_hum_raw"
            ])
            f.flush()
    except FileNotFoundError:
        pass
    return f, w

def pretty(x: Optional[float], ndigits=3):
    return "" if x is None else f"{x:.{ndigits}f}"

def main():
    args = parse_args()
    units = [u.strip() for u in args.units.split(",")]
    if len(units) < 2:
        units = ["", ""]

    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    sock.bind((args.bind, args.port))

    csv_file, csv_writer = open_csv(args.csv)

    print(f"Listening on {args.bind}:{args.port}. Press Ctrl+C to stop.")

    def _cleanup(*_):
        print("\nStopping.")
        try:
            if csv_file:
                csv_file.close()
        finally:
            sys.exit(0)

    signal.signal(signal.SIGINT, _cleanup)

    while True:
        data, addr = sock.recvfrom(2048)
        ts = _dt.datetime.now().isoformat(timespec="seconds")

        temp_degc = hum_perrh = temp_degf = hygro_temp = celsius = None
        legacy_temp_raw = legacy_hum_raw = None
        fmt = None

        if len(data) >= 24:
            try:
                temp_degc, hum_perrh, temp_degf, hygro_temp, celsius = struct.unpack("!ffffd", data[:24])
                fmt = "extended"
            except struct.error:
                pass  # fall through to try legacy
        if fmt is None and len(data) >= 4:
            try:
                legacy_temp_raw, legacy_hum_raw = struct.unpack("!HH", data[:4])
                fmt = "legacy"
                # Derive human-friendly values using --scale
                temp_degc = legacy_temp_raw / args.scale
                hum_perrh = legacy_hum_raw / args.scale
                temp_degf = temp_degc * 9.0/5.0 + 32.0
                # hygro_temp, celsius remain None in legacy mode
            except struct.error:
                fmt = "unknown"

        if fmt == "extended":
            print(f"{ts} {addr[0]}:{addr[1]}  degC={pretty(temp_degc)}{units[0]}  RH={pretty(hum_perrh)}{units[1]}  degF={pretty(temp_degf)}  hygroT={pretty(hygro_temp)}{units[0]}  celsius64={pretty(celsius)}{units[0]}")
        elif fmt == "legacy":
            print(f"{ts} {addr[0]}:{addr[1]}  degC={pretty(temp_degc)}{units[0]}  RH={pretty(hum_perrh)}{units[1]}  (legacy)")
        else:
            print(f"{ts} from {addr[0]}:{addr[1]} - {len(data)} bytes (unrecognized) hex={data.hex()}")

        if csv_writer and fmt in ("extended","legacy"):
            csv_writer.writerow([
                ts, addr[0], addr[1], fmt,
                temp_degc, hum_perrh, temp_degf, hygro_temp, celsius,
                legacy_temp_raw, legacy_hum_raw
            ])
            csv_file.flush()

if __name__ == "__main__":
    main()
