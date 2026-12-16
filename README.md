# Cosmos 2518: A signal that kept transmitting

**Scott Tilley, AScT | 9 December 2026**

**Update (12 December 2026): [Cosmos 2518: A clock tied to the orbit](ma_clock/README.md)**

**Update (14 December 2026): [Meridian and Tundra: What a spacecraft says about itself](/tty_identifiers/README.md)**

**Update (16 December 2026): [Cosmos 2518: A closer look at the modulation](MSK/README.md)**

[Decoder source and installation](satdump/README.md) · [Analysis and regression results](analysis/README.md) · [Original technical figures](images/)

An unusual S-band emission from Russia’s second Tundra spacecraft offers a glimpse into the structure of a radio link whose contents remain concealed. The investigation began with a question about the health of a satellite constellation and evolved into an exercise in recovering an undocumented digital waveform.

## 1. Russia’s Tundra constellation

Tundra (14F142) is the highly elliptical orbit component of Russia’s Integrated Space System, EKS, also known as Kupol. Its principal role is missile-launch detection using infrared sensors, with a reported additional strategic communications and battle-management function. The spacecraft occupy approximately 12-hour Molniya-type orbits, spending much of each revolution high above the Northern Hemisphere. Bart Hendrickx’s February 2021 article in The Space Review provides a detailed account of the spacecraft, its development and its dual mission [1].

Six Tundra spacecraft were launched between 2015 and 2022. In chronological order they are Cosmos 2510, 2518, 2541, 2546, 2552 and 2563. The latter four form the apparently operational group in my observations. Their characteristic X-band emissions include what I believe to be a data downlink and a communications transponder. The precise purpose of either emission is inferred, not established from decoded traffic.

## 2. A constellation not necessarily in decline

At the end of 2025, Pavel Podvig questioned whether Russia’s space-based early-warning system remained operational, based on changes in orbital behaviour. I examined the apogee longitudes of the four newer spacecraft and noticed that they had begun moving westward in concert around September 2025. This suggested a deliberate change rather than independent failures. Their familiar radio emissions persisted and visual observations were consistent with stable spacecraft attitude.

On January 1, 2026, Podvig revisited his earlier conclusion, citing both my observations and Jonathan McDowell’s orbital analysis [2]. Anatoly Zak also discusses the EKS network and its operational context [3]. These observations support continued spacecraft operation, but do not independently demonstrate that all four early-warning payloads are functioning normally.

## 3. The exception: Cosmos 2518

Launched on May 25, 2017, Cosmos 2518 (2017-027A; NORAD 42719) is one of the older Tundras and is no longer following the same orbital pattern as the four newer spacecraft. Yet it continues to exhibit its X-band transponder emission. What particularly distinguishes it in my observations is a narrow S-band signal near 2211 MHz, not observed on the other Tundras. That signal became the subject of this investigation.

## 4. From radio signal to digital structure

The signal was received using a bladeRF and SatDump, with nominal tuning at 2211.020 MHz. It was originally identified as binary phase-shift keyed (BPSK), transmitting 16,000 symbols per second. Subsequent observations support an [MSK-family waveform](MSK/README.md). With one coded bit per symbol, the channel rate is 16 kbit/s; after the identified rate-½ error-correction code, the nominal information rate is 8 kbit/s. The original capture contained 39,452,141 soft decisions, or roughly 41.1 minutes of signal.

Instead of beginning with a presumed packet format, I examined the soft-decision stream for repeatable structure. Differential decoding revealed recurrent timing on a 640 ms grid. Further examination of relationships between the bits led to a 384-symbol interleaving interval and a constraint-length-seven convolutional code. Deinterleaving and Viterbi decoding transformed a seemingly random stream into a reproducible data representation. The result was confirmed against an independent acquisition, rather than being accepted solely because it looked plausible.

## 5. Parallels in Russian communications literature

A particularly interesting reference is a paper in the 2023 volume by D. G. Pantenkov, V. P. Litvinenko and A. N. Glushkov, “Signal-code constructions and structure of signals radio lines of satellite communication” [4]. The paper presents model satellite links with a rate-½, K=7 convolutional code, the 133/171 octal generator pair, block interleaving, synchronization markers and periodic service information. It also describes a 384-bit interleaving block in one example and a 640 ms superframe in another. Those are notable parallels, but the examples use different rates and arrangements. Specifically, the 384-bit example uses a 16 × 24 matrix for the request/calling channel, while the 640 ms example describes a different spacecraft-to-subscriber superframe. They are not a specification of the Cosmos 2518 emission, and the matching numbers do not establish a common protocol.

