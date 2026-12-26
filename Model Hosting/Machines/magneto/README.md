# Magneto

[Machines](../README.md) · [Models](../../../Test%20Results/Models/README.md) · [Lab log](../../../Lab%20Log/README.md)

I used Magneto to [measure Qwen3.8-27B under oMLX](../../../Test%20Results/Models/qwen-3.8-27b.md). The CPU and GPU share the same LPDDR5 memory. Consequently, the placement experiments I ran with discrete GPUs on Galactus have no direct equivalent here. I can still measure the time spent processing the prompt and generating the answer and check which accelerator performed the work.

In the [Hermes experiments](../../../Lab%20Log/2026-11-12-hermes-routing-and-compaction.md) I used Magneto both to run the agent and to serve a smaller Qwen model. A request I entered on the Mac could go to DeepSeek on Galactus, and DeepSeek could then assign part of it to Qwen back on the Mac. I had to look at the [delegation record](../../../Lab%20Log/2026-11-13-hermes-search-and-delegation.md) to determine whether that second request occurred.

I edit this notebook on Magneto (`magneto-local`).

## Compute

The processor is an Apple M2 Max (2023) in a 14-inch MacBook Pro, with a 12-core CPU (8 performance and 4 efficiency cores). It is Arm64, not x86, so the llama.cpp CPU path and its build flags differ from the EPYC and Threadripper machines.

## Memory

The memory is 64 GB of unified LPDDR5, shared by the CPU and the GPU.

Apple quotes about 400 GB/s. Multiplying the 64 bytes transferred on a 512-bit bus by 6,400 million transfers per second gives 409.6 GB/s. I have no local [STREAM measurement](../../../Test%20Results/methodology.md) with which to compare that figure. In particular, I cannot assume that this machine sustains the 81% of peak I measured on [Galactus](../galactus/README.md). The published rate is about 2.6 times the roughly 150 GB/s I measured there, but that compares a specification with a measurement.

## GPU

The integrated Apple GPU has 38 cores, the M2 Max's larger configuration. llama.cpp uses the Metal backend, not ROCm, so the ROCm split-histogram check and the prefill scheduler patch from the Galactus work do not apply as written; the Metal path has its own scheduler and its own controls.

## Storage

The internal Apple NVMe SSD is 1 TB.

## Inference tests

The [September 30 oMLX record](../../../Test%20Results/Models/qwen-3.8-27b.md) contains Qwen3.8-27B throughput measurements. There is still no STREAM measurement or theoretical-peak-versus-measured ratio on record. The best fleet fit is small-to-mid MoE and dense models that fit inside 64 GB of unified memory, and a cross-architecture check of the decode two-term model (`C + bytes ÷ bandwidth`) on a high-bandwidth unified-memory part with a non-ROCm backend.

## Thermal observations

The September investigation captured Heavy thermal pressure with about 21.6 W GPU power, 942 MHz active frequency, and 84.4% active residency. Earlier Nominal samples around 27–29 W are reported in the conversation but lack recovered captures. These observations do not establish a fixed chassis power limit. The oMLX leaderboard hardware label omits chassis; a 38-core/64-GB M2 Max label alone cannot identify a 14-inch MacBook Pro, 16-inch MacBook Pro, or Mac Studio. [The Magneto investigation](../../../Lab%20Log/undated-magneto-omlx-qwen38.md) separates the observations from the larger-chassis hypothesis.

## Settings recorded September 30

I recorded `Qwen3.8-27B-oQ4e-fp16-mtp` under oMLX 0.6.4 build 2529. Lightning MTP and ANE Prefill are on; DFlash, VLM MTP, TurboQuant KV, and CPU prefill sharing are off. SpecPrefill is saved as on without a draft model recorded, so its execution and benefit remain unverified. The [model note](../../../Test%20Results/Models/qwen-3.8-27b.md#final-settings-for-now-september-30-2026) has the full settings. I stopped the sweep at this point.
