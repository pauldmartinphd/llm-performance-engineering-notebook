# Test results

[Notebook](../README.md) · [Model hosting](../Model%20Hosting/README.md) · [Lab log](../Lab%20Log/README.md) · [Results by model](Models/README.md) · [Results by machine](../Model%20Hosting/Machines/README.md)

I keep the reported measurements with the model, hardware and workload that produced them. The [lab log](../Lab%20Log/README.md) includes the sequence of changes between runs. The [data tables](Data%20Tables/README.md) contain the values I extracted for comparison. The [raw data](Raw%20Data/README.md) include command output, requests, replies, configurations and archived files where I have them.

## Inference

| Test | Measured result | Evidence |
|---|---|---|
| [Galactus memory](../Model%20Hosting/Inference/Memory%20Bandwidth.md) | Corrected sustained bandwidth was about 152 GB/s at 1 TB and 148–151 GB/s at 2 TB. | [Original STREAM run](Raw%20Data/galactus/galactus_triad.txt) and [2 TB repeat](Raw%20Data/galactus/galactus_triad_2tb.txt) |
| [GLM-5.2 scheduling](Models/glm-5.2.md) | The combined scheduler changes increased 8K prefill from 104.97 to 119.36 tokens/s. Decode remained at 5.51 tokens/s. | [July test](../Lab%20Log/2026-07-21-prefill-patch.md) and [benchmark rows](Data%20Tables/patch-session-llama-bench-results.csv) |
| [Five models on one build](Models/README.md#august-comparison-on-galactus) | I compared the models with the same 8K prompt target, 128 generated tokens and stock llama.cpp. | [August baseline](Raw%20Data/model-benchmark-logs/rebench-2tb-common-baseline-raw.md) and [table](Data%20Tables/rebench-2tb-baseline.csv) |
| [Maya prefill sweeps](../Lab%20Log/2026-10-28-maya-prefill-and-regression.md) | The chunk and ring sweep completed. I stopped the second sweep after 15 cases. | [October logs and requests](Raw%20Data/README.md#october-28-maya-sweeps) |
| [Two models on Galactus](../Lab%20Log/2026-11-10-maya-dual-model-production.md) | I left both models loaded and measured each separately. | [November collection](Raw%20Data/2026-11-10-maya-collection/README.md) |
| [Full GLM-5.3](Models/glm-5.3.md) | The optimized configuration processed a fresh 128K prompt at 85.90 tokens/s. | [December output](Raw%20Data/2026-12-04-maya-full-glm53/benchmark-excerpts.md) |
| [DeepSeek 1214](Models/deepseek-v4.1-flash.md) | The `tp2` case measured 31.3 median decode and 353 at 8K prefill in tokens/s. The effective split is missing from the summaries. | [Six cases](Data%20Tables/maya-deepseek-1214.csv) and [calibration](Raw%20Data/2026-12-local-inference/README.md#deepseek-1214-pack-and-calibration) |
| [Qwen4 on my MacBook M2 Max](../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) | The 64K request took 114.3 seconds. The first token arrived after 111.7 seconds. | [Single requests](../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md#single-requests) and [batches](../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md#batch-results) |
| [Gufo on SilverSurfer](../Model%20Hosting/Machines/silversurfer/README.md) | Qwen generated 318 tokens at 29.85 tokens/s. Nano loaded in 14.404 seconds. I have no corresponding generation rate for Nano. | [Qwen completion](Raw%20Data/2026-11-02-silversurfer-gufo/battery-completion.json) and [Nano startup](Raw%20Data/2026-12-local-inference/README.md#gufo-and-hermes-on-silversurfer) |

## Agents and tools

| Task | Observation | Record |
|---|---|---|
| Terminal and document conversion | The terminal returned a generated file. One CPU conversion took 31.04 seconds. | [Open WebUI tests](Raw%20Data/2026-11-11-openwebui-tools/README.md) |
| Delegation | One inventory took 19.58 seconds with two API calls and one terminal operation. I did not time the same task without delegation. | [Task output](Raw%20Data/2026-12-local-inference/README.md#delegation-on-the-mac) |
| Citation retrieval | The extractor returned 92,033 characters and lost citation markers. I could not establish how much text reached the model. | [December extraction test](../Lab%20Log/2026-12-21-hermes-extraction.md#what-the-extractor-returned) |

I keep the [next comparisons](../Model%20Hosting/Agents/README.md) with the tools and models I intend to use.

## Methods and software

[Measurement method](methodology.md) · [Reproduction guide](REPRODUCE.md) · [Measurement errors](Measurement%20Errors.md) · [Scripts](experiments/README.md) · [Scheduler patches](patches/README.md)
