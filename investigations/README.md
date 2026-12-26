# Investigations

[Notebook](../README.md) · [Results by model](../results/README.md) · [Results by machine](../hardware/README.md) · [Lab notebook](../results/lab-notebook/README.md) · [Findings](../takeaways/general-principles.md)

I built [Galactus](../hardware/galactus/README.md) to host a personal assistant for my open source projects and research. The first investigations concern the performance of individual models. The later ones examine the additional processing, tool execution and communication involved when I use those models through an agent framework.

The investigations are organized by subject. The [lab notebook](../results/lab-notebook/README.md) gives the chronological record, including the [December 26 decision to use local assistance in developing Technicomp Benchtop Linux](../results/lab-notebook/2026-12-26-personal-assistant.md).

## Inference performance

| Investigation | Method and result |
|---|---|
| [1. Baseline measurements](01-establishing-a-baseline.md) | I estimated generation time from the active weights and measured memory bandwidth. Increasing RAM from 1 TB to 2 TB left sustained bandwidth near 150 GB/s. |
| [2. GLM-5.2 prompt processing](02-following-the-prefill-bottleneck.md) | I measured the effect of microbatch size before modifying the llama.cpp scheduler. The combined scheduler changes improved prefill by 13.7%. |
| [3. Speculative decoding](03-making-speculation-useful.md) | I varied draft length and measured the time required to generate accepted tokens. The highest acceptance rate and the highest generation rate occurred at different settings. |

## Inference engines and model placement

| Investigation | Method and result |
|---|---|
| [4. llama.cpp, llAMDa.cpp and Maya](04-from-the-fork-to-maya.md) | I incorporated support for newer models into my fork. Its GLM-5.3-Flash performance was nearly identical to upstream in the comparison I could verify. I subsequently used Maya for the Flash models. |
| [5. Long prompts](05-tuning-long-prompts.md) | Increasing the chunk size improved DeepSeek prefill and reduced GLM-Flash prefill. I selected separate configurations for the two models. |
| [6. Two models on Galactus](06-sharing-galactus.md) | I assigned two GPUs each to DeepSeek 1017 and GLM-5.3-Flash. I also measured full GLM-5.3 on four GPUs. DeepSeek 1214 and NemoChonk Flash are the next planned pair. |

## Multiple machines and agent frameworks

| Investigation | Method and result |
|---|---|
| [7. Unified memory](07-other-local-machines.md) | I measured Qwen on Magneto and SilverSurfer and examined how Hermes delegated tasks from Galactus to a model on the Mac. |
| [8. Research tasks](08-research-agents.md) | I examined the instructions, tool definitions and source material supplied to a model. In one extraction test the text survived but the citation markers did not. |
| [9. Routing and privacy](09-routing-work.md) | I propose a comparison of a single large model with several specialized models, accounting for accuracy, total elapsed time and information disclosed by tools. |

For the procedures and controls, see [How I measure inference](../results/methodology.md). The [unsuccessful approaches](../takeaways/refuted-hypotheses.md) include settings that prevented a model from loading and settings that ran successfully but made it slower.
