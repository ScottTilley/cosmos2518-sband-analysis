# Meridian and Tundra: What a spacecraft says about itself

Scott Tilley, AScT | 13 December 2026

The investigation of an unusual S-band signal from Cosmos 2518 has led me back to a set of observations I began documenting years ago: the X-band TTY beacons of Russia's Meridian communications satellites and the related signalling observed on the EKS/Tundra spacecraft. What had previously been recognizable as a spacecraft-specific signature now appears to contain a numerical identifier.

This is a continuation of [A signal that kept transmitting](../README.md) and [A clock tied to the orbit](../ma_clock/README.md). Both investigations concern information that can be recovered independently of the opaque primary data stream.

## 1. A comparison that did not explain the S-band signal

The starting point for this investigation was not the TTY identifiers themselves. While studying Cosmos 2518, I was struck by the similarity between its X-band communications emission and that of the Meridian spacecraft. My earlier Meridian observations had shown an association between changes in the TTY sequence and transponder channel assignments. This raised a natural question: would the X-band emission or its associated TTY beacon exhibit a corresponding change when the unusual S-band transmission on Cosmos 2518 changed configuration?

I compared the X-band observations with the S-band RF and decoded service records from the observing session of 12–13 December 2026. The S-band transmission exhibited two brief interruptions, each lasting approximately 41 seconds, associated with changes in its service information. The available X-band observations showed no obvious simultaneous transition. Nor did the comparison of the known TTY beacon with the S-band records establish a direct correspondence between their identification fields or their timing.

![Recorded S-band events and X-band observation coverage](images/cosmos2518_cross_band_events.png)

*Figure 1a. Comparison of documented S-band RF interruptions and X-band observations, 12–13 December 2026, UTC. The bars represent recorded carrier activity; the upper X-band trace ends at the FFT capture limit.*

![Early-pass detail of the original S-band and X-band frequency measurements](images/cosmos2518_early_pass_detail.png)

*Figure 1b. Original early-pass comparison from the 12–13 December observing session. The upper panel shows the S-band frequency measurements, the middle panel shows the two X-band tones, and the lower panel summarizes observed carrier activity. Both X-band tones remain visible across the shaded 41-second interruption of the S-band signal.*

The X-band tones continue their smooth frequency evolution through the S-band interruption. No simultaneous change in the decoded TTY sequence was established.

This result was useful in an unexpected way. Rather than continuing to search for a simple timing relationship, I began to consider what the service information itself might describe. The S-band investigation had already demonstrated that structured information could be recovered separately from the opaque bulk data. I returned to the Soviet and Russian engineering literature, then to the historical TTY sequences with a different question: could those apparently arbitrary spacecraft-specific signatures actually encode the spacecraft numbers?

## 2. Service information: a Soviet engineering tradition

In the course of investigating Cosmos 2518, I encountered a recurring concept in Russian technical literature: **служебная информация**, or service information. It describes information needed to organize, identify and interpret a transmission, rather than the primary information being conveyed.

The Soviet radiotelemetry terminology standard GOST 19619-74 formally defined service telemetry information in 1974. Definition 14 includes message separation, addressing, scaling, identification of the measurement program and the operating modes of the transmitting equipment [1]. In the same year, the Academy of Sciences collection *Space Arrow* described scientific measurements in the context of spacecraft orientation, orbital information and onboard time [2]. The earlier Molniya-1 attitude-control paper by Raushenbakh and Tokar provides related historical context for the importance of orbital phase in spacecraft operations [3].

A particularly revealing reference is Bezborodov and Zhakov's 1980 book *Ships of the Space Service*. On page 155, the authors describe a digital telemetry frame divided into service and information sections. The service section carries synchronization, the spacecraft number and the measurement-program number [4]. The important point is that spacecraft identification was explicitly recognized as a service-information function more than four decades ago.

The same architectural distinction appears in the 2017 technical description of the Navigator spacecraft platform, which describes separate service and information sections, synchronization words and a command word [5]. Pantenkov, Litvinenko and Glushkov's 2023 satellite communications paper likewise discusses synchronization, channel coding and periodic service information [6]. Together, these publications document the historical engineering context for the Meridian and Tundra observations.

