# Results by machine

[Notebook](../README.md) · [Results by model](../results/README.md) · [Dated experiments](../results/lab-notebook/README.md)

I use [Galactus](galactus/README.md) as the principal inference server for my personal assistant. When [distributing requests among models](../investigations/09-routing-work.md), I can place a second model on another pair of V620s or run it on a separate machine. Models on Galactus share the EPYC’s memory channels even when they use separate GPUs. A model on a second machine has independent memory bandwidth, although I must transfer the relevant portions of the request to that machine.

On Galactus I can measure the cost of moving weights between system RAM and four discrete GPUs. On SilverSurfer and Magneto the CPU and GPU share memory. A GPU allocation on either laptop reduces the memory available for other work.

| Machine | Hardware and configuration | Experiments |
|---|---|---|
| [Galactus](galactus/README.md) | EPYC 7713, eight-channel DDR4, four Radeon Pro V620s, Proxmox | [Memory and inference](#galactus), [sharing the GPUs](../investigations/06-sharing-galactus.md), [model storage](../results/lab-notebook/2026-12-22-galactus-model-storage.md) |
| [SilverSurfer](silversurfer/README.md) | HP ZBook Ultra G1a, Ryzen AI Max+ PRO 395, 128 GB unified LPDDR5X | [Gufo with Qwen and Nano](#silversurfer) |
| [Magneto](magneto/README.md) | 14-inch MacBook Pro, M2 Max, 38 GPU cores, 64 GB unified LPDDR5 | [oMLX, acceleration and thermal behavior](#magneto) |
| [MacBook, hardware unspecified](../results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) | The December report omits the chip, memory and resolved backend. | Qwen4 single requests and batches of up to eight. I cannot identify the machine as Magneto from this report. |
| [Borg](borg/README.md) | Threadripper Pro 3995WX, eight-channel DDR4, Radeon AI PRO R9700 and Radeon Pro W6800 | Proposed Qwen and DeepSeek tests. No inference timings recorded. |
| Vision | Lenovo ThinkStation P620, Threadripper Pro, eight-channel DDR4 | Acquired for repair. No inference timings recorded. |

## Galactus

In August I replaced eight 128 GB DIMMs with eight 256 GB DIMMs, increasing memory from 1 TB to 2 TB. Both sets ran at 2933 MT/s during the bandwidth tests. Corrected STREAM bandwidth was about 152 GB/s in July and 148–151 GB/s after I replaced a failing module in August. This gave me room to keep larger models resident with little change in the rate at which I could read their weights.

| Investigation | Record |
|---|---|
| Hardware and placement | [March build](../results/lab-notebook/2026-03-23-galactus-build.md), [April thread sweeps](../results/lab-notebook/2026-04-07-to-17-thread-and-batch-tests.md), [August STREAM rerun](../results/lab-notebook/2026-08-15-stream-rebaseline-2tb.md) |
| llama.cpp | [GLM-5.2 prefill patch](../investigations/02-following-the-prefill-bottleneck.md), [five models on the same build](../results/README.md#august-comparison-on-galactus), [fork comparison](../investigations/04-from-the-fork-to-maya.md) |
| Project Maya | [Long prompts](../investigations/05-tuning-long-prompts.md), [November GPU split](../results/lab-notebook/2026-11-10-maya-dual-model-production.md), [full GLM-5.3](../results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md), [DeepSeek 1214](../results/lab-notebook/2026-12-16-deepseek-1214.md) |
| Services | [Open WebUI and Maya](../results/lab-notebook/2026-11-11-openwebui-services-and-access.md), [Open Terminal](../results/lab-notebook/2026-11-11-openwebui-terminal.md), [Docling](../results/lab-notebook/2026-11-11-to-15-docling-and-retrieval.md), [ZFS migration](../results/lab-notebook/2026-12-22-galactus-model-storage.md) |

## SilverSurfer

[Qwen3.8-Flash-Next](../results/qwen-3.8-flash-next.md) generated 318 tokens at 29.85 tokens/s on battery. In December, [NemoChonk Nano](../results/lab-notebook/2026-12-21-gufo-nano.md) loaded in 14.404 seconds with one Gufo session. I have a generation rate for Qwen and a load time for Nano. To compare them as [research workers](../investigations/08-research-agents.md), I would need to time the same task on both models.

## Magneto

In the [Qwen3.8-27B tests](../results/qwen-3.8-27b.md), the initial 4K request measured 156.1 tokens/s prefill and 16.4 tokens/s decode. The [oMLX investigation](../results/lab-notebook/undated-magneto-omlx-qwen38.md) records which operations reached the Neural Engine and the available thermal measurements. The [LM Studio notes](../results/lab-notebook/2026-11-15-magneto-rea-lm-studio.md) cover a separate tool integration.

## Experiments involving more than one machine

In [November](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md) I used Hermes on Magneto to assign work to DeepSeek on Galactus and to Qwen3.6 on the Mac. In a [December test](../results/lab-notebook/2026-12-10-hermes-delegation.md) DeepSeek delegated a tool inventory to Qwen4. I could identify the worker in that task record. The [separate MacBook benchmark](../results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) does not identify the hardware or the backend that ran it.

I have not yet timed the same research question across all three machines. The [routing experiment](../investigations/09-routing-work.md#comparison-with-a-single-larger-model) describes what I would compare.

[Measurement guide](../results/methodology.md) · [Reproduction guide](../REPRODUCE.md)
