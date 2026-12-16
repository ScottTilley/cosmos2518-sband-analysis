# Cosmos 2518: A closer look at the modulation

**Scott Tilley, AScT | 16 December 2026**

[Return to the investigation](../README.md)

The continuing investigation of the unusual S-band signal from Cosmos 2518 has led to an unexpected revision of my understanding of its modulation. What was originally identified as BPSK now appears to be a waveform belonging to the MSK family.

## 1. An unexpected discovery

While investigating the relationship between the recurring service information and the spacecraft's transmission schedule [1], I wanted to establish the precise timings of the interruptions in the S-band signal independently of the digital decoder.

This led me back to STRF, the satellite radio tracking software originally developed by Cees Bassa. While working on improvements to my fork of STRF [2], including the frequency handling of squared PSK signals and the rendering of large spectrograms, an interesting feature became apparent.

Rather than the single spectral line expected when squaring a BPSK signal, two distinct lines were present, separated by approximately 8 kHz when expressed on the original RF frequency scale. Both followed the Doppler curve of Cosmos 2518.

![STRF spectrogram of the Cosmos 2518 S-band signal](images/cosmos2518_strf_msk.webp)

*Figure 1. STRF spectrogram of the squared S-band signal from Cosmos 2518, showing the two Doppler tracks separated by approximately 8 kHz on the RF-referenced frequency scale.*

## 2. Why two spectral lines matter

Daniel Estévez describes this phenomenon in his analysis of the S-band telemetry from the Blue Ghost Mission 1 lunar lander [3].

Unlike conventional BPSK, squaring an MSK waveform produces two spectral lines. Their separation in the squared signal is equal to the symbol rate. For the 16,000-baud Cosmos 2518 signal, this corresponds to the observed separation of 8 kHz on the RF-referenced frequency scale.

This provided a compelling explanation for the observations and prompted me to reconsider the original BPSK identification.

## 3. Testing the hypothesis

I subsequently replaced the BPSK demodulator in SatDump with an FSK demodulator operating at 16,000 symbols per second. The custom Cosmos 2518 decoder was able to acquire the resulting bitstream directly, bypassing the differential decoding previously required with the BPSK demodulator.

The same synchronization markers, frame structure and valid 128-bit service information were recovered.

![Live SatDump decoding with the FSK demodulator and direct input mode](images/cosmos2518_satdump_fsk.webp)

*Figure 2. Live reception of Cosmos 2518 using the FSK demodulator in SatDump, showing successful decoder acquisition and 803 valid service fields.*

The combination of the spectral evidence and successful FSK demodulation strongly supports identifying the signal as an MSK-family waveform. Its precise pulse shaping remains to be determined.

The original findings concerning the channel coding, interleaving, synchronization and service information remain valid.

Interestingly, it was the investigation of the timing of the signal, rather than its modulation, that ultimately led to this discovery.

## 4. SatDump decoder patch

The [original SatDump FSK input patch](satdump-fsk-input.patch) adds a selectable direct-symbol input mode to the existing Cosmos 2518 plugin, while preserving differential mode as the default for the earlier BPSK pipeline. It also displays the selected input mode in the decoder interface.

The FSK pipeline uses `fsk_demod` at 16,000 symbols/s and passes its demodulated symbols to the existing decoder with the following parameters:

```json
{
    "soft_metrics": false,
    "direct_symbols": true
}
```

The patch is relative to the SatDump source checkout containing the installed Cosmos 2518 plugin. See the [original installation instructions](../satdump/README.md). The full patch also modifies the existing experimental `pipelines/cosmos2518_msk_live.json` file; if that file is not already installed, apply the C++ portion only and configure an FSK pipeline with the parameters above.

From the SatDump source directory, with the patch downloaded to `/path/to/satdump-fsk-input.patch`:

```bash
git apply --check --exclude='pipelines/cosmos2518_msk_live.json' /path/to/satdump-fsk-input.patch
git apply --exclude='pipelines/cosmos2518_msk_live.json' /path/to/satdump-fsk-input.patch
cmake --build build --target cosmos2518_support -j2
```

## References

- [1] Tilley, S., *Cosmos 2518: A clock tied to the orbit*, 12 December 2026. https://github.com/ScottTilley/cosmos2518-sband-analysis/tree/main/ma_clock
- [2] Tilley, S., STRF satellite radio tracking toolkit, fork of Cees Bassa's original project. https://github.com/ScottTilley/strf
- [3] Estévez, D., *BGM-1 Doppler during the lunar landing*, 5 March 2025. https://destevez.net/2025/03/bgm-1-doppler-during-the-lunar-landing/