### The distinction between service information and encryption

Protecting the information carried by a radio link is not necessarily the same as concealing the structure of the link itself. The CCSDS Green Book *The Application of Security to CCSDS Protocols* [22] describes security at several levels of a spacecraft communications system. In simplified terms, the choices can be understood as follows:

| Scope of encryption | Information that may remain accessible without decryption |
|---|---|
| Application or payload | Framing, packet structure and service information |
| Packet or network | Lower-layer framing and selected addressing information |
| Data link | Physical synchronization, channel coding and selected link headers |
| Physical layer (bulk encryption) | RF and modulation characteristics; ordinary digital framing may be concealed |

These are architectural alternatives, not grades of cryptographic strength. Bulk encryption can conceal even the ordinary synchronization and error-correction structure, but requires the cryptographic equipment to provide its own synchronization. Encryption at a higher layer can preserve conventional link acquisition, error correction and some independent handling of service information. For a long-lived spacecraft, the ability to acquire and maintain a communications link and diagnose faults must be weighed against the need to conceal information.

The historical Soviet literature is interesting in this context because it explicitly distinguishes service information from primary information. It is plausible that the readily recoverable service information observed on Cosmos 2518 reflects a similar engineering distinction: the radio system can communicate information about itself independently of the apparently protected primary data. The encryption method and its scope remain unknown.

The Meridian and Tundra TTY observations provide another opportunity to examine this idea. In this case, the question is not how to recover protected communications, but what the openly transmitted service signal says about its source.

## 3. Returning to the TTY beacons

The observations were accumulated over several years using X-band receiving dishes ranging from 60 cm to 1.5 m in diameter. Spacecraft were independently identified throughout the observing campaign using two-line element sets (TLEs) and analysis of the observed Doppler shifts. Their identities were therefore established independently of the numerical interpretation of the TTY beacons.

These sequences are not the product of isolated observations. Over the course of several years, I periodically returned to the beacons, made new recordings and checked the decoded sequences against earlier observations. Each spacecraft retained its own operational TTY identifier, with no changes observed between successive recordings. Newly launched spacecraft added distinct operational identifiers to the growing dataset. Whenever START was observed, its sequence was identical across both spacecraft families. The repeatability of the individual identifiers and the invariance of START support the interpretation of these sequences as persistent spacecraft identification rather than changing operational telemetry.

The TTY signals appear to serve as markers at the lower and upper frequency boundaries of an X-band regenerative transponder. The stronger copy is transmitted near 7500 MHz, with another copy near 7530 MHz. Meridian and the observed EKS/Tundra spacecraft exhibit similar transponder behaviour. Cosmos 2563 is the exception: despite monitoring over the past two to three years, I have not observed it operating this transponder.

Bart Hendrickx, in his 2021 article on EKS, describes the system as combining missile early warning with elements of the strategic communications role previously performed by Molniya-type satellites. He notes that the programme is also referred to as EKSOiBU, the Integrated Space System for Detection and Battle Management, and documents the involvement of NPO Impuls, a developer of automated battle management systems [24]. In light of the similarities between the Meridian and Tundra communications signals, I hypothesize that the observed Tundra X-band transponder serves the battle management communications function of EKS. Its specific role has not been established by the observations alone.

In February 2020 I reported an association between the Meridian TTY beacon and transponder behaviour. Meridian 4 and 7 initially exhibited a common START sequence; their transition to spacecraft-specific sequences occurred close to a change in transponder channel assignment [7]. START is seen at the beginning of most observed transmissions. I have never observed START from Meridian 6 or Cosmos 2518; both have been observed transmitting their individual identifiers directly. The TTY display decoder used for the 2020 observations was developed by KN4QGM.

![Meridian 6 TTY signal in the Gqrx spectrum and waterfall display](images/meridian6_tty_spectrum_waterfall.png)

