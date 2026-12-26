# SilverSurfer

[Machines](../README.md) · [Models](../../../Test%20Results/Models/README.md) · [Lab log](../../../Lab%20Log/README.md)

SilverSurfer is the AMD laptop I used to run [Qwen3.8-Flash-Next](../../../Test%20Results/Models/qwen-3.8-flash-next.md) and [NemoChonk Nano](../../../Lab%20Log/2026-12-21-gufo-nano.md) under Gufo. As on [Magneto](../magneto/README.md), the CPU and GPU share a single pool of memory. The allocation failures I encountered with Qwen made it necessary to distinguish physical memory from the amount available to a particular process.

I also used this machine to investigate [what a web extraction tool actually returned](../../../Lab%20Log/2026-12-21-hermes-extraction.md). I would like a small model to handle much of the browsing for the [other models on my network](../../Agents/Model%20Routing.md). The Qwen and Nano tests below tell me what I could load. I have no timing for the browsing task itself.

## Compute

The machine is an HP ZBook Ultra G1a, 14-inch, with an AMD Ryzen AI Max+ PRO 395 ("Strix Halo"): 16 Zen 5 cores and 32 threads.

## Memory

The memory is 128 GB of LPDDR5X-8000, unified and shared by the CPU and the integrated GPU.

The 256-bit bus transfers 32 bytes at a time. At 8,000 MT/s that gives a theoretical bandwidth of 256 GB/s. I have yet to measure the sustained rate with [STREAM](../../../Test%20Results/methodology.md).

The firmware assigns a fixed slice of the 128 GB to the GPU, selectable in the BIOS at 512 MB, 4 GB, 8 GB, and up to 96 GB (75% of RAM); the remainder stays visible to the CPU. That reservation reduces the CPU-visible pool, but it is not a hard ceiling on GPU-accessible memory: the November Gufo run used the shared-memory allocation path and reported 99,994 MiB of GPU usage. The initial 32 GiB reservation and approximately 47 GiB GTT limit were captured; raising the kernel limits alone still left loading unsuccessful. A subsequent load succeeded after advice to reduce the reservation, but the final BIOS value was not read back. See the experiment record for the exact diagnostics and limits on the causal conclusion.

## GPU

The integrated GPU is an AMD Radeon 8060S (RDNA 3.5, 40 compute units), and it is ROCm-capable. It uses the same vendor stack as Galactus's V620s, so I expect most of the Galactus tooling (llama.cpp with ROCm, and the `GGML_SCHED_DEBUG` split-histogram check) to apply. Gufo 0.28.1 identified this unit as **gfx1151**. VMM and llama.cpp split-buffer behavior remain unconfirmed. Galactus's gfx1030 could not do `-sm row`; this part may differ.

## Storage

The NVMe SSD is 8 TB.

## Gufo measurements

On November 2, Gufo 0.28.1 on openSUSE Aeon loaded Qwen3.8-Flash-Next UD-Q4_K_XL with the shared Q8_0 MTP predictor, one session, and a configured 262,144-token context. A retained API timing event reports **318 generated tokens at 29.85 tokens/s on battery**, with 63 prompt tokens processed at 112.32 tokens/s and zero cache hits. The short prompt does not measure sustained prefill.

The summary of the later requests made through Jan records **539–740 tokens/s prefill** at total contexts from 5,563 to 54,781 tokens, with prefix reuse. Its original log attachment is missing from the export, so those rows remain summary-only. The [full record](../../../Lab%20Log/2026-11-02-silversurfer-gufo.md) retains the working command, loading failures, memory observations, and evidence distinctions. There is no controlled Maya comparison, AC-power repetition, full-262K test, or STREAM efficiency measurement in this session.

In December the Q4 Nano export loaded in 14.404 seconds. Gufo reported 73,798 MiB of GPU memory in use and 49,789 MiB available to the host. The [loader output](../../../Test%20Results/Raw%20Data/2026-12-local-inference/README.md#gufo-and-hermes-on-silversurfer) covers one session. Its 1,048,576-token context was the configured capacity.

## Open items

- Measure the STREAM baseline with the RFO correction, per methodology §1.
- Read back the final BIOS reservation and effective memory limits; the successful run did not capture those values.
- Test whether the llama.cpp `-sm` and VMM limits match Galactus's gfx1030; the GPU target is now confirmed as gfx1151.
- Add controlled long-prompt and MTP-off measurements, recover the Jan attachment, and measure `C` and bytes per token for the two-term model.
