# 1. Baseline measurements

[Investigations](README.md) · [Next: the prefill bottleneck](02-following-the-prefill-bottleneck.md)

I [built Galactus](../results/lab-notebook/2026-03-23-galactus-build.md) to host an AI assistant for my development and research projects. The initial [Kimi K2.5 tests](../results/reference-notes/2026-03-23-galactus-build.md#kimi-k25-results) illustrated how sensitive generation was to the placement of the weights. With eight complete layers on the GPUs I measured 2.0 tokens/s. With the experts on the CPU and the rest of the model on the GPUs I measured 4.0 tokens/s.

With [Qwen 3.5 397B](../results/lab-notebook/2026-03-23-galactus-build.md#memory-population-and-measured-rates) I held the placement of the experts constant and replaced the mixed set of memory modules with a matched set. Generation increased from 8.5 to 12.4–12.7 tokens/s with the experts from the same 24 layers on the GPUs. I therefore measured the bandwidth of the host memory independently of the inference engine.

The EPYC 7713 in [Galactus](../hardware/galactus/README.md) has eight memory channels. The four V620s have about 120 GiB of usable memory between them. I had 1 TB of system RAM during the July investigation and expanded it to 2 TB in August. Both configurations held the models I was testing. What I needed to know was how much of each model the CPU and GPUs had to read to generate a token.

## Mixture-of-Experts Models

A mixture-of-experts model, or MoE, contains many expert networks. For each token, a router selects a small set of them. The model may contain hundreds of billions of parameters while using a much smaller subset for one step.

For example, each of Kimi’s mixture-of-experts layers had 384 routed experts, eight of which were selected for each token. I had to store all 384 because I did not know which eight I would need. To estimate the bandwidth I needed for generation, however, I was interested in the eight I actually used, as well as the work common to every token.

In the [July GLM-5.2 baseline](../results/lab-notebook/2026-07-14-0700-baselines-and-memory-bandwidth.md), the model generated 5.15 tokens/s, or roughly one token every 194 milliseconds. I wanted to estimate how many of those milliseconds I could account for simply by reading the weights.

## Thread Scaling

I used AI to help me plan and analyze a series of [April tests](../results/lab-notebook/2026-04-07-to-17-thread-and-batch-tests.md) varying the number of CPU threads, placement of the experts, batch size and context. For [Kimi K2.5](../results/kimi-k2.5.md), the 32-thread run generated 6.76 tokens/s. When I gave it all 128 logical CPUs it generated only 3.25. Prompt processing, on the other hand, peaked at 96 threads.

Processing a prompt can expose a large amount of parallel work. Generating the next token is more dependent on the previous step and can be limited by memory traffic. Extra threads may help the first task while doing little for the second. At high counts, they can make it slower.

I also increased the memory speed from 2666 to 2933 MT/s during April. When I compared settings I had to check which memory speed I had used for each run.

## Memory Bandwidth

In July I used STREAM, a memory benchmark, to measure sustained bandwidth. After accounting for memory traffic that its printed rates omit, the kernels converged near **152 GB/s**. Bandwidth reached its useful limit at about 16 threads. Adding more threads did not make the memory channels proportionally faster.

In August I [repeated the measurements](../results/lab-notebook/2026-08-15-stream-rebaseline-2tb.md) after expanding the machine to 2 TB and replacing a faulty DIMM. I measured **148–151 GB/s**. I could now keep twice as much data in memory and read it at about the same rate.

I used the following expression to estimate the time required to generate a token.

```text
time per token ≈ memory-read time + the remaining execution time
memory-read time ≈ bytes read for a token / sustained bandwidth
```

For the tested July GLM-5.2 configurations, a model with about 90 ms of additional time predicted 5.5, 6.2, and 3.9 tokens/s. The measured rates were 5.53, 6.01, and 3.87. That agreement made the model useful for those tests. It did not prove that every later model had the same extra cost.

## Common Baseline

The earlier records used different builds and settings. In [August I measured five models with one command structure and one stock build](../results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md). The prompt contained 8192 tokens, generation contained 128 tokens, and each benchmark requested two repetitions. GLM used 32 CPU threads; the other models used 64.

| Model | Prompt processing, tokens/s | Generation, tokens/s |
|---|---:|---:|
| MiniMax M2.7 | 418.83 ± 24.11 | 15.18 ± 0.18 |
| Qwen 3.5 397B | 249.61 ± 19.78 | 9.37 ± 0.16 |
| DeepSeek-V4-Flash-0731 | 143.54 ± 1.64 | 10.34 ± 0.10 |
| GLM-5.2 | 95.99 ± 3.36 | 5.30 ± 0.00 |
| Kimi K2.6 | 94.23 ± 4.45 | 5.79 ± 0.01 |

The spreads are reproduced as llama-bench printed them. They are not confidence intervals. The [dated record](../results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md) gives the model files, build, and full conditions.

## Conclusions

The STREAM measurements gave me an estimate of how quickly I could read the weights under favorable conditions. They could not tell me how much time the engine spent deciding which weights to move or waiting for them to arrive.

To investigate the remaining delay, I examined the [July GLM-5.2 tests](02-following-the-prefill-bottleneck.md). In the short-prompt test the CPU had processed the expert operations faster than the four GPUs.

## Related records

The [May prediction report](../results/lab-notebook/2026-05-06-moe-throughput-predictions.md) and [October bandwidth analysis](../results/lab-notebook/2026-10-21-bandwidth-and-placement.md) show how the estimates evolved. They keep predictions separate from measured results. All early records remain in the [chronological notebook](../results/lab-notebook/README.md).