*Figure 2. Meridian 6 TTY beacon as received around 5 January 2020. The Gqrx spectrum and waterfall display shows the two FSK components, separated by approximately 20 kHz, near 7.500 GHz.*

![Original observed TTY sequences](images/original_tty_observations.png)

*Figure 3. Historical observation table, comprising the common START sequence and twelve spacecraft-specific sequences from the Meridian and EKS/Tundra families.*

At the time, the sequences were useful signatures, but their numerical content was not understood. Revisiting the table during the service-information investigation suggested that START might be useful not only as an indication of an initial operating state, but as a reference against which the other sequences could be interpreted.

### Reception and decoding methodology

The receiver is based on Taylor Bates (KN4QGM)'s GNU Radio flowgraph, *Meridian 50bd, 20kHz TTY demodulator*.

The observed signal and receiver parameters are:

| Parameter | Value |
|---|---|
| RF frequency | Stronger beacon near 7500 MHz; second copy near 7530 MHz; received frequencies vary with Doppler |
| Modulation | Binary frequency-shift keying (2-FSK) |
| Tone separation | Approximately 20 kHz (±10 kHz about the tone midpoint) |
| Symbol rate | 50 baud; 20 ms per symbol |
| Gross binary bit rate | 50 bit/s |
| Receiver coding | Modulo-2 differential decoding, `d[k] = b[k] XOR b[k-1]` |
| Frame length | 50 decoded bits (1 second) |
| Observed leading sequence | Ten consecutive ones |
| Receiver sync detector | 13 bits, `1111111111000` (0x1FF8) |
| Remaining frame fields | B1: unknown octet (0x17); B2–B5: 32-bit identification and redundancy block |
| Digitized audio input | 48 ksample/s, signed 16-bit mono PCM, native little-endian on typical Linux PCs |
| Receiver audio tuning | Tone midpoint 10.2 kHz; nominal audio tones 200 Hz and 20.2 kHz |
| Input UDP | Port 7355, raw PCM, nominal payload 1472 bytes |
| Decoded-bit UDP | 127.0.0.1:10000, one binary byte (0 or 1) per decoded bit; 50-byte datagrams, not frame-aligned |

The demodulator translates the audio midpoint to zero, selects the two tones with low-pass and high-pass FIR filters (9.5–10.5 kHz magnitude passband), applies quadrature frequency demodulation, smooths the discriminator output with a 400-sample moving average, recovers symbol timing with a Mueller and Müller clock-recovery block (960 audio samples per symbol), slices the result, then performs differential decoding. The framing program searches the continuous stream, retains partial windows across UDP datagrams and logs only complete 50-bit matches.

### Decoder software

Configure the SDR for wideband USB and stream 48 kHz mono signed 16-bit audio to `127.0.0.1:7355`, with the FSK tones at approximately 200 Hz and 20.2 kHz.

Start the [framer](merid_deco_live_1.py):

```bash
python3 merid_deco_live_1.py
```

Open and run [meridtty_2.grc](meridtty_2.grc) in GNU Radio Companion, or run the [headless receiver](meridian_no_gui.py) in a second terminal:

```bash
python3 meridian_no_gui.py
```

Decoded frames are saved to a timestamped CSV in the working directory.

## 4. From signatures to numbers

![TTY identification frame analysis](images/meridian_tundra_tty.png)

*Figure 4. The complete 50-bit sequences, proposed field assignments and mathematical relationships. The START row supplies the reference mask; the twelve OBSERVED spacecraft and four PREDICTED spacecraft are distinguished explicitly.*

The 50-bit frame begins with ten consecutive ones, interpreted here as a synchronization preamble. The following eight bits, designated B1 in the graphic, form an invariant octet (`0x17`, or `00010111`) whose function remains unknown. The original frame collector included the first three zeros of B1 in its 13-bit synchronization pattern, presumably to improve frame detection. B1 may form part of an extended synchronization sequence. The remaining 32 bits contain the identification fields and their mathematically related counterparts.

### Discovering the numerical pattern

