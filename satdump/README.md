# COSMOS 2518 SatDump support

[Return to the investigation](../README.md)

This is an experimental receive-only channel decoder. The C++ implementation here is the same source as the polarity-fix version tested on the observer's receiving station. It is not an upstream SatDump release or a decryptor.

## Compatibility

- SatDump commit `63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce` (GUI v1.2.3-63d3cd96c; `git describe`: `1.2.0-800-g63d3cd96c`).
- Linux, C++17 and the normal SatDump build dependencies.
- Other versions and platforms have not been tested.
- The plugin uses its own Viterbi implementation, not the upstream METEOR LRPT module.

## Standalone offline test

From the `satdump` directory of this repository:

```bash
g++ -std=c++17 -O3 test_decoder.cpp -o cosmos2518_test
./cosmos2518_test /path/to/recording.soft output.frames640
```

Input is signed 8-bit soft decisions at one value per BPSK symbol. The default uses hard-decision path metrics; `--soft` enables experimental confidence-weighted metrics. `--marker-sync` forces acquisition using the 384-symbol marker instead of the default sparse reference with marker fallback. Start-up discards and acquisition latency mean output counts need not match the total recording duration exactly.

## Install into SatDump

Use a separate SatDump source checkout to avoid disturbing a working installation. Follow the [upstream build instructions](https://github.com/SatDump/SatDump/tree/63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce) to install dependencies. From the `satdump` directory in this repository:

```bash
SATDUMP="$HOME/SatDump-cosmos2518"
git clone https://github.com/SatDump/SatDump.git "$SATDUMP"
git -C "$SATDUMP" checkout 63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce
bash install_source.sh "$SATDUMP"
cmake -S "$SATDUMP" -B "$SATDUMP/build"
cmake --build "$SATDUMP/build" -j2
```

For an already configured and compiled checkout at that commit, run the installer with its actual path and rebuild only the new target after reconfiguring:

```bash
cmake -S "$SATDUMP" -B "$SATDUMP/build"
cmake --build "$SATDUMP/build" --target cosmos2518_support -j2
```

The fresh-install script refuses to overwrite an existing plugin or either pipeline. If upgrading an existing COSMOS 2518 plugin, back up its source and built library first, then replace the plugin source with the contents of `cosmos2518_support/` and rebuild the target. Existing live pipeline settings can be retained.

Start the locally built UI from its build directory. If using a fresh build, ensure the required resource/configuration links are present according to upstream instructions.

```bash
cd "$SATDUMP/build"
./satdump-ui
```

Select **COSMOS 2518 S-Band - Full Decoder** in Recorder. Tune to the observed signal near 2211 MHz and apply Doppler correction as needed. The pipeline configures BPSK, 16 ksps and a receiver RRC alpha of 0.35. The sample rate, PLL bandwidth, gain and external reference depend on the receiving setup; the sample-rate value in the JSON is a default, not a measured RF parameter. A separate offline pipeline accepts input level `soft`.

## Output files

In the plugin, all sidecar names append their extension to the full `.frames640` filename.

| Suffix | Representation |
| --- | --- |
| `.frames640` | 640-byte legacy records, packed MSB-first, before candidate descrambling. Contains provisional Viterbi estimates in marker regions; not authoritative there. |
| `.frames640.descrambled640` | 640-byte records with separately decoded surrounding segments and the candidate LFSR mask applied over offsets 3–635. Unavailable bits are zero-filled. |
| `.frames640.valid640` | 640-byte availability mask per record: 1 means a bit is available, 0 means unavailable. Not a CRC or correctness guarantee. |
| `.frames640.special384` | 48-byte packed differential marker, polarity normalized, per detected marker. |
| `.frames640.special.csv` | Zero-based input symbol index and marker Hamming distance. |
| `.frames640.service128` | 16-byte recovered service field per valid complementary-pair record. |
| `.frames640.service.csv` | Zero-based record index, pair-encoding validity, counter candidate and field hex if valid. |
| `.frames640.input.soft` | Original signed 8-bit soft decisions received by the module, captured for subsequent analysis. |

The standalone executable writes the first seven files, but does not duplicate its input soft file.

In Hobbits, use a binary raster width of 5,120 bits for the 640-byte records, 128 bits for the service fields, and 384 bits for the markers. The mask must be consulted before interpreting zero-filled marker regions.

## Known limitations

- No automatic reacquisition following a post-lock symbol slip or differential polarity change.
- Decoder records are repeatable formatting intervals, not proven application-layer packets.
- No CRC-based record certification, no cipher identification, and no decryption.
- Scrambling status of the first three and final four bytes is unknown.
- The latest native live sidecars have not been independently checked; the legacy live record file has passed offline service-field validation.
- The public fresh-install wrapper is newly prepared from the earlier installer; it has not been exercised in a full SatDump build in this environment.

See [regression notes](../analysis/README.md) for measured results.
