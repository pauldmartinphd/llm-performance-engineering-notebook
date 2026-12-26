# Reference notes and proposals

[Model hosting](../Model%20Hosting/README.md) · [Notebook](../README.md) · [Lab log](../Lab%20Log/README.md) · [Results by model](../Test%20Results/Models/README.md)

I use these notes to keep track of why I considered a model or an experiment. The [lab log](../Lab%20Log/README.md) records what I actually tried.

## Model selection and research agents

- [Which models are worth running locally?](2026-12-model-selection.md) combines the November 26 shortlist with the December survey, the proposed DeepSeek 1214 and NemoChonk Flash pairing, and the Kimi engine discussion.
- [Cost per accepted task](lower-cost-agents.md) examines the referral, batching and adapter studies that suggested the [research comparison](../Model%20Hosting/Agents/Research%20Tasks.md).

I am using these proposals to design a [comparison of models working together](../Model%20Hosting/Agents/Model%20Routing.md). The December 25 export dates identify the copies of the conversations, which began on different dates.

## Teaching material

I used a [local reverse engineering exercise](Teaching/2026-11-16-rea-workshop/README.md) to demonstrate tool use in a team workshop. I kept the teaching material here and recorded [the setup problems and follow-up](../Lab%20Log/2026-11-16-rea-classroom-demo.md) in the log.

## September 30 archive

I saved the following five files from my article folder on September 30, 2026. The [manifest](source-manifest.json) records their original filenames and SHA-256 values. I kept the files as received, including earlier edits. Their subject dates and the dates of the surviving copies therefore differ.

| Source | Date and status | Use in this notebook |
|---|---|---|
| [Galactus build notebook](2026-03-23-galactus-build.md) | March 23 subject date; September 30 edited copy | Container/device setup, compiler choice, DIMM replacement, placement patterns, unsuccessful trials, and the complete production command. [March entry](../Lab%20Log/2026-03-23-galactus-build.md) separates those conditions from later benchmarks. |
| [Open-weights survey](2026-07-31-open-weights-survey.md) | July 31 shortlist; September 30 source checks | OCR, speech, and translation candidates. External scores and runtime support guide selection; the note contains no completed local deployment comparison. |
| [Practical local frontier stack](2026-09-13-local-frontier-stack.md) | September 13 comparison; September 30 edited copy | A proposed role table, quantization distinctions, and a Jan/HIP/Vulkan observation. The overlapping public essay uses the material on benchmark equivalence; this copy preserves the dated candidates. |
| [September frontier-model roundup](2026-09-13-frontier-model-roundup.md) | September 13 snapshot; September 30 edited copy | Architecture and cost-accounting questions. Its recorded index and endpoint values are historical notes, with live links that do not reproduce an archived September result. |
| [Local AI infrastructure proposal](undated-local-ai-infrastructure-proposal.md) | Original date unspecified; edited September 30 | Proposed two-node residency and scheduling. The record establishes neither simultaneous fit nor a validated hierarchy of model quality. |

## What can be carried into a deployment decision

The practical-stack note proposes a compact default, an efficient agent, a serious default, a maximum local escalation model, and an alternative lineage. Its named candidates are dated choices, rather than results of a local routing evaluation. The useful part is the distinction between roles and the evidence each role requires: quality on the intended tasks, intervention needed, latency, and actual runtime support.

The Max+ 395 observation is more concrete. The note records roughly 3 tokens/s for Qwen27 through Jan's selected HIP path and a much faster Vulkan path, without a numerical Vulkan rate or a complete matched recipe. Jan was installed as a Flatpak. This makes the runtime/backend path a reasonable suspect, but it does not identify sandbox permissions as the cause. It remains an observation for that machine, separate from the oMLX measurements on Magneto.

The architectural notes distinguish total storage from active work. Quantization width, additional lookup tables, MTP weights, cache state, and runtime buffers all affect residency; nominal active parameter count cannot account for them. Their vendor links provide specifications to consult for a selected revision. The rankings describe the candidates I considered at the time.

The two-node proposal similarly separates residency from execution capacity. Keeping several models loaded may avoid a reload, but those models still share memory bandwidth and accelerator resources when they run. Its system-RAM ledger is:

```text
sum(host weight allocations) + sum(host cache allocations)
    + runtime/staging + operating-system reserve < usable host RAM
```

Each GPU needs a separate ledger for its weights, caches, and buffers. A GPU copy does not remove a retained host copy from the host budget. Until the selected files, context allocations, and concurrent workloads are accounted for, keeping every proposed model available without swapping remains an objective.

Model agreement also does not supply independent confirmation. A primary source, checked calculation, or reproduced result can support a claim that several models happen to repeat incorrectly. The proposed workflow remains useful as a division of responsibilities, provided evidence collection and review retain that distinction.

## Comparing the proposals with subsequent results

The [August comparison](../Lab%20Log/2026-08-15-to-16-common-baseline-2tb.md) used five models on one Galactus build. The [Magneto measurements](../Lab%20Log/undated-magneto-omlx-qwen38.md) used oMLX on a different machine. In [November](../Lab%20Log/2026-11-10-maya-dual-model-production.md) I did leave two services loaded on Galactus, but the individual model timings do not establish how quickly they could respond to simultaneous requests.

## Historical notebook background

The [July background and source ledger](2026-07-notebook-background.md) preserve the original notebook introduction, hardware/model detail, and compilation history. The current [reading guide](../Lab%20Log/overview.md) explains how to navigate the lab notebook.
