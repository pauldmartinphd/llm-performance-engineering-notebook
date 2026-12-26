# Speculative decoding on hybrid CPU-MoE systems

[Inference](README.md)

This note covers what the speculative decoding tests have in common, alongside the [methodology](../../Test%20Results/methodology.md). The per-model numbers are in [glm-5.2](../../Test%20Results/Models/glm-5.2.md) and [deepseek-v4-flash](../../Test%20Results/Models/deepseek-v4-flash.md).

In these experiments a smaller predictor helps the larger model generate its own answer. The larger model checks the proposed tokens. When I [delegate a task](../Agents/Research%20Tasks.md), I ask another model to produce an answer of its own and have to decide how I will check it. A draft acceptance rate tells me nothing about the reliability of that second answer.

## December 16, 2026 · DSpark with DeepSeek 1214

During [calibration on four V620s](../../Lab%20Log/2026-12-16-deepseek-1214.md), drafting increased the combined generation rate from 15.2 to 24.2 tokens/s. Each mode produced 384 tokens apiece for chat, code and tool calls. The improvement ranged from 15.0 to 18.7 tokens/s for chat and from 15.1 to 30.0 for tool calls. The mix of requests will therefore affect the gain I see in daily use.

## October 23: Maya on four V620s

The [Maya measurements](../../Lab%20Log/2026-10-23-maya-glm53-speculation.md) add two successful speculative configurations: GLM-5.3-Flash UD-Q4_K_XL at **31.6 versus 19.9 tokens/s (+58.8%)**, and DeepSeek-V4.1-Flash-1017 UD-Q8_K_XL, as identified in the conversation, at **29.3 versus 21.2 (+38%)**, with 69% draft acceptance for DeepSeek. Each gain is measured within its own workload; the two models use different benchmark procedures. Maya’s actual DeepSeek model path and effective configuration remain uncaptured; the calibration output establishes the reported throughput and draft acceptance.

GLM's default two-GPU speculative head and MTP_KEEP=2 gave the highest observed throughput in the manual sweeps. These controls are different from llama.cpp's requested draft length. The initial default run measured 29.4 tokens/s, so the smaller KEEP differences require repeated trials before assigning a reliable ranking. The older cost model below describes the earlier llama.cpp experiments; it is not a fitted explanation of Maya's new results.

## Why it works on a memory-bound system (earlier llama.cpp tests)

The decode cost per token is C + S. C is the amortizable part: the GPU dense path, synchronization, and launch. S is the CPU expert streaming, which is bandwidth-bound. Speculation verifies n+1 tokens in one pass, so it pays C once per cycle instead of once per token. On top-k-of-many MoE routing, however, the drafted tokens activate nearly disjoint expert sets, so the system pays S almost in full for each verified token. This is the verify tax. Three consequences follow:

- The gain scales with C ÷ (C + S), so models with a light active-expert footprint speculate better.
- The optimum draft depth is shallow: 2 to 3 on Galactus, on both models tested.
- Within this approximation, the ceiling is 1 ÷ S; it assumes expert streaming remains the per-token cost that speculation cannot amortize.

| Model (Galactus) | C (ms) | S (ms) | S share | Measured gain | Ceiling (1/S) |
|---|---|---|---|---|---|
| GLM-5.2 (Q4_K experts, 40 B active) | ~90 | ~91 | 50% | +31% (MTP n=2 → 7.1 t/s) | ~11 t/s |
| DS-V4-Flash (MXFP4 experts, 13 B active) | ~70 | ~29 | 30% | +45% (DSpark n=3 → 14.7 t/s) | ~35 t/s |

C and S are fitted estimates, and the gains in this table are the earlier measurements. The August common-build repeats were GLM-5.2 **6.6 ± 0.3 t/s** (+25% ± 6) and DeepSeek-V4-Flash **14.1 ± 0.7 t/s** (+36% ± 7). See [the August common baseline](../../Lab%20Log/2026-08-15-to-16-common-baseline-2tb.md). Since I did not capture acceptance rates in Session 10, explanations based on acceptance remain hypotheses.

## Methods in llama.cpp (as of August 2026)

- `draft-mtp` uses the model's own NextN head and needs no external file, but it requires architecture support. glm-dsa has it; deepseek4 needs a separate MTP GGUF, and the 0731 checkpoint shipped none.
- `draft-dflash` and `draft-dspark` use an external block-diffusion drafter (`-md`) of architecture `dflash`, with the trained block size in the `dflash.block_size` metadata. DSpark adds a Markov head and a confidence head. `--spec-draft-n-max` clamps to the block size: block−1 for DFlash and block for DSpark.
- The `ngram-*` methods are model-free; I did not test them here.

## Flags and findings

The flag set is `--spec-type <type> [-md <drafter> -ngld 99] --spec-draft-n-max N`. I sweep N from 1. The peak was at 2 to 3 on Galactus; the "hybrids only gain at n=1" pattern reported in llama.cpp PR #25784 did not hold on Galactus. `--spec-draft-p-min` (confidence truncation) did not establish an improvement on the technical-prose prompt. Several truncated configurations converged around 13.3–13.4 t/s, but the results were not uniformly monotonic and one setting had conflicting reports. An overly pessimistic confidence head was the proposed explanation, not a measured diagnosis. One untested hypothesis is that p-min helps on low-acceptance domains, such as creative text. Benchmark at `--temp 0`. Acceptance is strongly domain-dependent; the PR #25784 data ranges from about 0.22 for creative text to about 0.77 for math.

## Measurement rules

In the tested builds, llama-cli required terminal-aware capture: `tee` breaks its terminal display, and `--log-file` drops the info-level acceptance and timing lines. Capture with `script -q <file> -c "<command>"`, or benchmark through `llama-server` (the `/completion` JSON `timings`; the logs print `draft acceptance`). `llama-bench` does not support speculation. The full flag set belongs with every number. I had to add a conditions ledger to Session 10’s table after the fact. The proposed [rerun protocol](../../Test%20Results/experiments/session-10-rerun.sh) is retained as history; the August common baseline superseded it with the common-build measurements. The original p-min conflict remains part of Session 10’s record.
