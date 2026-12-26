# Local AI assistance for Technicomp Benchtop Linux

[Lab notebook](README.md#december-2026) · [Model results](../README.md) · [Agent evaluation](../../investigations/08-research-agents.md) · [Model routing](../../investigations/09-routing-work.md)

**December 26, 2026 · Project status and development decision**

## Objective

I built [Galactus](../../hardware/galactus/README.md) to host a personal AI assistant for the research and open source development I do at [Technicomp Labs](https://technicomplabs.io/). I have met that objective. By the end of 2026 I plan to switch from Claude to my local assistant for help developing Technicomp Benchtop Linux.

## Technicomp Benchtop Linux

I started [Technicomp Benchtop Linux](https://technicomplabs.io/benchtop/) while [studying the delay between an upstream security fix and its availability to Linux users](https://technicomplabs.io/research/#technicomp-benchtop-linux-tcbl). Benchtop is an immutable GNOME workstation distribution derived from openSUSE Aeon. I build it from a tested openSUSE Tumbleweed snapshot. System updates take effect when I boot the new snapshot, and I can revert to the preceding one.

I run the alpha on my internal computers. The [development notebook](https://github.com/pauldmartinphd/benchtop-linux-notebook) documents the design and the [build configuration](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/Build%20Configuration.md). The openSUSE Build Service (OBS) builds the packages and publishes the [x86-64 installer ISO](https://download.opensuse.org/repositories/home:/technicomp:/benchtop:/installer/images/iso/). The current installer uses Agama to install the system over the network.

The [source repositories](https://github.com/TechnicompLabs), [build log](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Build%20Log) and [installation test results](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Test%20Results/Agama%20VM) are public. Running inference locally lets me consult the assistant about changes in my working tree and the results of my tests without sending either to an external inference service.

## Basis for the decision

The [Kimi and Qwen experiments](2026-03-23-galactus-build.md) showed how much response time depended on the placement of the model weights and the configuration of system memory. By [November](2026-11-10-maya-dual-model-production.md) I could keep DeepSeek 1017 and GLM-5.3-Flash resident on separate pairs of GPUs. I described the effect on interactive use in [Dividing four GPUs between two models](https://technicomplabs.io/blog/2026/11/sharing-galactus/).

For development, the agent framework also needs to retrieve the files that correspond to the revision I am testing. For example, on [December 5](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/Build%20Log/2026-12-05.md) I retired the self-installing image and its `tik` installer. An assistant looking up an installation problem could retrieve an accurate description of that procedure from my build log and apply it incorrectly to the Agama installer.

My decision to switch is based on the utility of the system for my own projects. The notebook contains no controlled comparison with Claude on Benchtop Linux development tasks. The [December delegation test](2026-12-10-hermes-delegation.md) measured a tool inventory, and the [inference benchmarks](../README.md) measured prompt processing and generation. Neither measured how long it took me to identify the configuration responsible for the behavior I observed during an installation.

## Further measurements

For a development task I would record the source revision, the question I was investigating, the information available to the assistant and the evidence I used to evaluate its response. I would include the time I spent checking the explanation, correcting any errors and testing the change. This would allow me to distinguish a reduction in inference time from a reduction in the time it takes me to resolve the problem.

I describe a [proposed comparison using the December installation records](../../investigations/09-routing-work.md#proposed-software-development-test) in the investigation of model routing.