The foundation of this discovery was several years of methodical observation, recording, cataloguing and periodic rechecking of the TTY beacons. Each new spacecraft added another independently identified sequence to the dataset. For years, the sequences were useful fingerprints, but their numerical meaning was not understood. It was only after returning to this accumulated body of observational evidence during the Cosmos 2518 service-information investigation that I began examining the sequences as possible representations of spacecraft numbers.

An initial comparison with the Soviet five-bit telegraph alphabet MTK-2 did not produce a convincing character interpretation. Instead, I compared the recorded bits across all twelve spacecraft, looking for recurring patterns and testing possible relationships. One particularly useful result was the relationship between the second and fourth octets and between the third and fifth octets. For every observed spacecraft-specific sequence:

```text
B2 XOR B4 = 0x11
B3 XOR B5 = 0x11
```

The common START sequence had been observed independently, long before this analysis. Its B2 and B3 octets are `0x41` and `0x40`. Treating those as reference masks provides a convenient way to expose the differences between the operational sequences. I compared the resulting patterns with the published numerical spacecraft designations (see Section 5).

The comparison revealed something remarkable. For the units digit, each of the ten possible decimal digits was represented in the observed data. The addition of successive Meridian spacecraft, including Meridian 8, 9, 10 and 11, was particularly valuable: Meridian 10 and 11 supplied 0 and 1, while the combined Meridian and Tundra observations supplied 2 through 9.

The overlap between the two spacecraft families is as important as the completeness of the dataset. Meridian 2 and Cosmos 2518 independently supply the same representation of 2; Meridian 4 and Cosmos 2546 independently supply the same representation of 4. The tens field also reproduces the same mapping for 0, 1 and 2. These repeated observations provide internal cross-checks on the lookup table. The discovery depended on accumulating enough independently identified spacecraft to observe every decimal digit and to verify that the same patterns recur across the two families. An individual beacon, or even a small collection of them, would not have provided this breadth of evidence.

![Empirical derivation of the decimal digit lookup](images/tty_digit_derivation.png)

*Figure 5. Derivation of the decimal-digit lookup from the recorded B3 values and published spacecraft numbers. The B2 tens field provides a cross-check.*

The analysis was essentially a brute-force empirical exercise: compare the recorded bit patterns, test possible relationships and match recurring values against the independently published spacecraft numbers. Once the dataset covered all ten decimal digits, with overlapping values across spacecraft and both digit positions, the numerical pattern became apparent. The resulting lookup table was assembled from the observations. Only then did I derive a mathematical expression that described the complete mapping.

### Describing the pattern mathematically

Once the lookup table was assembled, it became possible to express its entire mapping using a single mathematical relationship. For a decimal digit `n`, written in binary, the observed masked five-bit representation is:

```text
C(n) = n XOR (n << 1)
```

For example, the representation of decimal 6 is obtained by XORing its binary value with a copy shifted left by one bit:

```text
00110   Binary 6
01100   Binary 6 shifted left
-----
01010   XOR result
```

This is the pattern actually observed in Meridian 6's B3 octet after removing the START mask. It is also possible to read the observed code in reverse using the empirical lookup table; the mathematical relationship is a compact description of that table.

Meridian 10 illustrates the complete interpretation of the two digits:

```text
                            B2        B3
Observed                    01000111  01000000
START mask                  01000001  01000000
XOR result                  00000110  00000000
Decimal digit                      2         0
```

The inferred number is 20. The same mapping accounts for the observed decimal rollover from Meridian 9 (19) to Meridian 10 (20) and Meridian 11 (21). The B4 and B5 octets follow the fixed `0x11` relationship, consistent with a redundant representation that could assist validation at the receiver.

### Five-bit characters and redundancy

All four identification octets (B2–B5) begin with the fixed pattern `010` and end with a five-bit field. This resembles the character width of Baudot-derived teleprinter systems, although neither the prefix nor the digit mapping has been identified as standard teleprinter framing or a standard MTK-2 character assignment.

