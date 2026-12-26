# 3. Speculative decoding

[Previous: the prefill bottleneck](02-following-the-prefill-bottleneck.md) · [Investigations](README.md) · [Next: the fork and Maya](04-from-the-fork-to-maya.md)

The July scheduler change reduced the time required to read the prompt. It had essentially no effect on generation. Since I needed the preceding token to predict the next one, I could not simply increase the batch size as I had done for prefill.

With **speculative decoding**, a less expensive predictor proposes several tokens and the target model checks them together. The time saved depends on how many it accepts and how much time both models spend producing and checking the proposed sequence. I tested multi-token prediction (MTP) and, for DeepSeek, a separate DSpark drafter.

## Drafter Compatibility

Some exports and builds could not initialize the required path. Qwen's MTP failed to initialize in the August common-baseline record. An earlier DeepSeek-V4.1 attempt completed target-only generation at 11.2 tokens/s, then failed to allocate about 2464 MiB while loading the drafter.

The [DeepSeek log](../results/lab-notebook/undated-deepseek41-dspark.md) gave me a useful clue about placement. I could fill the cards with enough of the main model to run it and leave too little space for the model I wanted to use to speed it up.

## Acceptance and Throughput

On [August 7](../results/lab-notebook/2026-08-07-deepseek-v4-dspark-acceptance.md) I tried changing how far ahead DSpark drafted for DeepSeek-V4-Flash-0731.

| Maximum draft length | Draft acceptance | Generation, tokens/s |
|---|---:|---:|
| 1 | 78.9% | 12.83 |
| 2 | 67.6% | 14.45 |
| 5 | 40.0% | 12.22 |

Each timing covers 256 generated tokens. The logs do not establish an exact build or identical settings outside draft length, so they are not a fully controlled sweep. Even so, they show a useful pattern: the highest acceptance fraction was not the fastest run, and the longest draft was not the fastest either.

A longer draft can yield more accepted tokens per cycle while making that cycle more expensive. The same set also contains a second length-five capture at 11.35 tokens/s with the same acceptance counts. Counts cannot replace elapsed time or repeated trials.

## Common-Build Results

In [August I repeated speculation on the same build used for the five-model baseline](../results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md). The ordinary baseline used llama-bench. The speculative runs used a ZFS explanation prompt in llama-cli with greedy decoding. They are separate workloads, which limits the precision of the comparison.

| Model | Ordinary baseline | Speculative generation | Approximate gain over baseline |
|---|---:|---:|---:|
| GLM-5.2 | 5.30 | 6.6 ± 0.3 | 25% |
| DeepSeek-V4-Flash-0731 | 10.34 | 14.1 ± 0.7 | 36% |

Rates are tokens/s. The speculative spreads summarize two repetitions; they are not confidence intervals. Timing varied by about 9%, so close settings could not be ranked from one run. [The recovered commands and repetitions](../results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md#individual-runs-and-benchmark-file-checks) preserve the underlying evidence.

These results made speculation worth carrying into later testing. They did not establish a universal draft length or a gain on every kind of answer.

## Maya Results

The October 23 Maya tests used a different engine and newer models. They should not be merged into the August baseline, but their controls answered the same question more directly.

| Model and test | Without speculation | With speculation | Within-test gain |
|---|---:|---:|---:|
| GLM-5.3-Flash, three-answer benchmark | 19.9 | 31.6 | 58.8% |
| DeepSeek-V4.1-Flash-1017, DSpark calibration | 21.2 | 29.3 | 38% |

The GLM run generated three distinct answers of up to 256 tokens. The DeepSeek calibration measured 1152 tokens per mode after warm-up and reported 69% draft acceptance. These are separate tests, not a model-to-model ranking.

GLM's default run also measured 29.4 tokens/s on an earlier pass. Changing its speculative head from two GPUs to one or three reduced the observed rate. Several draft-expert settings were close to the default, but none established a better choice. I kept the working defaults rather than treating one favorable run as a precise optimum.

## Conclusions

The later [two-GPU GLM-Flash tests](../results/lab-notebook/2026-11-09-glm-flash-reserve-and-speculation.md) confirmed that native MTP was active. Measuring its speedup would require a run with MTP disabled.

I kept the [cost calculation and individual cases](../takeaways/speculative-decoding.md) because I ran into a related question later with agents. How much work does the larger model have to repeat before the small model has saved me any time? In speculative decoding the larger model checks the proposed tokens. When I [delegate a search](08-research-agents.md), I have to decide what constitutes an adequate check on the answer.

At this point I was still having trouble getting support for new models and their drafters into the same build. I [assembled a fork of llama.cpp](04-from-the-fork-to-maya.md) to try to solve that problem.
