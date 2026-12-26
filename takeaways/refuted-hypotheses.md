# Unsuccessful approaches and unresolved tests

On [Galactus](../hardware/galactus/README.md) I usually kept the routed experts in RAM and the dense computation on the GPUs. Some changes made this workload slower. Others prevented the engine from loading the model or failed to activate. I could measure the effect on throughput only in the first case and in tests that completed with little change. The [measurement guide](../results/methodology.md) and [lab notebook](../results/lab-notebook/README.md) describe the controls.

## Earlier Galactus tests

| Hypothesis / attempt | Verdict | Evidence |
|---|---|---|
| NUMA imbalance explains slow decode | Refuted | Single node (NPS1); `numactl --hardware` |
| Container limits sustained memory bandwidth | No measurable effect | In-container STREAM = host within 1%; cgroups unlimited |
| Threadpool wake latency (`--poll`) | Refuted | poll 0 vs 100 identical across the sweep |
| Strict CPU affinity improves throughput | Depended on thread count | ~9% at t=32; −40% at t=16 strict; STREAM's 2× does not transfer |
| CPU_REPACK (Q4_K 8×8) speeds decode | Refuted | Engaged on 62% of expert bytes; no measurable change |
| Transparent hugepages help | Refuted | No change on GLM-5.2 or Qwen; mmap weights are file pages, not anon |
| `-sm row` for decode | Unsupported on this build | gfx1030 VMM: no — "device does not support split buffers" |
| Pipeline parallelism (`n_copies` > 1) | Allocation failure | Compute-buffer OOM at n_copies 2 and 4 |
| ZenDNN helps | Refuted for these models | Experts are Q4_K/Q5_K on CPU; implicated in v2 crashes; removed |
| HIP managed memory | Regression | 7.2 t/s prefill |
| SMT oversubscription (t=128) | Refuted (harmful) | Decode collapses on every model tested |

The failures below describe the workload and builds I tested. For example, a machine with several NUMA nodes or a workload backed by anonymous pages would change the assumptions behind the NUMA and huge page tests. I use these results to choose which experiments to repeat on another machine. The [findings](general-principles.md) give the corresponding improvements.

## Later engine and allocation tests

A failed run, an inactive option, and a measured slowdown are different outcomes. These later records keep them separate.

| Attempt | Observed outcome | Scope and evidence |
|---|---|---|
| Combined llamda fork as a performance improvement | No useful gain established over upstream in the revision-identified GLM benchmark | [October 22 comparison](../results/lab-notebook/2026-10-22-glm53-build-comparison.md); not a patch-isolated test |
| GLM expert-cache increases | No consistent gain established; some allocation failures | [Placement record](../results/lab-notebook/undated-glm53-flash-placement.md) and [80 GiB capture](../results/lab-notebook/2026-10-29-glm53-expert-cache.md); effective allocations and controls incomplete |
| Requested TP4 on the tested DeepSeek packs/configs | Effective TP2; excluded as TP4 evidence | [October sweep](../results/lab-notebook/2026-10-28-maya-prefill-and-regression.md) and [November layout test](../results/lab-notebook/2026-11-09-deepseek-tp2-and-tp4.md) |
| Automatic DeepSeek prompt chunks in the November 5 sweep | Slower than the tested defaults | [Ten-variant sweep](../results/lab-notebook/2026-11-05-maya-v1154-prefill-and-peer-ar.md); not a result for every release |
| Peer all-reduce in that sweep | Completed runs retained host transport; larger-reserve retest failed before readiness | [Transport logs and retest](../results/lab-notebook/2026-11-05-maya-v1154-prefill-and-peer-ar.md); no successful peer throughput result |
| November full GLM-5.3 Q4 split on four V620s | Corrected split ran at 6.7 tokens/s mean generation and 47 tokens/s at 8K prefill | [November test](../results/lab-notebook/2026-11-09-full-glm53-placement.md) and [December fit](../results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md) |
| December full GLM-5.3 with 512 MiB reserve per GPU | Initialization failed and GPU resources remained allocated during cleanup | Cause unresolved. The 1,024 MiB configuration completed after recovery. [December fit](../results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md#short-benchmarks) |
| GLM-Flash speculative cancellation | Lower observed generation than the retained 1 GiB reserve run | [November reserve/cancellation tests](../results/lab-notebook/2026-11-09-glm-flash-reserve-and-speculation.md); one run per setting |
| Larger effective GLM-Flash prefill chunks | About 21% slower at 32K and 64K targets | [Chunk comparison](../results/lab-notebook/2026-11-09-glm-flash-prefill-chunks.md); 16K versus 8K effective chunks |
| DFlash with requested ANE on Magneto | Slower trial; ANE did no recorded MLP/GDN work | [oMLX record](../results/qwen-3.8-27b.md); does not measure a correctly running ANE-plus-DFlash combination |
| DeepSeek 1214 calibration with TP2 requested | The engine reverted to a layer split because the nine expert blocks would not divide evenly. | [Startup warning](../results/raw-logs/2026-12-local-inference/README.md#deepseek-1214-pack-and-calibration) |
| Gufo with NemoChonk Nano Q8 | The first attempt lacked both weight shards. After the download the provider rejected the export. | [Q4 loaded successfully](../results/lab-notebook/2026-12-21-gufo-nano.md). The Q8 log did not report a memory allocation failure. |

## When I could not tell who had done the work

In November, [DeepSeek discussed delegating a search](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) without a corresponding request to Qwen in the inspected logs. Had I timed that exchange as a Qwen search I would have been measuring the wrong model.

In December I got a [successful web extraction](../results/lab-notebook/2026-12-21-hermes-extraction.md) that omitted the citation markers. A tool could complete successfully and still discard the information I needed to verify an answer. Both cases influenced [how I plan to compare the agents](../investigations/08-research-agents.md).

## When a workaround stopped being necessary

Disabling stream priority allowed a recorded Maya v1.1.36 benchmark to complete after the reported priority-on deadlock. By October 30, that workaround was no longer in use. It remains part of the failure investigation, not a current requirement for every configuration. [Regression record](../results/lab-notebook/2026-10-28-maya-prefill-and-regression.md) · [Later production tests](../results/lab-notebook/2026-10-30-maya-v1141-benchmark.md).

The [Findings](general-principles.md) give the successful results. The [chapters](../investigations/README.md) show how both useful and unsuccessful tests shaped the next decision.
