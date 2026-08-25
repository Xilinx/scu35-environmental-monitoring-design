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
import time
import threading
import collections
import sys
import signal
import math
import matplotlib.pyplot as plt
from matplotlib.ticker import FormatStrFormatter

PAYLOAD_SIZE = 25  # bytes
FMT = "!ffffdB"    # degC, %RH, degF, hygro_temp, celsius(double), ALS(u8)

def parse_args():
    p = argparse.ArgumentParser(description="UDP plotter receiver for 25-byte packets: !ffffdB (big-endian).")
    p.add_argument("-b", "--bind", default="0.0.0.0", help="Bind address (default: 0.0.0.0)")
    p.add_argument("-p", "--port", type=int, default=5000, help="UDP port to listen on (default: 5000)")
    p.add_argument("--window", type=int, default=600, help="Number of recent points to keep/display (default: 600)")
    p.add_argument("--interval", type=int, default=200, help="Animation interval in ms (default: 200)")
    p.add_argument("--title", default="W5500 UDP Plotter (25-byte)", help="Window title")
    return p.parse_args()

class UdpReader(threading.Thread):
    def __init__(self, bind, port):
        super().__init__(daemon=True)
        self.bind = bind
        self.port = port
        self.queue = collections.deque(maxlen=10000)
        self._stop = threading.Event()

    def stop(self):
        self._stop.set()

    def run(self):
        sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        sock.bind((self.bind, self.port))
        while not self._stop.is_set():
            try:
                data, addr = sock.recvfrom(2048)
                ts = time.time()
                if len(data) >= PAYLOAD_SIZE:
                    try:
                        degC, rh, degF, hygroT, c64, als = struct.unpack(FMT, data[:PAYLOAD_SIZE])
                        self.queue.append({
                            "t": ts, "src": addr,
                            "degC": degC, "rh": rh, "degF": degF, "hygroT": hygroT,
                            "celsius": c64, "als": als
                        })
                    except struct.error:
                        pass
            except OSError:
                break

def main():
    args = parse_args()

    # Series buffers (rolling window)
    x = collections.deque(maxlen=args.window)
    degC = collections.deque(maxlen=args.window)    # ThermoCouple C
    degF = collections.deque(maxlen=args.window)    # TempCouple F
    hygroT = collections.deque(maxlen=args.window)  # Hygro Temp C
    rh = collections.deque(maxlen=args.window)      # %RH
    als = collections.deque(maxlen=args.window)     # ALS 0..255

    start_time = time.time()
    reader = UdpReader(args.bind, args.port)
    reader.start()

    # One figure with FOUR subplots
    fig, (ax1, ax2, ax3, ax4) = plt.subplots(4, 1, sharex=True, figsize=(12, 10))
    try:
        fig.canvas.manager.set_window_title(args.title)
    except Exception:
        pass
    fig.suptitle(args.title)

    # 1) TempCouple F
    ax1.set_ylabel("TempCouple F")
    ax1.grid(True, linestyle="--", linewidth=0.5, alpha=0.5)
    ln_degF, = ax1.plot([], [], label="TempCouple F", linewidth=1.8)
    ax1.legend(loc="upper left")
    ax1.yaxis.set_major_formatter(FormatStrFormatter('%.2f'))

    # 2) ThermoCouple C & Hygro Temp C
    ax2.set_ylabel("°C")
    ax2.grid(True, linestyle="--", linewidth=0.5, alpha=0.5)
    ln_degC,   = ax2.plot([], [], label="ThermoCouple C", linewidth=1.8)
    ln_hygroT, = ax2.plot([], [], label="Hygro Temp C",  linewidth=1.8)
    ax2.legend(loc="upper left")
    ax2.yaxis.set_major_formatter(FormatStrFormatter('%.2f'))

    # 3) %RH
    ax3.set_ylabel("%RH")
    ax3.grid(True, linestyle="--", linewidth=0.5, alpha=0.5)
    ln_rh,  = ax3.plot([], [], label="%RH", linewidth=1.8)
    ax3.legend(loc="upper left")
    ax3.yaxis.set_major_formatter(FormatStrFormatter('%.2f'))

    # 4) ALS (0..255)
    ax4.set_xlabel("Time (s)")
    ax4.set_ylabel("ALS (0..255)")
    ax4.grid(True, linestyle="--", linewidth=0.5, alpha=0.5)
    ln_als, = ax4.plot([], [], label="ALS", linewidth=1.8)
    ax4.legend(loc="upper left")
    ax4.yaxis.set_major_formatter(FormatStrFormatter('%.2f'))

    # Graceful exit
    def handle_sigint(sig, frame):
        reader.stop()
        plt.close(fig)
        sys.exit(0)
    signal.signal(signal.SIGINT, handle_sigint)

    def drain_queue():
        changed = False
        while reader.queue:
            s = reader.queue.popleft()
            t = s["t"] - start_time
            x.append(t)
            degC.append(s["degC"])
            degF.append(s["degF"])
            hygroT.append(s["hygroT"])
            rh.append(s["rh"])
            als.append(float(s["als"]))
            changed = True
        return changed

    def update_once():
        changed = drain_queue()
        if not changed:
            return

        # Update plots
        ln_degF.set_data(x, degF)
        ln_degC.set_data(x, degC)
        ln_hygroT.set_data(x, hygroT)
        ln_rh.set_data(x, rh)
        ln_als.set_data(x, als)

        if len(x) > 1:
            x0, x1 = x[0], x[-1]
            for ax in (ax1, ax2, ax3, ax4):
                ax.set_xlim(x0, x1)

            # Y-lims per subplot
            fvals = [v for v in list(degF) if v==v]
            if fvals:
                fmin, fmax = min(fvals), max(fvals)
                fpad = 0.05*(fmax - fmin + 1e-6)
                ax1.set_ylim(fmin - fpad, fmax + fpad)

            cvals = [v for v in list(degC)+list(hygroT) if v==v]
            if cvals:
                cmin, cmax = min(cvals), max(cvals)
                cpad = 0.05*(cmax - cmin + 1e-6)
                ax2.set_ylim(cmin - cpad, cmax + cpad)

            rhvals = [v for v in list(rh) if v==v]
            if rhvals:
                rmin, rmax = min(rhvals), max(rhvals)
                rpad = 0.05*(rmax - rmin + 1e-6)
                ax3.set_ylim(max(0.0, rmin - rpad), min(100.0, rmax + rpad))

            alsvals = [v for v in list(als) if v==v]
            if alsvals:
                amin, amax = min(alsvals), max(alsvals)
                apad = 0.05*(amax - amin + 1e-6)
                ax4.set_ylim(max(0.0, amin - apad), min(255.0, amax + apad))

        fig.canvas.draw_idle()

    # Timer loop
    timer = fig.canvas.new_timer(interval=args.interval)
    timer.add_callback(update_once)
    timer.start()

    try:
        while plt.fignum_exists(fig.number):
            plt.pause(args.interval / 1000.0)
    finally:
        reader.stop()

if __name__ == "__main__":
    main()
