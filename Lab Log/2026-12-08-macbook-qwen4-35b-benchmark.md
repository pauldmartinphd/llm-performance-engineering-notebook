# Qwen4-35B-A3B on my MacBook M2 Max

[Lab log](README.md) · [Results by model and machine](../Test%20Results/Models/README.md)

**Reported December 8, 2026.** I ran this benchmark on my MacBook M2 Max. The output identifies the context as **Code (Python)**, the model as `Qwen4-35B-A3B-oQ8e-mtp` and the engine selection as `Auto`. It does not give the run date, memory configuration, engine actually used or benchmark version.

## Single requests

Each test requested 128 generated tokens. PP is prompt processing, TG is token generation, TTFT is time to first token, and TPOT is time per output token. Throughput and peak memory are reported as printed.

| Prompt tokens | TTFT (ms) | TPOT (ms) | PP (tokens/s) | TG (tokens/s) | End-to-end (s) | Throughput (tokens/s) | Peak memory |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1,024 | 1,357.1 | 13.8 | 754.6 | 73.0 | 3.1 | 369.9 | 37.5 GB |
| 4,096 | 7,002.4 | 19.0 | 584.9 | 53.1 | 9.4 | 448.7 | 37.8 GB |
| 8,192 | 12,252.0 | 14.6 | 668.6 | 69.1 | 14.1 | 589.8 | 38.1 GB |
| 16,384 | 24,405.4 | 15.1 | 671.3 | 66.7 | 26.3 | 627.1 | 38.5 GB |
| 32,768 | 50,216.8 | 19.2 | 652.5 | 52.6 | 52.7 | 624.7 | 39.0 GB |
| 65,536 | 111,660.8 | 20.8 | 586.9 | 48.5 | 114.3 | 574.4 | 40.0 GB |

I would have had little reason to optimize generation for the 64K request. At 48.5 tokens/s, the answer took only about 2.6 seconds once it started. The first token arrived 111.7 seconds into a request that lasted 114.3 seconds. Reported peak memory rose by 2.5 GB between 1K and 64K. The intermediate rates vary, and the output gives no repeat count or spread for these rows.

## Batch results

| Batch | TG (tokens/s) | PP (tokens/s) | Average TTFT (ms) | End-to-end (s) | Reported speedup |
|---|---:|---:|---:|---:|---:|
| 1× baseline | 73.0 | 754.6 | 1,357.1 | 3.1 | 1.00× |
| 2× | 64.2 | 508.4 | 3,918.5 | 8.0 | 0.88× |
| 4× | 80.0 | 523.3 | 7,757.8 | 14.1 | 1.10× |
| 8× | 90.8 | 482.6 | 16,101.4 | 27.9 | 1.24× |

The 1× baseline matches the 1,024-token single request. The reported speedups match each batch's generation rate divided by 73.0 tokens/s. The 8× batch produced the highest reported generation throughput, while average time to first token rose from 1.36 to 16.10 seconds. The 2× batch reduced throughput and increased the wait to first token. The capture gives no per-request decode rates for the batched runs.
