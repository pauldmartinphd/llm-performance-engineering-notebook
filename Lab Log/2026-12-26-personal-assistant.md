# Local AI assistance for Technicomp Benchtop Linux

[Lab log](README.md#december-2026) · [Model results](../Test%20Results/Models/README.md) · [Agent evaluation](../Model%20Hosting/Agents/Research%20Tasks.md) · [Model routing](../Model%20Hosting/Agents/Model%20Routing.md)

**December 26, 2026 · Project status and development decision**

## Objective

My original objective was to host a personal AI assistant on [Galactus](../Model%20Hosting/Machines/galactus/README.md) for my research and open source projects at [Technicomp Labs](https://technicomplabs.io/). I can now use it to search documents, run code and examine the results on my own hardware. By the end of 2026 I plan to switch from Claude to my local assistant for help developing Technicomp Benchtop Linux.

## Technicomp Benchtop Linux

I started [Technicomp Benchtop Linux](https://technicomplabs.io/benchtop/) while [studying the delay between an upstream security fix and its availability to Linux users](https://technicomplabs.io/research/#technicomp-benchtop-linux-tcbl). Benchtop is an immutable GNOME workstation distribution derived from openSUSE Aeon. I build it from a tested openSUSE Tumbleweed snapshot. System updates take effect when I boot the new snapshot, and I can revert to the preceding one.

I run the alpha on my internal computers. The [development notebook](https://github.com/pauldmartinphd/benchtop-linux-notebook) documents the design and the [build configuration](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/System%20Design/Build%20and%20Packaging/README.md). The openSUSE Build Service (OBS) builds the packages and publishes the [x86-64 installer ISO](https://download.opensuse.org/repositories/home:/technicomp:/benchtop:/installer/images/iso/). I successfully installed Benchtop over the network using Agama.

The [source repositories](https://github.com/TechnicompLabs), [build log](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Build%20Log) and [installation test results](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Test%20Results/Agama%20VM) are public. Running inference locally lets me consult the assistant about changes in my working tree and the results of my tests without sending either to an external inference service.

## Basis for the decision

The [Kimi and Qwen experiments](2026-03-23-galactus-build.md) showed how much response time depended on the placement of the model weights and the configuration of system memory. By [November](2026-11-10-maya-dual-model-production.md) I could keep DeepSeek 1017 and GLM-5.3-Flash resident on separate pairs of GPUs. I described the effect on interactive use in [Dividing four GPUs between two models](https://technicomplabs.io/blog/2026/11/sharing-galactus/).

For development, the agent framework also needs to retrieve the files that correspond to the revision I am testing. For example, on [December 5](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/Build%20Log/2026-12-05.md) I retired the self-installing image and its `tik` installer. When I ask about a particular build, I need the assistant to determine which installer that build used and cite the corresponding configuration.

My decision to switch is based on the utility of the system for my own projects. The notebook contains no controlled comparison with Claude on Benchtop Linux development tasks. The [December delegation test](2026-12-10-hermes-delegation.md) measured a tool inventory, and the [inference benchmarks](../Test%20Results/Models/README.md) measured prompt processing and generation. Neither test measured how long it took me to complete a development task.

## Further measurements

I am continuing to measure inference performance as I distribute the work among models on several servers. I also want to determine how the choice of model and the tools available to it affect the accuracy of an answer and the time I spend checking it.

For a development task I would record the source revision, the question I was investigating, the information available to the assistant and the evidence I used to evaluate its response. I would include the time I spent checking the explanation, correcting any errors and testing the change. This would allow me to distinguish a reduction in inference time from a reduction in the time it takes me to complete the task.

I describe a [proposed comparison using the December installation records](../Model%20Hosting/Agents/Model%20Routing.md#proposed-software-development-test) in the investigation of model routing.
