# Analysis and regression notes

[Return to the investigation](../README.md)

## Evidence from the recordings

The original capture comprises 39,452,141 signed soft decisions at 16,000 symbols/s (41 min 5.76 s). The shorter capture is an earlier subset. Independent later observations supplied channel-decoded binary records and a short inverted-polarity diagnostic capture.

| Item | Observation |
| --- | --- |
| Physical modulation | BPSK, 16 ksps |
| Interleaver | 384-symbol repeating grid |
| Nominal convolutional code | Rate 1/2, K=7, octal 133/171 |
| Decoder record | 640 bytes, 640 ms |
| Recurring service cycle | 16 records, 10.24 s |
| Marker | 384 symbols, recognizable independently of Viterbi decoding |
| Candidate scrambling layer | 13-stage LFSR, mask verified on the static record |
| Service field | 128 bits: 96 fixed, 11 counter-like, 21 fixed |

The marker establishes a usable physical synchronization reference. Its transmitter-side purpose beyond synchronization is not known. The recovered counter advances once per service cycle; its semantic purpose is unknown. The 640-byte alignment need not be the beginning of an application-layer message.

## Standalone C++ regression

The included, unchanged polarity-fix decoder was freshly compiled with `g++ -std=c++17 -O3` and run against the available recordings.

| Recording | Records | Markers | Valid service fields | Polarity |
| --- | ---: | ---: | ---: | --- |
| Original short | 587 | 36 | 36 | Normal |
| Original 41-minute capture | 3,841 | 240 | 240 | Normal |
| Independent inverted diagnostic | 138 | 8 | 8 | Inverted |
| Independent inverted diagnostic, marker-only | 125 | 8 | 8 | Inverted |

The full 41-minute legacy output matched the earlier offline output byte-for-byte. The later observer-side live plugin locked in inverted mode. A 576-record live `.frames640` file contained 504 ordinary records and 36 of each special type; independent offline Python descrambling recovered 36 valid fields with consecutive counter candidates 263–298.

The machine-readable [regression results](regression-results.json) include SHA-256 identifiers for the inputs and the legacy outputs. The source recordings are not distributed in this repository. These identifiers support future comparison, but reproducing these exact tests requires access to the original captures.

## Independent post-decoding analysis

The earlier Python [descrambler](cosmos2518_descramble.py) is retained as a reference implementation. It operates on legacy records and does not know the native decoder's marker availability mask. Use it for the documented static-field validation, not as a replacement for the native mask-aware output.

```bash
python3 -m pip install numpy
python3 cosmos2518_descramble.py /path/to/legacy.frames640 output.descrambled640
python3 bulk_statistics.py /path/to/output.descrambled640
```

The bulk-statistics script examines only ordinary records with the descrambled `0000` identifier, and selects bytes 52–635 inclusive. Its statistics are descriptive tests, not a cryptographic proof. The original two-acquisition study used 3,361 and 4,254 ordinary records, respectively. It measured byte entropy 7.999909 and 7.999921 bits per byte; one-bit fractions 49.9992% and 50.0117%; successive-record agreement 50.0073% and 50.0219%. Compression did not reduce the bulk data. Encryption and cryptographically generated filler remain plausible; neither has been identified conclusively.

## Figures

The three original technical sheets are included unchanged in [`images/`](../images/). They represent the analysis before the final live polarity correction. Their synchronization conclusion remains applicable; the live validation and remaining software limitations are documented here.
