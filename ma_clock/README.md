# Cosmos 2518: A clock tied to the orbit

**Scott Tilley, AScT | 12 December 2026 UTC**  
Follow-up to [Cosmos 2518: A signal that kept transmitting](../README.md)

The continued investigation of the S-band emission from Cosmos 2518 has revealed something particularly interesting: a counter in its recurring service information correlates with the spacecraft's orbital mean anomaly. An interruption in the transmission, accompanied by a stronger returning signal and a change in service data, provided a further opportunity to test that relationship. The counter returned close to its original orbital-phase calibration.

## 1. Recovering the clock

The earlier signal investigation established a recurring 128-bit service field at intervals of 10.24 seconds. Within that field, a sequential count can be recovered from the bits beginning at position 96 (zero-based, in the displayed byte order). Reversing the bit order within each of the two bytes and retaining the low 13 bits gives the counter used here. The transition from 4095 to 4096 demonstrates at least 13 counter bits; the full width and rollover remain unknown.

The original decoder's CSV counter column omits a higher-order bit in some captures. For this analysis I extracted the 13-bit value directly from the hexadecimal service field instead. The counter advances by one for each nominal 10.24-second interval; occasional missing decoded records are identifiable by gaps in the sequence.

![The clock inside the 128-bit service field: complete recording and magnified binary counter](images/cosmos2518_clock_bit_raster.png)

*Figure 1. Actual decoded S-band service data from 408 consecutive records. Panel A shows all 128 bits of each record, with time progressing downwards; dark cells represent ones and light cells represent zeros. The outlined region identifies the clock field at bit offsets 96–108. Panel B magnifies the first 16 clock values, with the least-significant bit on the left and the corresponding decimal count on the right. Across the complete recording, the counter advances from 4359 to 4766 without a missing increment, spanning 69.46 minutes between the first and last records at the nominal 10.24-second interval.*

The question was whether this is simply a timer or a clock referenced to the spacecraft's orbit.

## 2. Mean anomaly as an orbital clock

A spacecraft in an elliptical orbit moves rapidly near perigee and slowly near apogee. The angle swept by the spacecraft about the Earth, called true anomaly, therefore changes nonuniformly. Mean anomaly (M), by contrast, represents the elapsed fraction of the orbital period, expressed as an angle. It advances uniformly in a nominal Keplerian orbit: 0° at perigee, 180° at apogee and 360° at the next perigee. A change of 90° represents a quarter of an orbital period, irrespective of the physical distance travelled.

![An elliptical orbit and its equivalent uniform phase clock](images/cosmos2518_mean_anomaly_explained.png)

*Figure 2. Mean anomaly illustrated in the orbital plane. Equal phase increments represent equal intervals of time. The ellipse is schematic.*

This is a natural way to schedule recurring spacecraft events. Rather than specifying a new absolute time for every revolution, an operator can describe an event in terms of its position within the orbital cycle.

## 3. Calibrating the recovered counter

The orbital elements used for this investigation have a TLE epoch of 5 December 2026 at 22:28:07.855 UTC, mean anomaly of 16.5750°, and nominal mean motion of 2.00796068 revolutions per day. These give a nominal orbital period of 43,028.731 seconds (11 h 57 min 8.731 s).

| Quantity | Value |
|---|---:|
| Counter interval | 10.24 s |
| Nominal orbital period | 43,028.731 s |
| Counter intervals per orbit | 4,202.0245 |
| Mean anomaly per count | 0.08567299° |

The reference observation on 11 December associates raw counter 2896 with a reconstructed UTC of 00:28:48.111 and nominal mean anomaly of 91.47985°. The calibration is therefore:

```text
M = [91.47985 + (counter − 2896) × 0.08567299] mod 360 degrees
```

This is an empirical reference offset combined with a slope derived from the observed cadence and TLE period. It does not assume that counter zero is perigee or that the counter wraps once per orbit. The nominal TLE period is used here as a linear phase model, not as a full SGP4 trajectory solution.

The first independent cross-check was the recurrence of counter 4359. On 10 December its reconstructed time was 04:44:37.790 UTC, corresponding to 217.037°; on 11 December the reconstructed time was 04:38:29.231 UTC, corresponding to 216.819°. The difference, approximately 0.218° or 26 seconds, is comparable to the uncertainty of the original filesystem-derived timing.

