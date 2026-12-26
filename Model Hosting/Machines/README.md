# Results by machine

[Model hosting](../README.md) · [Notebook](../../README.md) · [Results by model](../../Test%20Results/Models/README.md) · [Dated experiments](../../Lab%20Log/README.md)

I use [Galactus](galactus/README.md) as the principal inference server for my personal assistant. When [distributing requests among models](../Agents/Model%20Routing.md), I can place a second model on another pair of V620s or run it on a separate machine. Models on Galactus share the EPYC’s memory channels even when they use separate GPUs. A model on a second machine has independent memory bandwidth, although I must transfer the relevant portions of the request to that machine.

On Galactus I can measure the cost of moving weights between system RAM and four discrete GPUs. On SilverSurfer and Magneto the CPU and GPU share memory. A GPU allocation on either laptop reduces the memory available for other work.

| Machine | Hardware and configuration | Experiments |
|---|---|---|
| [Galactus](galactus/README.md) | EPYC 7713, eight-channel DDR4, four Radeon Pro V620s, Proxmox | [Memory and inference](#galactus), [sharing the GPUs](galactus/GPU%20Sharing.md), [model storage](../../Lab%20Log/2026-12-22-galactus-model-storage.md) |
| [SilverSurfer](silversurfer/README.md) | HP ZBook Ultra G1a, Ryzen AI Max+ PRO 395, 128 GB unified LPDDR5X | [Gufo with Qwen and Nano](#silversurfer) |
| [Magneto](magneto/README.md) | 14-inch MacBook Pro, M2 Max, 38 GPU cores, 64 GB unified LPDDR5 | [oMLX, acceleration and thermal behavior](#magneto) |
| [Borg](borg/README.md) | Threadripper Pro 3995WX, eight-channel DDR4, Radeon AI PRO R9700 and Radeon Pro W6800 | Proposed Qwen and DeepSeek tests. No inference timings recorded. |
| Vision | Lenovo ThinkStation P620, Threadripper Pro, eight-channel DDR4 | Acquired for repair. No inference timings recorded. |

On my MacBook M2 Max, I [measured Qwen4](../../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) with prompts from 1K to 64K and batches of up to eight requests. The benchmark reports the engine setting as `Auto`.

## Galactus

The [hosting configuration](../README.md#galactus) distinguishes the November deployment from the four-card December tests and the proposed next pair.

In August I replaced eight 128 GB DIMMs with eight 256 GB DIMMs, increasing memory from 1 TB to 2 TB. Both sets ran at 2933 MT/s during the bandwidth tests. Corrected STREAM bandwidth was about 152 GB/s in July and 148–151 GB/s after I replaced a failing module in August. This gave me room to keep larger models resident with little change in the rate at which I could read their weights.

| Investigation | Record |
|---|---|
| Hardware and placement | [March build](../../Lab%20Log/2026-03-23-galactus-build.md), [April thread sweeps](../../Lab%20Log/2026-04-07-to-17-thread-and-batch-tests.md), [August STREAM rerun](../../Lab%20Log/2026-08-15-stream-rebaseline-2tb.md) |
| llama.cpp | [GLM-5.2 prefill patch](../Inference/Prompt%20Processing.md), [five models on the same build](../../Test%20Results/Models/README.md#august-comparison-on-galactus), [fork comparison](../Inference/Inference%20Engines.md) |
| Project Maya | [Long prompts](../Inference/Long%20Prompts.md), [November GPU split](../../Lab%20Log/2026-11-10-maya-dual-model-production.md), [full GLM-5.3](../../Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md), [DeepSeek 1214](../../Lab%20Log/2026-12-16-deepseek-1214.md) |
| Services | [Open WebUI and Maya](../../Lab%20Log/2026-11-11-openwebui-services-and-access.md), [Open Terminal](../../Lab%20Log/2026-11-11-openwebui-terminal.md), [Docling](../../Lab%20Log/2026-11-11-to-15-docling-and-retrieval.md), [ZFS migration](../../Lab%20Log/2026-12-22-galactus-model-storage.md) |

## SilverSurfer

[Qwen3.8-Flash-Next](../../Test%20Results/Models/qwen-3.8-flash-next.md) generated 318 tokens at 29.85 tokens/s on battery. In December, [NemoChonk Nano](../../Lab%20Log/2026-12-21-gufo-nano.md) loaded in 14.404 seconds with one Gufo session. I have a generation rate for Qwen and a load time for Nano. To compare them as [research workers](../Agents/Research%20Tasks.md), I would need to time the same task on both models.

## Magneto

In the [Qwen3.8-27B tests](../../Test%20Results/Models/qwen-3.8-27b.md), the initial 4K request measured 156.1 tokens/s prefill and 16.4 tokens/s decode. The [oMLX investigation](../../Lab%20Log/undated-magneto-omlx-qwen38.md) records which operations reached the Neural Engine and the available thermal measurements. The [LM Studio notes](../../Lab%20Log/2026-11-15-magneto-rea-lm-studio.md) cover a separate tool integration.

## Experiments involving more than one machine

In [November](../../Lab%20Log/2026-11-12-hermes-routing-and-compaction.md) I used Hermes on Magneto to assign work to DeepSeek on Galactus and to Qwen3.6 on the Mac. In a [December test](../../Lab%20Log/2026-12-10-hermes-delegation.md) DeepSeek delegated a tool inventory to Qwen4.

I have not yet timed the same research question across all three machines. The [routing experiment](../Agents/Model%20Routing.md#comparison-with-a-single-larger-model) describes what I would compare.

[Measurement guide](../../Test%20Results/methodology.md) · [Reproduction guide](../../Test%20Results/REPRODUCE.md)
