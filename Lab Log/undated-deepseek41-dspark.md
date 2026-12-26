# Running DeepSeek-V4.1 without the drafter

[Lab log](README.md) · [Investigation 3](../Model%20Hosting/Inference/Draft%20Length.md)

DeepSeek-V4.1 generated 256 tokens at 11.2 tokens/s with an 8192-token context and the target model alone. When I added DSpark, the engine failed to allocate 2464.20 MiB on ROCm0 while loading the drafter. I therefore have only one side of the comparison. The successful tests with V4-Flash-0731 involved a different checkpoint.

**Date:** Unknown. [Raw record](../Test%20Results/Raw%20Data/2026-10-21-flash-experiments/DeepSeekV4Flash%20Experiments.txt).

**Build clarification, October 22, 2026:** I ran the V620 tests with the V620 patches, the older DeepSeek implementation, GLM-5.3 MTP support, and my round-robin prefill patch merged together. These results describe that combined build, before I replaced the DeepSeek implementation with Unsloth's newer port. The executable reports `b0-unknown`, so the log does not identify the exact commit.

I saved the commands for a four-way comparison of expert placement and speculation. I have no output from those commands.

The target was the eleven-shard Q4_K_M export from `vcruz305/DeepSeek-V4.1-Flash-GGUF`; the draft download came from `JigSawPT/DeepSeek-V4.1-Flash-DSpark-GGUF`. The historical V620 executable reported `b0-unknown`. With 32 threads, an 8,192-token context, flash attention, `--load-mode none`, greedy decoding, and a 256-token limit, the ZFS prompt produced **11.2 generated tokens/s**. Its command did not explicitly request CPU-MoE placement or a tensor split. The output was recognizable but unfinished reasoning, not a complete answer or a correctness check.

The DSpark command requested draft GPU offload and n-max 2. After about four minutes fifty seconds, ROCm0 could not allocate another **2464.20 MiB**, and the draft model failed to load. The log labels the earlier `ctx_other` message as normal during fitting. The allocation failure stopped the test before I could measure generation speed or draft acceptance.

The remaining commands specify equal layer-split weights across four GPUs, cache zero, and n-max 5 for DSpark, with speculation off/on crossed against automatic/forced-RAM expert placement. There is no corresponding output. I cannot fill those four cells from the earlier two launches, which used different settings.

I did not run a round-robin-off control in this capture, so the target-only timing does not isolate the scheduler patch's effect.

## Replacing the older port with Unsloth

I replaced the older V4.1 port with Daniel Han and Unsloth's implementation, as described in [the AMD fork notes](2026-10-21-llamda-amd-fork.md). I documented the pairing of the Unsloth V4.1-Flash-1017 target export and matching DSpark sidecar. I have not benchmarked that pairing. The vcruz305/JigSawPT run used different exports and an older implementation, so I need a new run with the source revision, GGUF identity, launch settings, and speculation statistics to evaluate the replacement.

I also documented the reported prompt-prefix reuse issue and the `cache_prompt: false` workaround. That issue affects the newer integration; it does not explain the VRAM allocation failure in this earlier test.

I measured the earlier [DeepSeek-V4-Flash-0731 DSpark result](2026-08-15-to-16-common-baseline-2tb.md) with another model revision and build. I cannot use it to fill the missing V4.1 DSpark result.