## 4. The displaced clock and its realignment

The following observing session began on 11 December at 23:22 UTC. With a new timestamp-capable decoder, each service record could be associated with UTC at the time of writing. The counter again advanced at the expected cadence, but the entire observed arc was displaced from the earlier calibration by approximately 331.67 counts, equivalent to 56 minutes 36 seconds or 28.42° of mean anomaly.

Near 00:14 UTC on 12 December I observed a brief interruption of the signal. It returned considerably stronger and the previously stable portions of the 128-bit service field had changed. The last valid record before the interruption contained counter 3165; the first valid record of the new capture contained counter 2843.

The new state was not simply a single anomalous reading. Over 187 valid records spanning approximately 32 minutes, the counter remained close to the original calibration. The median residual fell from +331.67 to +2.52 counts, a reduction of 329.15 counts, or 56 minutes 10.5 seconds of equivalent clock displacement.

![All three observing days: counter against mean anomaly before and after the interruption](images/cosmos2518_calibration_full_arc.png)

*Figure 3. Counter versus nominal mean anomaly, using 3,074 nonduplicate service records across the three observing sessions. The pre-interruption arc is displaced from the reference relationship; the post-interruption arc returns close to it.*

| UTC observation interval | Valid records | Raw counter range | Timing basis |
|---|---:|---:|---|
| 10 Dec, 04:44–05:54 | 408 | 4359–4766 | Reconstructed |
| 11 Dec, early and later captures | 2,186 | 2896–5092 | Reconstructed |
| 11–12 Dec, 23:22–00:12 | 293 | 2872–3165 | Decoder UTC |
| 12 Dec, 00:13–00:45 | 187 | 2843–3031 | Decoder UTC |

| Relative to 11 December calibration | Before interruption | After interruption |
|---|---:|---:|
| Median counter residual | +331.67 | +2.52 |
| Equivalent timing residual | +56 min 36.3 s | +25.8 s |
| Equivalent phase residual | +28.415° | +0.216° |

![Counter displacement and orbital phase realignment](images/cosmos2518_phase_realignment.png)

*Figure 4. Counter displacement relative to the original orbital-phase reference, followed by realignment at the observed transmission transition. This initial summary graphic shows the screenshot-based estimate of a 332-count shift; the subsequent 187 timestamped records refine the measured correction to 329.15 counts (56 minutes 10.5 seconds), as reported above.*

The raw count fell by 322 between the two recorded endpoints. The phase-corrected displacement changed by 329.15 counts because time continued to advance between those endpoints. This distinction is important when describing the realignment.

The post-interruption timing is based on the decoder's UTC records, not a screenshot. The older observations were reconstructed from filesystem times and counter cadence, so their within-arc slopes are not independent tests of the model. The useful comparison is the phase offset between sessions. The reported interruption time is approximate; the first valid record of the new capture was written at 00:13:37.083 UTC. Decoder write time is not a calibrated RF arrival time.

## 5. Historical precedent: OSCAR-10 and OSCAR-13

The use of mean anomaly as a spacecraft operations clock is not a new concept. The AMSAT Phase III spacecraft provide particularly accessible examples.

James Miller (G3RUH) describes OSCAR-10's attitude determination system in *Sensorship – A Question of Attitudes* [1]. Its Earth-sensor telemetry associates sensor measurements with mean anomaly, allowing observers to relate the measurements to the spacecraft's orbital position.

In *Planning OSCAR-13 Mode Schedules* [2], Miller describes how orbital phase, antenna geometry, illumination, eclipse periods and battery energy constraints informed the transponder operating schedule. The resulting schedules were expressed in mean-anomaly intervals. Here, mean anomaly was not merely an orbital element used by tracking software: it was a practical reference for coordinating spacecraft operations and informing users.

These historical amateur spacecraft are a useful conceptual analogue for the clock recovered from Cosmos 2518. They demonstrate why a recurrent orbital-phase reference would be useful on a spacecraft operating in a highly elliptical orbit, without implying that its implementation is the same.

## 6. The Soviet heritage: operating a Molniya spacecraft

