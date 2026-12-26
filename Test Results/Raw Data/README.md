# Raw data

[Test results](../README.md) · [Data tables](../Data%20Tables/README.md) · [Lab log](../../Lab%20Log/README.md)

I keep the original output, saved configurations and archives here. Some records contain only excerpts. The collection notes identify what I retained and which runs I can reconstruct. A collection date may be later than the experiment.

## Machines and model benchmarks

| Collection | Records |
|---|---|
| Galactus | [DIMM population](galactus/galactus_dmidecode_memory.txt), [kernel settings](galactus/galactus_kernel_tuning.txt), STREAM with [1 TB](galactus/galactus_triad.txt) and [2 TB](galactus/galactus_triad_2tb.txt) |
| Early llama.cpp tests | [Kimi K2.5](model-benchmark-logs/kimi-k2.5-raw.md), [Qwen 3.5 397B](model-benchmark-logs/qwen-3.5-397b-raw.md), [MiniMax M2.7](model-benchmark-logs/minimax-m2.7-raw.md), [August baseline](model-benchmark-logs/rebench-2tb-common-baseline-raw.md), [MTP comparison](glm-5.2-mtp-ab-capture.md) and [allocation failure](llama-bench-ot-oom-failure.txt) |
| Galactus archive | [April, July and August captures](2026-10-22-galactus-archive/README.md) and [my experimental fork](2026-10-29-llamda-thread-archive/README.md) |
| Magneto and SilverSurfer | [oMLX screenshots](omlx-magneto/README.md), [Gufo on battery](2026-11-02-silversurfer-gufo/README.md) and [Nano startup](2026-12-local-inference/README.md#gufo-and-hermes-on-silversurfer) |
| Flash models | [October 21](2026-10-21-flash-experiments/README.md), [October 23 comparison](2026-10-23-maya-comparison/README.md), [builds and speculation](2026-10-23-maya-glm-and-builds/README.md), [dashboard](images/2026-10-24-maya-deepseek-dashboard.png) and [expert cache](2026-10-29-glm53-expert-cache/README.md) |

## October 28 Maya sweeps

I retained the [October 29 collection](2026-10-29-maya-collection/README.md), its [original archive](2026-10-29-maya-collection/maya-logs-20261029-141501.tar.gz) and the [checksums](2026-10-29-maya-collection/SHA256SUMS). The extracted files include 26 pairs of engine and server logs and eight other logs from setup and benchmarking. The [lab entry](../../Lab%20Log/2026-10-28-maya-prefill-and-regression.md) explains why I stopped the second sweep.

| Sweep | Run directories | Example from the first case |
|---|---|---|
| Chunk and ring sizes | [20261028-200032](2026-10-29-maya-collection/extracted/maya-test-results/20261028-200032/) | [Engine](2026-10-29-maya-collection/extracted/maya-test-results/20261028-200032/01-chunk8192-ring400/engine.log) · [Server](2026-10-29-maya-collection/extracted/maya-test-results/20261028-200032/01-chunk8192-ring400/server.log) |
| Tensor parallelism and workspace | [20261028-223138](2026-10-29-maya-collection/extracted/maya-test-results/20261028-223138/) | [Engine](2026-10-29-maya-collection/extracted/maya-test-results/20261028-223138/01-chunk32768-tp2-slabauto/engine.log) · [Server](2026-10-29-maya-collection/extracted/maya-test-results/20261028-223138/01-chunk32768-tp2-slabauto/server.log) |

## Later measurements and services

* [November 5 prefill sweep](2026-11-05-maya-v1154/README.md) and [November 10 configurations and requests](2026-11-10-maya-collection/README.md)
* [Full GLM-5.3](2026-12-04-maya-full-glm53/benchmark-excerpts.md), [DeepSeek 1214](2026-12-local-inference/README.md#six-benchmark-cases) and [Galactus storage migration](2026-12-local-inference/README.md#galactus-model-storage)
* [Open WebUI settings](2026-10-29-openwebui-settings/README.md), [terminal and retrieval](2026-11-11-openwebui-tools/README.md) and [reasoning effort](2026-11-15-openwebui-reasoning/README.md)
* [Hermes](2026-11-12-hermes/README.md), [prompt size](2026-11-15-harness-learning/README.md), [delegation on the Mac](2026-12-local-inference/README.md#delegation-on-the-mac) and [classroom test](2026-11-16-rea-class/README.md)

## Archived source material

The [AMD credits](2026-10-29-llamda-thread-archive/CREDITS-AMD.md) and [expert execution notes](2026-10-29-llamda-thread-archive/expert-execution.md) retain the source fork’s directory layout in their links. The [fork archive](2026-10-29-llamda-thread-archive/README.md) contains selected files from that checkout.

I also retained three upstream benchmark reports in the November 10 collection. The authors tested [single-GPU memory budgets](2026-11-10-maya-collection/extracted/2026-10-05-glm-single-gpu/README.md), [speculative decoding](2026-11-10-maya-collection/extracted/2026-10-06-glm-spec/README.md) and [four simultaneous conversations](2026-11-10-maya-collection/extracted/2026-11-02-4gpu-4x128k/README.md) on other hardware. My [November measurements](../Models/README.md#using-more-than-one-model) were on Galactus.