Another useful comparison is the Russian Meteor-M Low Rate Picture Transmission (LRPT) system. Its publicly implemented SatDump decoder uses Viterbi decoding, differential coding in supported modes and interleaving in applicable variants [5]. Meteor LRPT uses quadrature modulation and CCSDS-style framing and Reed–Solomon coding; Cosmos 2518 has its own observed structure. The similarity lies in the communications engineering building blocks, not the data format or purpose.

## 6. An organized stream, not necessarily a series of messages

Once the channel coding had been removed, the data could be organized into recurring 640-byte decoder records. Sixteen records constitute a 10.24-second service cycle: fourteen ordinary records (E957), followed by two special records (1958 and 16A8). These identifiers refer to the observed pre-descrambling representation. The alignment is repeatable, but need not correspond to discrete messages at the application layer. The data may simply be a continuous information stream with service information inserted periodically.

![Signal specifications and soft-decision distribution](images/cosmos2518_signal_specifications.png)

*Figure 1. Receive-side signal specifications and soft-decision distribution from the original recording. The nominal tuning and receiver settings are not absolute transmitter measurements.*

## 7. What the signal revealed

The next breakthrough came from studying invariant regions within the special records. A short linear recurrence accounted for their apparent scrambling, and a 13-stage linear feedback shift register (LFSR) was recovered. Applying the candidate mask exposed repeated zero regions and a structured service field. The mask phase recurs every 640 ms; the physical mechanism responsible for the recurrence is not yet known. The transformation has been directly validated in the static service records over bytes 3–635 inclusive. Its application to the ordinary records remains a candidate descrambling operation; bytes 0–2 and 636–639 are preserved without descrambling. The operation removes a deterministic scrambling layer, not cryptographic protection.

The 16A8 record contains a 128-bit field recovered from complementary repetition-coded patterns. It consists of 96 invariant bits, an 11-bit field behaving as a counter, and 21 further invariant bits. The counter advances by one per 10.24-second service cycle. Its meaning, and that of the fixed fields, remains unidentified.

The other special record led to the identification of an independently recognizable 384-symbol synchronization marker. It provides a reliable reference for the interleaver grid, before Viterbi decoding. Its spacing varies by a block around the nominal service period, in a repeatable three-cycle pattern. The marker’s synchronization utility is resolved; it is not an ordinary convolutionally encoded data block.

## 8. The bulk channel: likely encrypted

Removing the channel coding and candidate scrambling mask did not make the bulk ordinary data intelligible. It did, however, allow its statistical properties to be studied separately from the service information. Across two independent acquisitions, approximately 4.45 million payload bytes (35.6 million bits) were examined. Entropy was 7.999909 and 7.999921 bits per byte respectively, bit balance was almost exactly 50%, and successive-record agreement was essentially what would be expected from independent random bits. Compression produced no reduction. No duplicate aligned 128-bit blocks were found among 274,140 tested blocks.

Taken together, these properties are strongly consistent with ciphertext or cryptographically generated filler. Encryption is the leading hypothesis, but neither a cipher nor the underlying content has been identified. Even if the stream carries meaningful encrypted data, it need not contain complete discrete messages. It could be a continuous protected communications channel, a telemetry or payload stream, or an idle channel filled with cryptographic data.

The distinction is important: the physical synchronization, coding and recurring service structure are observable and experimentally supported. The actual information conveyed by the bulk channel is not. Nor does the analysis establish a connection between this signal and the X-band transponder, or demonstrate that the missile-warning payload itself is active.

![Transmission architecture and bulk-channel statistics](images/cosmos2518_big_picture_rev3.png)

*Figure 2. Revision 3 overview of the recovered transmission structure, service information and bulk-channel statistical evidence.*

![Experimental decoder derivation](images/cosmos2518_decoding_derivation_rev3.png)

*Figure 3. Revision 3 summary of the experimental derivation and independent synchronization verification.*

## 9. A decoder for continued observation

