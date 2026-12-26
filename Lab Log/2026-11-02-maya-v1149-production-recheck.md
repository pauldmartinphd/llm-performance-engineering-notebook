# Alternating GPU activity during prefill on Maya v1.1.49

[Lab log](README.md) · [Investigation 5](../Model%20Hosting/Inference/Long%20Prompts.md)

I repeated the 32K and 64K requests after updating Maya to v1.1.49. Both reported zero cached tokens and processed the prompts at 461.1 and 480.9 tokens/s, respectively. I had noticed that the two pairs of GPUs appeared to take turns. The timing of one request at each length gave me no way to attribute a performance loss to that pattern.

**Experiments: November 2, 2026.**

The detached checkout on Galactus identified v1.1.49. I used the same DeepSeek requests as in October, when the 64K prompt had run at about 480 tokens/s.

## Production replay

| Saved request | Actual prompt tokens | Cached | Output | Prefill tokens/s | Decode tokens/s |
|---|---:|---:|---:|---:|---:|
| `r1-32768.json` | 32,800 | 0 | 128 | 461.1 | 24.7 |
| `r1-65536.json` | 65,568 | 0 | 128 | 480.9 | 30.9 |

The client read `maya-ds4-production.json` for connection details and posted the unchanged requests to port 8081. The [retained responses](../Test%20Results/Raw%20Data/2026-11-10-maya-collection/extracted/20261102-083737-production-recheck/) include both payloads and responses. The directory is named `083737`; the conversation paste is timestamped 09:44. I preserve both clocks rather than forcing them to agree. Reading a configuration for the port does not independently prove the running server's configuration.

## GPU utilization and the next question

I asked why prefill appeared to use two cards instead of all four. The conversation proposed a dependency between two TP2 groups. That explains why utilization alone is insufficient to diagnose a scheduler defect: sequential layer groups still hold different weights and expert caches, while cards within a TP group can work together. The supplied screenshot is referenced by the export but its image bytes are absent, so its utilization cannot be remeasured here.

The subsequent question was whether keeping DeepSeek and GLM-Flash resident could avoid model-switching delays. I considered two instances with bounded expert pools, hot-swapping GPU caches, and assigning fewer GPUs to each model. No cache-suspend/resume implementation was demonstrated. This motivated the [GPU and cache matrix](2026-11-02-maya-gpu-cache-matrix.md), rather than establishing that simultaneous residency was already working.

The [October 30 entry](2026-10-30-maya-v1141-benchmark.md) now also has its original four long-response files in this collection. Today's replay is another production observation, not a controlled v1.1.41/v1.1.49 A/B test.

[November 10 Maya archive and conversation excerpts](../Test%20Results/Raw%20Data/2026-11-10-maya-collection/README.md).
