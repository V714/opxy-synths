# neuroform

Neuro bass synthesizer for Open-XY (machine ID `neuroform`, SDK 1.13).

A creature has smashed through the floor and found its way into the OP-XY.
Its eyes watch from the hole while its tentacles reach across the shattered tiles.
Neuroform gives it a voice: deep neuro bass, shifting growls and a bite that gets
rougher as you push the drive.

![Neuroform default idle animation](assets/neuroform-idle.gif)

| Control | Function |
| --- | --- |
| neuro | Detune and PM morph |
| fracture | Phase-modulation style |
| void | Two moving notch filters |
| overload | Saturation |

Defaults: **0 / core / 0 / 0**. Eight voices.

Factory presets: **cybryo**, **overlord**, **snarl**, **cinderblock**, **tinplate** and
**hydropipe**, alongside the default init preset.

Engine footprint with the pinned SDK: **70.4 KiB**, including DSP, graphics,
animation and state; shared SDK support is excluded.

## OP-XY CPU measurements

Measured on the OP-XY's BF707 on November 14, 2026, with the analytic base saw.
These results describe the earlier noise-117 revision, rather than the current
noise-81 revision. Release-bound CPU measurements belong to the Open-XY catalog
entry for the tagged release.

Percentages are for **one voice**, against a 580,352-cycle block budget. Two
independent diagnostic captures cover 297 cases each, with 1,500 blocks per run.

| Scenario | Average CPU per voice | Worst observed block |
| --- | ---: | ---: |
| Dry settings | 2.806% | 3.061% |
| Moderate drive settings | 3.253% | 3.467% |
| Full settings | 3.260% | 3.497% |
| Slow neuro automation | 3.222% | 3.459% |
| Slow void automation | 3.225% | 3.427% |
| Slow overload automation | 3.204% | 3.470% |
| Slow combined automation | 3.212% | 3.536% |
| Fast combined automation | 3.181% | 3.491% |
| Stepped controls | 2.931% | 3.403% |
| Pitch glide | 3.406% | 3.633% |
| Voice restart | 3.254% | 3.461% |
| All diagnostic cases | 3.178% | 3.633% |

Diagnostic rows include control/pitch-generation overhead. Graphics and live
project scheduling are excluded. Averages weight cases and captures equally;
peaks retain the largest observed value. These are measured peaks, not
guaranteed upper bounds. The diagnostic peak exceeds the SDK recommendation
of 3.5% per voice.

DSP helpers and tables live in `audio/`; artwork and animation helpers in
`visual/`.

MIT license; see [LICENSE](LICENSE).