In 1971, B. V. Raushenbakh and Je. N. Tokar published *Attitude Control System of Molniya 1 Communication Satellite* [3]. It is an unusually revealing contemporary description of how an early Soviet highly elliptical orbit spacecraft was operated.

The authors describe maintaining solar illumination, pointing the communications antenna toward the Earth, retaining orientation during eclipse and changing attitude for orbital correction. Their Figure 2 places the successive control states directly along the elliptical trajectory. The description ties spacecraft configuration and control events to the progression of the orbit, including operations associated with perigee.

The important historical connection is not whether the paper names a digital mean-anomaly counter. It is that orbital phase is fundamental to the operational logic of the spacecraft. Mean anomaly provides a uniform time coordinate for describing and coordinating those recurring events. The later AMSAT examples make that scheduling approach explicit.

More than half a century after the publication of that Soviet paper, the S-band observations of Cosmos 2518 provide a fascinating modern example of a clock that correlates with the phase of a Molniya-type orbit. The historical engineering principles are recognizable even though the electronics and mission have changed substantially. The observations do not establish a direct hardware or software lineage from Molniya 1.

## 7. Startup and operational states

My earlier observations of Meridian spacecraft, and of Tundra spacecraft designated Cosmos, offer another useful comparison. When their TTY beacons initially appeared, they transmitted a common START sequence. After a period of operation, the beacon transitioned to a unique spacecraft-specific sequence. I interpret that as an indication of a transition from a pre-operational state to a normal operating configuration.

I have also observed changes in the analogue transponder frequency assignments on Meridian spacecraft during these transitions, consistent with an initial configuration giving way to an operational channel set.

![TTY beacon comparison: common START sequence and individual Meridian and Tundra sequences](images/meridian_tundra_tty_sequences.png)

*Figure 5. Historical TTY beacon comparison from my observations. The shared START pattern and the spacecraft-specific sequences illustrate distinguishable signaling states.*

A working interpretation of the Cosmos 2518 S-band observations is that the initial transmission belongs to a pre-operational configuration and that the subsequent interruption marks a transition to another operating state. The simultaneous changes in signal strength, service information and counter phase are consistent with that interpretation. This could explain why shorter observing sessions did not reveal the transition.

The mechanism of the realignment, including whether it was autonomous or commanded, remains to be established. No direct correspondence between the TTY identifiers and the S-band service fields has been demonstrated.

## 8. What the observation establishes

The recovered counter behaves as a clock with a stable cadence. Its relationship to orbital mean anomaly is reproducible between observing sessions and, following the observed signal interruption, returned close to its earlier calibration over an extended timestamped arc. I refer to it as the **mean-anomaly clock** as a working interpretation of the evidence.

The significance of this observation is the combination of the stable clock, the displaced phase and the subsequent realignment—not merely the existence of a counter. It provides a way to interpret the service information within the broader historical context of spacecraft operations in highly elliptical orbits.

## References

1. James R. Miller, G3RUH, [*Sensorship – A Question of Attitudes*](https://amsat.org/articles/g3ruh/113.html), AMSAT-UK Oscar News, 1985. See the discussion of OSCAR-10 Earth-sensor measurements and associated mean-anomaly telemetry.
2. James R. Miller, G3RUH, [*Planning OSCAR-13 Mode Schedules*](https://amsat.org/articles/g3ruh/104.html), AMSAT-UK Oscar News, No. 77, June 1989, pp. 16–17 (with 1994 footnote).
3. B. V. Raushenbakh and Je. N. Tokar, *Attitude Control System of Molniya 1 Communication Satellite*, Automatica, Vol. 7, No. 1, 1971, pp. 7–13. [PDF (Dropbox)](https://www.dropbox.com/scl/fi/7ttdhx2om6269730ufmvv/fdocuments.in_attitude-control-system-of-molniya-1-communication-satellite-1.pdf?rlkey=4sn7x10ik2os98o7r3984awvu&st=6sx9jyg8&dl=0). See Figure 2 and the discussion of orbit correction and attitude-control modes.
4. Scott Tilley, *Cosmos 2518: A signal that kept transmitting*, 9 December 2026, [original investigation](../README.md).

