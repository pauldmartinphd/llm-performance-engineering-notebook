# Measuring bandwidth after the 2 TB upgrade

[Lab log](README.md) · [Investigation 1](../Model%20Hosting/Inference/Memory%20Bandwidth.md)

After doubling the memory in Galactus, I wanted to know whether I could still use the July bandwidth measurement in my estimates of generation time. I repeated the STREAM sweep at eleven thread counts after replacing a failing DIMM. Bandwidth still saturated near 16 threads, with the corrected rates for Scale, Add and Triad between about 148 and 151 GB/s.

**Date:** August 15, 2026. **Machine:** Galactus, bare-metal host, `~/STREAM`.
The new configuration used eight 256 GB DDR4-2933 3DS RDIMMs at rated speed. I repeated the July thread counts so I could use the results in the same generation-time estimates.

## Provenance — one DIMM replaced, sweep re-run

The first 2 TB sweep of the day ran with a DIMM that turned out to be failing. I replaced the module the same day and re-ran the sweep on the repaired population. The figures below are from the re-run; the pre-replacement capture is superseded and removed. The two captures agreed on best rates to within 0.3% per kernel at t=16, so the fault was not costing steady-state bandwidth. A dropped channel would have read near 7/8 of these figures, so both captures had all eight channels active. Two defects of the first capture are absent from the re-run: the t=56 rung printed no rows, and t=128 showed about 3× max-time outliers (0.34–0.69 s against 0.23 s minimums). Whether those were symptoms of the failing module cannot be established now that it is out of the machine, so the record leaves their cause open.

## Command

```bash
for t in 16 24 32 40 48 56 64 80 96 112 128; do   echo "===== THREADS=$t =====";   OMP_NUM_THREADS=$t OMP_PROC_BIND=spread OMP_PLACES=cores ./stream_c |     awk -v t="$t" '/Copy:|Scale:|Add:|Triad:/{print "Threads=" t, $0}';   echo; done | tee stream_sweep_2tb.log
```

Raw capture: `galactus_triad_2tb.txt` (repo `Test Results/Raw Data/galactus/`) and `stream-triad-host-sweep-2tb.txt` (vault raw logs). CSV extract with the RFO-corrected column: `Test Results/Data Tables/stream-host-sweep-2tb.csv`. The capture is complete at all eleven thread counts.

## Result — best rates at saturation (t=16), RFO-corrected

| Kernel | 2 TB (MB/s raw) | 2 TB corrected (GB/s) | 1 TB July corrected (GB/s) | Delta |
|---|---|---|---|---|
| Copy (×1.0) | 145,877 | 145.9 | 151.8 | −3.9% |
| Scale (×1.5) | 100,850 | 151.3 | 155.1 | −2.5% |
| Add (×4/3) | 110,596 | 147.5 | 149.3 | −1.2% |
| Triad (×4/3) | 111,152 | 148.2 | 150.0 | −1.2% |

The kernels converge on **148–151 GB/s**, about 79% of the 187.7 GB/s theoretical limit (July: about 152, 81%).

## Observations

- The sweep follows the same pattern as July: saturation is at t=16, and t=32 is second-best (Triad 108.2k). The same dips appear at the non-CCD-aligned counts t=40 and t=80 that the July sweep showed, and there is a flat SMT plateau (Triad 102–104k at 96–128). The DIMM change did not change this pattern of thread placement.
- The new population is about 2% slower on average (per-kernel −1.2% to −3.9% against the July values). The rank organization differs at the same 2933 MT/s; the direction and size are plausible for 256 GB 3DS parts, and nothing suggests a fault.
- The re-run is clean where the first capture was not. All eleven rungs are present, including t=56 (138.7–142.3 corrected, in line with its t=48 and t=64 neighbours), and the max times are within 4% of the min times at every rung, including t=128, where the superseded capture had shown 3× outliers.
- The revised bandwidth scales the decode estimates by about 0.98. That is smaller than benchmark run-to-run variance (±2–4% across this notebook), so no production configuration changes and the earlier numbers can stand. The platform figure is now quoted as about **150 GB/s** (152 measured on 1 TB, 148–151 on 2 TB).
- Decision: the memory rebaseline is complete. The 2 TB population, with the replaced DIMM, is accepted at the rated 2933 MT/s with no further tuning.