The empirical digit table has a useful mathematical property. Each masked five-bit value has even parity. Writing the ordinary four-bit digit as `b3 b2 b1 b0`, the transformation produces the five bits `b3, b3 XOR b2, b2 XOR b1, b1 XOR b0, b0`. Every input bit contributes twice to the parity of the output, so the XOR of all five output bits is zero. The ten decimal digits occupy ten of the sixteen possible even-parity five-bit words.

| Property | Individual masked digit | Paired digit representation |
|---|---:|---:|
| Variable bits | 5 | 10 |
| Valid decimal codewords | 10 | 10 |
| Minimum Hamming distance | 2 | 4 |
| Guaranteed detectable decoded-bit errors | 1 | 3 |
| Guaranteed correctable decoded-bit errors | 0 | 1 |

Hamming distance is the number of bit positions in which two words differ. Comparing every pair of distinct decimal digits gives a minimum distance of two. The second representation of each digit differs from the first by the fixed mask `10001` (`0x11`), so the same distance occurs in both copies and the combined distance doubles to four. The fixed START masks and octet prefixes do not change these distances. These are coding-theory bounds for correctly aligned operational digit pairs, not START; the detection and correction limits describe separate decoding strategies. They characterize the recovered, differentially decoded bits; a single error in the raw received symbols need not correspond to a single error in those bits.

This redundancy is therefore a demonstrable property of the representation. It could assist a receiver in validating an identifier, but the actual decoding and error-handling rules of the spacecraft communications system remain unknown.

### START as a distinct codeword

The common START sequence is not simply the operational identifier for decimal `00`. Applying the recovered operational coding rule to `00` predicts B2–B5 as follows:

```text
                         B2  B3  B4  B5
Observed START           41  40  50  52
Predicted identifier 00  41  40  50  51
XOR difference           00  00  00  03
```

The difference is confined to two bits in the final octet (`01010010` rather than `01010001`). START retains the normal B2/B4 relationship (`0x11`), but its B3/B5 relationship is `0x12` rather than `0x11`. Its final pair therefore cannot represent a valid repeated operational digit under the recovered model.

Enumerating all 100 possible two-digit identifiers gives a minimum Hamming distance of two decoded bits between START and the operational codebook. The hypothetical identifiers `00` and `01` are both at that minimum distance. Thus START is distinct from every valid operational identifier, although it does not share the operational codebook's minimum distance of four.

This suggests that START may be a deliberately reserved non-address codeword: a receiver could distinguish the common initial sequence from a valid spacecraft identifier using the same redundancy relationship. The distinction is demonstrated mathematically; whether it was the designers' intended mechanism remains unknown.

![Flowchart of the empirical discovery and mathematical interpretation](images/tty_discovery_flowchart.png)

*Figure 6. From years of observations to an empirical lookup, mathematical description and a testable interpretation. Independent historical recordings of spacecraft excluded from the original dataset provide the next scientific test.*

The interesting result is that years of apparently unrelated observations now form a coherent numerical system. The mathematical expression followed the discovery; it did not precede it. The next step is to seek independent archival evidence, as discussed in Section 7.

## 5. What the numbers mean

The decoded values follow two distinct numerical series: the observed Meridian spacecraft use two-digit numbers from 12 through 21, whereas the observed EKS/Tundra spacecraft use single-digit sequence numbers. This interpretation can be compared with Russian documentary evidence rather than inferred from the public Cosmos names alone.

Anatoly Zak explicitly identifies Meridian 9 as production number 19L, explaining that the first ten numbers are ordinarily reserved for developmental and ground-test vehicles [25]. This accounts for the Meridian flight series beginning at 11 rather than 01. His individual mission reports also list Meridian 8, 10 and 11 as 18L, 20L and 21L, respectively [26–28]. These production designations agree with the independently recovered TTY numbers.