To make the investigation repeatable, the experimental analysis was translated into a custom SatDump decoder. Earlier versions produced the 640-byte records from live observations. The latest update incorporates independent marker recognition, separate Viterbi processing around the marker, candidate descrambling, and extraction of the structured service fields. It retains the original record output for comparison and preserves the raw synchronization symbols separately. Unavailable marker-region data are explicitly flagged rather than presented as valid decoded information.

The standalone regression test of the updated implementation recovered 3,841 legacy records identical to the previous 41-minute decode, 240 synchronization markers and 240 valid service fields. The latest decoder also handles either differential polarity: a subsequent soft-decision recording that initially failed acquisition now produces 138 records, eight markers and eight valid service fields. Forcing marker-only acquisition on the same recording produces 125 records and the same eight markers and service fields, with a later acquisition point.

I compiled and ran the corrected plugin in SatDump on my receiving station. Live acquisition was successful, with the decoder reporting inverted differential polarity and valid 128-bit fields. A subsequent 576-record live binary capture was independently descrambled offline: all 36 service records passed the complementary-pair validation, and the counter advanced consecutively from 263 through 298. The cause of the differential polarity inversion is not yet known; ordinary BPSK carrier phase ambiguity alone does not explain it.

![Live COSMOS 2518 S-band decoding in SatDump, showing a locked decoder, the received spectrum and BPSK constellation](images/cosmos2518_satdump_live.png)

*Figure 4. Live operation of the updated COSMOS 2518 decoder in SatDump v1.2.3-63d3cd96c. At the time of this capture, acquisition was locked with inverted differential polarity. The decoder reported 27,320,914 input symbols, 2,629 decoded 640-byte records, 165 synchronization markers and 165 valid 128-bit service fields. The displayed average SNR was 13.449 dB. These are live decoder counters and receiver-reported measurements.*

The plugin includes its own Viterbi implementation and is intended for SatDump commit `63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce` (the GUI identifies itself as v1.2.3-63d3cd96c). It does not decrypt the bulk data. Automatic reacquisition after a subsequent symbol slip or polarity change is not implemented. The native live output sidecars have not yet been independently cross-checked against the standalone outputs.

The [SatDump source and installation guide](satdump/README.md) and [regression results and analysis notes](analysis/README.md) are included in this repository.

## 10. What remains to be learned

The significance of Cosmos 2518 is that an off-station spacecraft, often considered no longer part of the operational early-warning constellation, is demonstrably still transmitting an organized digital signal. The signal is distinguishable from those observed on the four newer Tundras. Its synchronization and coding have been recovered, periodic service information can be extracted, and much of the ordinary stream behaves as expected of protected data. What the spacecraft is doing with that link, and why it differs from its siblings, remain open questions. Continued observation may clarify whether its characteristics change over time or under different spacecraft conditions.

## References

- [1] Bart Hendrickx, “EKS: Russia’s space-based missile early warning system,” The Space Review, 8 February 2021. https://www.thespacereview.com/article/4121/1

- [2] Pavel Podvig, “Russian early-warning satellites may not be dead yet,” Russian Nuclear Forces, 1 January 2026. https://russianforces.org/blog/2026/01/russian_early-warning_satellit.shtml

- [3] Anatoly Zak, “EKS network design,” RussianSpaceWeb. https://www.russianspaceweb.com/eks-network.html

- [4] D. G. Pantenkov, V. P. Litvinenko and A. N. Glushkov, “Signal-code constructions and structure of signals radio lines of satellite communication,” Bulletin of Voronezh State Technical University, 19(5), 44–58 (2023). DOI: 10.36622/VSTU.2023.19.5.006. https://journals.rcsi.science/1729-6501/article/view/431988 (DOI: 10.36622/VSTU.2023.19.5.006)

- [5] SatDump, Meteor LRPT decoder source. https://github.com/SatDump/SatDump/blob/63d3cd96c44134e2d4a47220fb5f53d60bbdb6ce/plugins/meteor_support/meteor/module_meteor_lrpt_decoder.cpp

- [6] Tilley, Cosmos 2518 observation and analysis records, revision 3 graphics and decoder update regression notes, 9 December 2026. Figures reproduced from the original analysis files; see [analysis notes](analysis/README.md).
