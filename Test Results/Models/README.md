# Results by model

[Test results](../README.md) · [Notebook](../../README.md) · [Results by machine](../../Model%20Hosting/Machines/README.md) · [Lab log](../../Lab%20Log/README.md) · [Measurement guide](../methodology.md)

I first examined expert placement using [Kimi K2.5](kimi-k2.5.md) and [Qwen 3.5 397B](qwen-3.5-397b.md). I subsequently modified the llama.cpp scheduler and tested the changes with [GLM-5.2](glm-5.2.md). For a comparison using a common build and prompt length, see the [five-model August baseline](#august-comparison-on-galactus).

I give the checkpoint and the test because an improvement in a later release may also reflect a change in the software, hardware or workload. Prefill and decode rates are in tokens/s. The [agent experiments](#using-more-than-one-model) measure other kinds of work.

## DeepSeek

| Model | Machine and test | Result |
|---|---|---|
| [V4.1-Flash-1214](../../Lab%20Log/2026-12-16-deepseek-1214.md) | Galactus, four V620s, Maya v1.2.19, `UD-Q8_K_XL` | With DSpark the `tp2` case reached 31.3 median decode and 353 at 8K prefill. Both baselines read 8K at 169. |
| [V4.1-Flash-1017](deepseek-v4.1-flash.md) | Galactus, GPUs 0–1, DSpark, `UD-Q8_K_XL` | [Short benchmark](../../Lab%20Log/2026-11-09-deepseek-tp2-and-tp4.md) averaged 29.0 decode. [FP16-output prefill](../../Lab%20Log/2026-11-09-deepseek-fp16-prefill.md) reached medians of 389.55, 501.95 and 589.70 at 8K, 16K and 32K. |
| [V4-Flash-0731](deepseek-v4-flash.md) | Galactus, llama.cpp | August baseline and [DSpark draft-length tests](../../Lab%20Log/2026-08-07-deepseek-v4-dspark-acceptance.md) |

The [November deployment](../../Lab%20Log/2026-11-10-maya-dual-model-production.md) reserved two cards per model and requested a 1,048,576-token context for each. I did not run a million-token prompt. The [V4.1 history](deepseek-v4.1-flash.md) also includes the earlier Q4 draft allocation failure, cache tests and four-card measurements. The December calibration and November short benchmark used different workloads. They cannot isolate the effect of changing from 1017 to 1214.

## GLM

| Model | Machine and test | Result |
|---|---|---|
| [GLM-5.3](glm-5.3.md) | Galactus, four V620s, Maya v1.1.93, `UD-Q4_K_XL` | Median decode increased from 7.2 to 8.9 and 8K prefill from 44 to 96. A fresh 131,072-token prompt ran at 85.90. |
| [GLM-5.3-Flash](glm-5.3-flash.md) | Galactus, GPUs 2–3, MTP, `UD-Q4_K_XL` | [FP16 KV](../../Lab%20Log/2026-11-09-glm-flash-reserve-and-speculation.md) averaged 21.5 short decode. The [INT8 KV tests](../../Lab%20Log/2026-11-09-glm-flash-kv-cache.md) averaged about 292 prefill at 32K and 64K. |
| [GLM-5.2](glm-5.2.md) | Galactus, llama.cpp | [July scheduler change](../../Lab%20Log/2026-07-21-prefill-patch.md) raised 8K prefill from 104.97 to 119.36. |

In the [November full GLM test](../../Lab%20Log/2026-11-09-full-glm53-placement.md), I measured 6.7 mean decode and 47 at 8K prefill. The [December comparison](../../Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md) above uses a new baseline on the same build as the tuned run.

## Qwen and Mistral

| Model | Machine and test | Result |
|---|---|---|
| [Qwen4-35B-A3B](../../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) | MacBook M2 Max, `oQ8e-mtp`, Code (Python), `Auto` | 652.5 prefill and 52.6 decode at 32K. At 64K peak memory reached 40.0 GB. The 8× batch reported 90.8 aggregate decode. |
| [Qwen3.8-27B](qwen-3.8-27b.md) | Magneto, oMLX | Initial 4K prefill and decode were 156.1 and 16.4. A later screenshot showed 171.0 and 16.9 with incomplete settings. |
| [Qwen3.8-Flash-Next](qwen-3.8-flash-next.md) | SilverSurfer, Gufo | 318 tokens at 29.85 on battery after a 63-token prompt. |
| [Qwen 3.5 397B](qwen-3.5-397b.md) | Galactus, llama.cpp | [April placement tests](../../Lab%20Log/2026-04-07-to-17-thread-and-batch-tests.md) and August comparison below. |
| [Mistral 5 Nano](../../Lab%20Log/2026-12-21-gufo-nano.md) | SilverSurfer, Gufo, NemoChonk Nano | The Q4 export loaded in 14.404 seconds. The Q8 attempt stopped at provider selection. No timed answer. |

The planned [Mistral 5 Flash and DeepSeek 1214 deployment](../../Model%20Hosting/Machines/galactus/GPU%20Sharing.md#the-next-pair) has no joint measurements. The [Kimi K3 discussion](../../Reference/2026-12-model-selection.md#kimi-as-a-reviewer) also concerns a proposed test. My measured Kimi results cover [K2.5 and K2.6](kimi-k2.5.md).

## Kimi and MiniMax

| Model | Machine and test | Result |
|---|---|---|
| [Kimi K2.5](kimi-k2.5.md) | Galactus, March build and April thread sweep | The maximum March decode rate was 4.0. The April 7 run reached 6.76 with 32 threads. The machine and test conditions had changed. |
| [Kimi K2.6](kimi-k2.5.md) | Galactus, 2 TB, stock llama.cpp | 94.23 prefill at 8K and 5.79 decode. I have no comparable result for K3. |
| [MiniMax M2.7](minimax-m2.7.md) | Galactus, April and August | In August it read the 8K prompt at 418.83 and generated at 15.18, the highest rates in that comparison. |

## August comparison on Galactus

On August 15–16 I ran five models on stock llama.cpp `3653e6d6d` with 2 TB of RAM and CPU-resident routed experts. I requested an 8,192-token prompt, 128 generated tokens and two repetitions. I used 32 CPU threads for GLM and 64 for the other four models.

| Model | Prefill | Decode | Separate speculative decode |
|---|---:|---:|---|
| [MiniMax M2.7](minimax-m2.7.md) | 418.83 ± 24.11 | 15.18 ± 0.18 | — |
| [Qwen 3.5 397B](qwen-3.5-397b.md) | 249.61 ± 19.78 | 9.37 ± 0.16 | MTP did not initialize |
| [DeepSeek-V4-Flash-0731](deepseek-v4-flash.md) | 143.54 ± 1.64 | 10.34 ± 0.10 | 14.1 ± 0.7 with DSpark |
| [GLM-5.2](glm-5.2.md) | 95.99 ± 3.36 | 5.30 ± 0.00 | 6.6 ± 0.3 with MTP |
| [Kimi K2.6](kimi-k2.5.md) | 94.23 ± 4.45 | 5.79 ± 0.01 | — |

The first two columns of rates reproduce the spreads printed by `llama-bench`. I measured speculative decoding with a different prompt in `llama-cli`. The spreads on those two repetitions are descriptive. See the [individual runs](../../Lab%20Log/2026-08-15-to-16-common-baseline-2tb.md) for the conditions and [unsuccessful approaches](../../Model%20Hosting/Unsuccessful%20Approaches.md) for settings that reduced throughput or prevented loading.

## Using more than one model

| Models | What I tried | What the result tells me |
|---|---|---|
| DeepSeek 1017 and GLM-5.3-Flash | [Two services on Galactus](../../Lab%20Log/2026-11-10-maya-dual-model-production.md) | I could leave both loaded. The rates above come from separate runs. |
| DeepSeek and Qwen3.6-35B-A3B | [Web research through Hermes](../../Lab%20Log/2026-11-13-hermes-search-and-delegation.md) | A handoff worked, but DeepSeek sometimes repeated the search or did it itself. |
| DeepSeek and Qwen4-35B-A3B | [Tool inventory](../../Lab%20Log/2026-12-10-hermes-delegation.md) | The delegated task took 19.58 seconds, including two API calls and a terminal operation. I did not time DeepSeek performing the task alone. |

The [planned comparison of specialized models](../../Model%20Hosting/Agents/Model%20Routing.md) will account for elapsed time and accuracy across an entire task. My [decision to use the system for Benchtop Linux development](../../Lab%20Log/2026-12-26-personal-assistant.md) is based on its suitability for my own projects.

[Investigations](../../Model%20Hosting/Investigations.md) · [Findings](../../Model%20Hosting/Findings.md) · [Data tables](../Data%20Tables/) · [Raw captures](../Raw%20Data/) · [Reference notes](../../Reference/README.md)