NPO Lavochkin's launch archive identifies the EKS spacecraft launched on 25 May 2017, 26 September 2019 and 22 May 2020 as `14Ф142 №2`, `14Ф142 №3Л` and `14Ф142 №4Л`, respectively [11–13]. The Russian arbitration judgment [8] separately records a manufacturing contract involving 14Ф142 and other equipment and lists the numbers 2Л through 6Л. The launch archive provides the more direct comparison with individual spacecraft. A Russian published launch table identifies Cosmos 2552 as ЕКС-5 [14].

Published designations are listed alongside the TTY-derived numbers. Citations follow the same order as the designations; question marks are reproduced from the sources.

| Observed spacecraft | TTY-derived number | Published spacecraft designations | Sources (same order) |
|---|---:|---|---|
| Meridian 2 | 12 | 12, 12L, 12Л | [17], [18], [10] |
| Meridian 4 | 14 | 14L, 14L, 14Л | [17], [18], [10] |
| Meridian 6 | 16 | 16L, 16L, 16Л | [17], [18], [15] |
| Meridian 7 | 17 | 17L, 17L, 17L, №7 | [17], [18], [16], [21] |
| Meridian 8 | 18 | 18L, 18L, 18L, 18L | [17], [19], [16], [26] |
| Meridian 9 | 19 | 19L, 19L, 19L, 19L | [17], [19], [16], [25] |
| Meridian 10 | 20 | 20L, 20L, 20L, 20L | [17], [19], [16], [27] |
| Meridian 11 | 21 | 21L?, 21L, 21L | [17], [19], [28] |
| Cosmos 2518 | 02 | EKS No. 2L, Tundra 12L / Kupol 12L / EKS #2, Tundra-V No. 2L, Изделие 14Ф142 №2, ЕКС-2 | [17], [20], [16], [11], [14] |
| Cosmos 2541 | 03 | EKS No. 3L?, Tundra 13L / Kupol 13L / EKS #3, Kupol No. 3L, 14Ф142 №3Л, ЕКС-3 | [17], [20], [16], [12], [14] |
| Cosmos 2546 | 04 | Kupol No. 4, Tundra 14L / Kupol 14L / EKS #4, Kupol No. 4L?, 14Ф142 №4Л, ЕКС-4 | [17], [20], [16], [13], [14] |
| Cosmos 2552 | 05 | Kupol No. 5, Tundra 15L / Kupol 15L / EKS #5, Kupol No. 15L?, ЕКС-5 | [17], [20], [16], [14] |

McDowell and Krebs agree on the numerical Meridian designations. For Tundra, Krebs lists both a two-digit production-style designation and a single-digit EKS number; McDowell’s launch catalogue and the Russian launch references also report single-digit numbers. These sources use different naming conventions for Tundra.

Figure 4 also includes predicted sequences for Meridian 1, Meridian 3, Cosmos 2510 and Cosmos 2563 for comparison with independent recordings.

### Historical communications-equipment context

Zak's history of Meridian reports that ISS Reshetnev confirmed in 2013 that the spacecraft carried three transponders operating at different frequencies [29]. Contemporary reporting in *Novosti Kosmonavtiki* in 2007 tentatively attributed at least one Meridian transponder type to the Zelenograd research and production centre NPTs Spurt, citing its development of regenerative communications equipment for the Korund-M system during 1998–2005 [30]. A subsequent 2016 report confirms a new Ministry of Defence order for four Meridian spacecraft from ISS Reshetnev [31]. Hendrickx's reconstruction of EKS draws on historical procurement records, court documents and corporate technical publications [24]. These sources establish a historical context for the common signalling conventions observed here, but do not establish that the same transponder hardware was installed in both spacecraft families.

## 6. What the spacecraft is telling us

The significance of these observations is not simply that recognizable binary signatures exist. The historical literature suggests that identification, synchronization and operating context are precisely the kinds of information Soviet spacecraft engineers intended service signalling to communicate.

The earlier Cosmos 2518 S-band investigation recovered a timing reference whose relationship to orbital phase was observed under particular operating configurations. Returning to the historical TTY observations has now produced evidence of a numerical identification convention shared by two spacecraft families. These are distinct signalling systems; no direct correspondence between their field formats has been demonstrated.

