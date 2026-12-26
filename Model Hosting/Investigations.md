# Investigations

[Model hosting](README.md) · [Notebook](../README.md) · [Results by model](../Test%20Results/Models/README.md) · [Results by machine](Machines/README.md) · [Lab log](../Lab%20Log/README.md) · [Findings](Findings.md)

I built [Galactus](Machines/galactus/README.md) to host a personal assistant for my open source projects and research. The first investigations concern the performance of individual models. The later ones examine the additional processing, tool execution and communication involved when I use those models through an agent framework.

The investigations are organized by subject. The [lab log](../Lab%20Log/README.md) gives the chronological record, including the [December 26 decision to use local assistance in developing Technicomp Benchtop Linux](../Lab%20Log/2026-12-26-personal-assistant.md).

## Inference performance

| Investigation | Method and result |
|---|---|
| [1. Baseline measurements](Inference/Memory%20Bandwidth.md) | I estimated generation time from the active weights and measured memory bandwidth. Increasing RAM from 1 TB to 2 TB left sustained bandwidth near 150 GB/s. |
| [2. GLM-5.2 prompt processing](Inference/Prompt%20Processing.md) | I measured the effect of microbatch size before modifying the llama.cpp scheduler. The combined scheduler changes improved prefill by 13.7%. |
| [3. Speculative decoding](Inference/Draft%20Length.md) | I varied draft length and measured the time required to generate accepted tokens. The highest acceptance rate and the highest generation rate occurred at different settings. |

## Inference engines and model placement

| Investigation | Method and result |
|---|---|
| [4. llama.cpp, llAMDa.cpp and Maya](Inference/Inference%20Engines.md) | I incorporated support for newer models into my fork. Its GLM-5.3-Flash performance was nearly identical to upstream in the comparison I could verify. I subsequently used Maya for the Flash models. |
| [5. Long prompts](Inference/Long%20Prompts.md) | Increasing the chunk size improved DeepSeek prefill and reduced GLM-Flash prefill. I selected separate configurations for the two models. |
| [6. Two models on Galactus](Machines/galactus/GPU%20Sharing.md) | I assigned two GPUs each to DeepSeek 1017 and GLM-5.3-Flash. I also measured full GLM-5.3 on four GPUs. DeepSeek 1214 and NemoChonk Flash are the next planned pair. |

## Multiple machines and agent frameworks

| Investigation | Method and result |
|---|---|
| [7. Unified memory](Machines/Unified%20Memory.md) | I measured Qwen on Magneto and SilverSurfer and examined how Hermes delegated tasks from Galactus to a model on the Mac. |
| [8. Research tasks](Agents/Research%20Tasks.md) | I examined the instructions, tool definitions and source material supplied to a model. In one extraction test the text survived but the citation markers did not. |
| [9. Routing and privacy](Agents/Model%20Routing.md) | I propose a comparison of a single large model with several specialized models, accounting for accuracy, total elapsed time and information disclosed by tools. |

For the procedures and controls, see [How I measure inference](../Test%20Results/methodology.md). The [unsuccessful approaches](Unsuccessful%20Approaches.md) include settings that prevented a model from loading and settings that ran successfully but made it slower.
