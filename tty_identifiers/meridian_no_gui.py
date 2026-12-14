#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0
# Adapted from the archived Meridian TTY GNU Radio receiver, Taylor Bates (KN4QGM).
"""Headless equivalent of meridtty_2.grc; GNU Radio 3.10."""
import math
import signal
from threading import Event
from gnuradio import analog, blocks, digital, filter, gr, network
from gnuradio.filter import firdes
from gnuradio.fft import window

SAMPLE_RATE = 48000
BAUD = 50
SHIFT = 20000
AUDIO_CENTER = 10200
AUDIO_PORT = 7355
BIT_HOST = "127.0.0.1"
BIT_PORT = 10000
AVERAGE = 400


class meridian_no_gui(gr.top_block):
    def __init__(self):
        super().__init__("Meridian 50 baud TTY receiver", catch_exceptions=True)
        self.source = network.udp_source(gr.sizeof_short, 1, AUDIO_PORT,
                                        0, 1472, False, False, False)
        self.convert = blocks.short_to_float(1, 32768)
        self.translate = filter.freq_xlating_fir_filter_fcc(
            1, [1], AUDIO_CENTER, SAMPLE_RATE)
        self.low = filter.fir_filter_ccf(1, firdes.low_pass(
            1, SAMPLE_RATE, 10500, 100, window.WIN_HAMMING, 6.76))
        self.high = filter.fir_filter_ccf(1, firdes.high_pass(
            1, SAMPLE_RATE, 9500, 100, window.WIN_HAMMING, 6.76))
        self.demod = analog.quadrature_demod_cf(
            SAMPLE_RATE / (2 * math.pi * (SHIFT / 2)))
        self.average = blocks.moving_average_ff(AVERAGE, 1.0 / AVERAGE, 4000, 1)
        self.clock = digital.clock_recovery_mm_ff(
            SAMPLE_RATE / BAUD, 0.25 * 0.175**2, 0.5, 0.175, 0.005)
        self.slicer = digital.binary_slicer_fb()
        self.diff = digital.diff_decoder_bb(2, digital.DIFF_DIFFERENTIAL)
        self.sink = network.udp_sink(gr.sizeof_char, 1, BIT_HOST, BIT_PORT,
                                     0, 50, False)
        self.connect(self.source, self.convert, self.translate, self.low,
                     self.high, self.demod, self.average, self.clock,
                     self.slicer, self.diff, self.sink)


def main():
    done = Event()
    def stop(*_):
        done.set()
    signal.signal(signal.SIGINT, stop)
    signal.signal(signal.SIGTERM, stop)
    tb = meridian_no_gui()
    tb.start()
    print(f"Audio UDP :{AUDIO_PORT} -> bits {BIT_HOST}:{BIT_PORT}; Ctrl-C to stop", flush=True)
    try:
        done.wait()
    finally:
        tb.stop()
        tb.wait()


if __name__ == "__main__":
    main()