Together, they illustrate why service information deserves attention in its own right. An apparently opaque communications link can still reveal something about its organization, even when the primary information remains inaccessible. That distinction, formally recognized in Soviet technical literature in the 1970s, provides a useful framework for interpreting contemporary spacecraft observations.

## 7. An invitation to search the archives: Meridian 1 and Meridian 3

There is an opportunity to test the numerical interpretation independently using historical recordings of two spacecraft absent from my original set of observed TTY sequences: Meridian 1 and Meridian 3. Published launch and spacecraft catalogues identify them as 11L and 13L, respectively [17, 18]. Meridian 3 was launched on 2 November 2010 [23]. I recall that other satellite observers also observed Meridian 1, and their archives may contain useful material.

Applying the same rule used for the twelve observed spacecraft produces the following predictions for their operational TTY sequences:

| Spacecraft | Predicted identifier | Predicted five octets following the ten leading ones |
|---|---:|---|
| Meridian 1 | 11 | `17 42 43 53 52` |
| Meridian 3 | 13 | `17 42 45 53 54` |

Both predictions are illustrated in Figure 4.

I would particularly like to hear from satellite observers who may have retained historical recordings of either spacecraft. Original IQ recordings, audio recordings containing one or both FSK components, independently decoded beacon sequences, and contemporaneous observation logs may all be useful. The observation date and spacecraft attribution are particularly important. Please get in touch through this repository if you have relevant material.

Independent recordings of these spacecraft would provide a direct test of the numerical model developed from the original twelve observations.

## References

