# Inference performance

[Model hosting](../README.md) · [Machines](../Machines/README.md) · [Results by model](../../Test%20Results/Models/README.md) · [Measurement method](../../Test%20Results/methodology.md)

I measure prompt processing and token generation separately. The first determines much of the wait when I submit a long document. The second often accounts for most of the elapsed time when I ask for a long answer to a short prompt.

## Placement and scheduling

| Subject | What I use when configuring a model | Evidence |
|---|---|---|
| [Memory bandwidth](Memory%20Bandwidth.md) | I account for the active weights the CPU reads per token and the memory channels available to it. Adding capacity alone gave me little additional bandwidth. | [STREAM before and after the RAM upgrade](../../Lab%20Log/2026-08-15-stream-rebaseline-2tb.md) |
| [Prompt processing](Prompt%20Processing.md) | I check the effective microbatch before changing the scheduler. A 512-token prompt could not exercise a microbatch of 4,096. | [July diagnostic](../../Lab%20Log/2026-07-14-0700-baselines-and-memory-bandwidth.md) and [scheduler patch](../../Test%20Results/patches/README.md) |
| [Inference engines](Inference%20Engines.md) | I used llama.cpp for the common baseline and Maya for the later Flash deployments. I keep a separate baseline for each build and checkpoint. | [August comparison](../../Test%20Results/Models/README.md#august-comparison-on-galactus) and [Maya tests](Inference%20Engines.md#maya-results) |

## Prompt processing and generation

I selected [32K chunks and an 800 MiB ring](Long%20Prompts.md) for DeepSeek 1017. GLM-5.3-Flash performed better with 8K effective chunks. I keep these settings with the [November configuration](../../Lab%20Log/2026-11-10-maya-dual-model-production.md#selected-layout). I still need to establish which settings transfer to DeepSeek 1214.

For [speculative decoding](Speculative%20Decoding.md) I compare the time taken to generate the accepted output. Increasing the [draft length](Draft%20Length.md) can raise the acceptance rate while reducing the number of tokens I receive per second.

For the [next two-model test](../Machines/galactus/GPU%20Sharing.md#the-next-pair), I need to record the actual GPU assignments, new and cached prompt tokens, the wait for the first token and generation during the other model’s prefill. The [measurement notes](../../Test%20Results/Measurement%20Errors.md) describe errors that affected earlier comparisons.
