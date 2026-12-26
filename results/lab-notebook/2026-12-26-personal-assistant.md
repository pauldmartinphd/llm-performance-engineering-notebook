# Local AI assistance for TechniComp Benchtop Linux

[Lab notebook](README.md#december-2026) · [Model results](../README.md) · [Agent evaluation](../../investigations/08-research-agents.md) · [Model routing](../../investigations/09-routing-work.md)

**December 26, 2026 · Project status and development decision**

## Objective

I maintain a number of open source and research projects, ranging from modifications to firmware to the development of my own Linux distribution. My objective in building [Galactus](../../hardware/galactus/README.md) was to have a personal AI assistant available to me across these projects. I wanted the capabilities of a frontier model while retaining control over the software I ran and the source code, documents and experimental data I made available to it.

I have met that objective. The system now provides the level of assistance I need for my research and development projects.

## TechniComp Benchtop Linux

TechniComp Benchtop Linux is a working Linux distribution that I develop and maintain. It is in alpha, and I run it on my internal computers. The installation CD images are hosted on the Open Build Service (OBS).

I currently use Claude to assist me with development of the distribution. By the end of 2026 I plan to switch to my locally hosted AI infrastructure for that purpose.

## Basis for the decision

The early [Kimi and Qwen experiments](2026-03-23-galactus-build.md) established how much the placement of model weights and the configuration of system memory affected response time. By [November](2026-11-10-maya-dual-model-production.md) I could leave DeepSeek 1017 and GLM-5.3-Flash loaded on separate pairs of GPUs. I could consult either model without interrupting my work to reload several hundred gigabytes of weights.

For development, the utility of the assistant depends in large part on the agent framework. For example, when I investigate a build failure, I may need to compare the diagnostic with the source and build configuration for a particular revision. If the framework retrieves source from a different revision, the model may give a plausible explanation for an error that could not have occurred in the code I compiled. I need to be able to examine the evidence the assistant used.

My decision to switch is based on the utility of the system for my own projects. The notebook contains no controlled comparison with Claude on Benchtop Linux development tasks. The [December delegation test](2026-12-10-hermes-delegation.md) measured a tool inventory, and the [inference benchmarks](../README.md) measured prompt processing and generation. Neither measures the time required to diagnose and correct a build failure.

## Further measurements

For a development task I would record the source revision, the question I was investigating, the information available to the assistant and the evidence I used to evaluate its response. I would include the time I spent checking the explanation, correcting any errors and testing the change. This would allow me to distinguish a reduction in inference time from a reduction in the time it takes me to resolve the problem.

I am also investigating [how to divide requests among several models](../../investigations/09-routing-work.md). Whether a particular combination improves response time while preserving accuracy remains an experimental question.