1. USSR State Standard, [GOST 19619-74 — Radiotelemetry equipment: Terms and definitions](https://meganorm.ru/Data2/1/4294833/4294833751.htm), 1974, definition 14.
2. A. M. Obukhov and V. M. Kovtunenko (eds.), [Космическая стрела: Оптические исследования атмосферы](https://ru.djvu.online/file/jQoGFX5nzCDgI) (*Space Arrow: Optical Investigations of the Atmosphere*), Nauka, Moscow, 1974.
3. B. V. Raushenbakh and Je. N. Tokar, [Attitude Control System of Molniya 1 Communication Satellite](https://doi.org/10.1016/0005-1098(71)90074-4), *Automatica*, 7(1), 7–13, 1971.
4. V. G. Bezborodov and A. M. Zhakov, [Суда космической службы](https://djvu.online/file/NzrL9qKkE9h9n) (*Ships of the Space Service*), Sudostroenie, Leningrad, 1980, p. 155.
5. S. A. Lemeshevsky (compiler), [Многофункциональная космическая платформа «Навигатор»](https://djvu.online/file/gnf819XfgRrv4) (*Multifunctional Spacecraft Platform Navigator*), NPO Lavochkin, 2017, pp. 181–182.
6. D. G. Pantenkov, V. P. Litvinenko and A. N. Glushkov, [Signal-code constructions and structure of signals radio lines of satellite communication](https://doi.org/10.36622/VSTU.2023.19.5.006), *Bulletin of Voronezh State Technical University*, 19(5), 44–58, 2023.
7. Scott Tilley, [Meridian constellation observations](https://threadreaderapp.com/thread/1223844828858867712.html), 2 February 2020.
8. Arbitration Court of St Petersburg and the Leningrad Region, [Judgment of 7 May 2020, case А56-55152/2018](https://sudact.ru/arbitral/doc/8LFheRUcxXdj/), Russian judicial record reproduced by SudAct; see the description of contract 728/П.
9. State Corporation Roscosmos, [Plesetsk launch archive](https://www.roscosmos.ru/tag/pleseck/), Meridian launch announcement, 30 July 2019.
10. [Новости космонавтики (Novosti Kosmonavtiki), no. 2 (349), 2012](https://epizodyspace.ru/bibl/nk/2012/nk2012-02.pdf#page=40), vol. 22, p. 40, table 1.
11. NPO Lavochkin, [Изделие 14Ф142 №2](https://www.laspace.ru/ru/activities/archive_launch/s.o.y.u..z-2-1b/), launch archive, 25 May 2017.
12. NPO Lavochkin, [14Ф142 №3Л](https://www.laspace.ru/ru/activities/archive_launch/14f113/), launch archive, 26 September 2019.
13. NPO Lavochkin, [14Ф142 №4Л](https://www.laspace.ru/ru/activities/archive_launch/soyu.z-2-...1b/), launch archive, 22 May 2020.
14. A. V. Korolyov, [Запуск российского спутника системы предупреждения о ракетном нападении](https://rvsn.ruzhany.info/0_2021/eks_5.html), 25 November 2021, launch table (Russian open-source compilation).
15. [Новости космонавтики (Novosti Kosmonavtiki), no. 3, 2013](https://epizodyspace.ru/bibl/nk/2013/nk2013-03.pdf#page=11), 2012 launch catalogue, entry 38995 (Меридиан №16Л).
16. Jonathan McDowell, [Russian satellite catalogue](https://www.planet4589.org/space/active/ru/rulist/index.html), Meridian and Tundra entries (independent secondary catalogue).
17. Jonathan McDowell, [GCAT R-7 launch catalogue](https://www.planet4589.org/space/gcat/data/launch/R-7.html), mission designations by launch.
18. Gunter Dirk Krebs, [Meridian (14F112)](https://space.skyrocket.de/doc_sdat/meridian.htm), Gunter's Space Page.
19. Gunter Dirk Krebs, [Meridian-M (14F112M)](https://space.skyrocket.de/doc_sdat/meridian-m.htm), Gunter's Space Page.
20. Gunter Dirk Krebs, [Tundra (Kupol, EKS, 14F142)](https://space.skyrocket.de/doc_sdat/tundra.htm), Gunter's Space Page.
21. NPO Lavochkin, [launch archive](https://vestnik.laspace.ru/ru/), entry «Меридиан» №7, 30 October 2014.
22. Consultative Committee for Space Data Systems, [The Application of Security to CCSDS Protocols](https://ccsds.org/Pubs/350x0g3.pdf), CCSDS 350.0-G-3, Green Book, March 2019, sections 5 and 6.4, particularly Figure 5-2.
23. NASA National Space Science Data Center, [SPACEWARN Bulletin 685](https://nssdc.gsfc.nasa.gov/spacewarn/spx685.html), November 2010, Meridian 3 (2010-058A).
24. Bart Hendrickx, [EKS: Russia’s space-based missile early warning system](https://www.thespacereview.com/article/4121/1), *The Space Review*, 8 February 2021.
25. Anatoly Zak, [Soyuz launches Meridian satellite](https://www.russianspaceweb.com/meridian9.html), *Russian Space Web*, Meridian-M No. 19L, launch 20 February 2020.
26. Anatoly Zak, [Soyuz delivers Meridian-M satellite](https://www.russianspaceweb.com/meridian8.html), *Russian Space Web*, No. 18L, launch 30 July 2019.
27. Anatoly Zak, [Soyuz launches the 10th Meridian satellite](https://www.russianspaceweb.com/meridian10.html), *Russian Space Web*, No. 20L, launch 22 March 2022.
28. Anatoly Zak, [Soyuz launches a military payload](https://www.russianspaceweb.com/meridian11.html), *Russian Space Web*, probable Meridian-M mission, No. 21L, launch 3 April 2026.
29. Anatoly Zak, [The Meridian military communications satellite](https://www.russianspaceweb.com/meridian.html), *Russian Space Web*, programme history.
30. [Новости космонавтики (Novosti Kosmonavtiki), no. 2 (289), 2007](https://epizodsspace.airbase.ru/bibl/nk/2007/nk2007-02.pdf#page=43), vol. 17, p. 41, Meridian spacecraft discussion.
31. Interfax-AVN, [ISS to build four Meridian communications satellites for the Ministry of Defence](https://www.interfax-russia.ru/military/news/413816), 23 May 2016, reporting ISS Reshetnev's announcement.
