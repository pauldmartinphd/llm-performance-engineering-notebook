# Findings

[Notebook](../README.md) · [Results by model](../results/README.md) · [Results by machine](../hardware/README.md) · [Lab notebook](../results/lab-notebook/README.md) · [Investigations](../investigations/README.md)

The measurements below show how changes to the hardware and software affected inference on my machines. I am still investigating [how those changes affect the time I spend on a research task](../investigations/08-research-agents.md). My [decision to use the assistant for Technicomp Benchtop Linux development](../results/lab-notebook/2026-12-26-personal-assistant.md) reflects my experience with the system. I have yet to conduct a controlled comparison with Claude on development tasks.

## Expert placement and host memory

With [Kimi K2.5](../results/kimi-k2.5.md), I measured 2.0 tokens/s with eight complete layers on the GPUs and 4.0 with the experts on the CPU and the rest of the model on the GPUs. With [Qwen 3.5 397B](../results/qwen-3.5-397b.md), replacing the memory modules on the motherboard increased generation from 8.5 to 12.4–12.7 tokens/s without changing which experts were on the GPUs. These results motivated separate measurements of host memory bandwidth and GPU utilization.

## Large models can be useful without fitting in GPU memory

The four V620s on Galactus have about 120 GiB of usable memory between them. The DeepSeek 1017 weights alone occupy 473.46 GiB. With most of the experts in system RAM, I measured **29.3 generated tokens/s for DeepSeek-V4.1-Flash** and **31.6 for GLM-5.3-Flash** on October 23. I ran the two models separately with different workloads.

[Experiment and controls](../results/lab-notebook/2026-10-23-maya-glm53-speculation.md) · [Why the work moved to Maya](../investigations/04-from-the-fork-to-maya.md)

## GLM-5.2 read the prompt faster with a larger microbatch

In July I increased the microbatch from 512 to 8,192 tokens while keeping the prompt length fixed at 8,192. With GPU operation offload, GLM-5.2 processed the prompt at **25.90 tokens/s with the smaller microbatch** and **104.97 with the larger one**. At the smaller batch, offload was slower than the CPU-expert control. At the larger batch, it was about three times as fast as that control.

Larger batches let the engine reuse transferred weights. The early tests had used a smaller microbatch than the one requested.

[Complete ladder](../results/lab-notebook/2026-07-14-1108-v3-diagnostic-run.md#follow-up-tests-and-hardware-monitoring) · [Scheduler investigation](../investigations/02-following-the-prefill-bottleneck.md)

## Removing a wait helped where distribution alone did not

When I distributed the work across the GPUs in July, GLM-5.2 prefill went from 104.97 to 105.71 tokens/s. The scheduler still waited for the routing indices to come back from the GPU. When I also removed that wait, prefill rose to **119.36 tokens/s**, a **13.7% gain** over the original rate.

Token generation held at 5.51 tokens/s in the matched comparison.

[Patch experiment](../results/lab-notebook/2026-07-21-prefill-patch.md) · [Exact edits](../patches/prefill/README.md)

I did not get the same result when I compared [my fork with upstream llama.cpp](../results/lab-notebook/2026-10-22-glm53-build-comparison.md) on GLM-5.3-Flash. The fork processed the 8K prompt at 284.20 tokens/s and upstream at 284.36. That test used a different model and combined several changes. The July result still stands for the patch I tested on GLM-5.2.

## Effect of speculative decoding

Maya's GLM-Flash comparison measured **19.9 tokens/s without speculation and 31.6 with it**, a **58.8% gain**. DeepSeek's separate DSpark calibration measured **21.2 and 29.3**, a **38% gain**.

The draft model costs time per step. In the draft-length tests, a higher acceptance rate did not always produce more tokens per second.

[Speculation chapter](../investigations/03-making-speculation-useful.md) · [October A/B and calibration](../results/lab-notebook/2026-10-23-maya-glm53-speculation.md)

## DeepSeek prefill time at 64K

On October 28 I changed the size of the chunks DeepSeek processed at a time and the amount of memory available for transfers. With **32K chunks and an 800 MiB transfer ring**, prefill rose from about **434 to 480 tokens/s**. At those rates, processing 65,536 tokens would take 151 and 137 seconds, respectively, a reduction of approximately 14 seconds.

Repeating the original settings at the end reproduced the opening baseline. Later production runs with fresh requests stayed near the selected rate.

[Full sweep](../results/lab-notebook/2026-10-28-maya-prefill-and-regression.md) · [Long-prompt chapter](../investigations/05-tuning-long-prompts.md)

## November operating choices

| Choice | What the tests showed | What remains unresolved |
|---|---|---|
| DeepSeek FP16-output prefill on two V620s | Median rates of 389.55, 501.95 and 589.70 tokens/s at 8K, 16K and 32K were about 23–30% above the TP2 fallback on the same version. | I did not alternate the runs with a requested TP2 control or compare answer quality. |
| GLM-Flash reserve reduced from 3072 to 1024 MB per GPU | Mean generation rose from 18.7 to 21.5 tokens/s in successive runs. | With one run per setting, I cannot separate the effect of the reserve from placement and warm-up. |
| GLM-Flash INT8 KV | Average generation was about 11–13% faster than with FP16 KV. Long prefill remained near 292 tokens/s. | Short samples varied. I did not measure answer quality or fill the context window. |
| Two resident Maya services | In November I assigned two V620s to each model. I timed the models separately. | No controlled overlapping-request benchmark of the final pair |

The [two-model chapter](../investigations/06-sharing-galactus.md) connects these choices to the experiments. The [other-machines chapter](../investigations/07-other-local-machines.md) records the separate M2 Max and Ryzen AI Max+ results.

## Full GLM-5.3 on four GPUs

In December I was able to run the [full GLM-5.3 model](../results/glm-5.3.md) on all four GPUs with Maya. Changing how I scheduled prompt processing and placed the experts raised 8K prefill from 44 to 96 tokens/s and median generation from 7.2 to 8.9. At 128K, however, I still spent about 25 minutes waiting for the model to read the document and about 37 seconds waiting for it to write a 256-token answer. If I could identify the relevant pages in advance, I stood to save far more time than I could by speeding up generation.

## Prompt processing varied more than generation in the December DeepSeek test

With DeepSeek 1214 the [six-case benchmark](../results/lab-notebook/2026-12-16-deepseek-1214.md) began and ended at **169 tokens/s** for an 8K prompt. In the case labeled `tp2` I measured **353 tokens/s**. The corresponding decode medians were 27.2, 24.8 and 31.3 tokens/s. The three ranges for decode overlapped. I would repeat the test with an engine log for each start to verify the actual division of work.

## Findings about the platform and the method

The August upgrade doubled Galactus's RAM capacity while measured bandwidth remained near 150 GB/s. That expanded the set of models that could stay in memory without doubling the rate at which the CPU could read their weights. [Memory remeasurement](../results/lab-notebook/2026-08-15-stream-rebaseline-2tb.md).

Several times I thought I had tested a setting until I read the log. The engine reduced the microbatch in July, used TP2 when I requested TP4 and reduced the GLM chunk size to fit the available workspace. On the Mac I enabled the Apple Neural Engine (ANE) and found it had done no work. I now record the effective setting alongside the one I requested.

The [measurement guide](../results/methodology.md) explains the checks. The [earlier detailed method lessons](measurement-lessons.md) retain the original benchmark pitfalls and cost models. [Unsuccessful approaches](refuted-hypotheses.md) remain a separate reference.

## From token rates to completed tasks

The [Qwen4 batch test](../results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) illustrates the cost of optimizing a single rate. Increasing the batch from one to eight raised reported generation throughput from 73.0 to 90.8 tokens/s, while the average wait for the first token increased from 1.36 to 16.10 seconds. In the [research agent investigation](../investigations/08-research-agents.md) I describe how I would measure that tradeoff when a background task shares a model with an interactive user.

In [November](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) I found that telling an agent to delegate a search did not establish that a second model had done the work. In [December](../results/lab-notebook/2026-12-10-hermes-delegation.md) the record for a delegated tool inventory identified Qwen4 and reported 19.58 seconds for the task. I could verify that particular handoff. I still have to time the task with DeepSeek doing the work itself.

## Privacy of tool requests

In the [web extraction investigation](../results/lab-notebook/2026-12-21-hermes-extraction.md), I identified two points at which a failed local request might be retried through an external service. I have no record showing that either fallback occurred. Assessing the privacy of a locally hosted assistant requires examining the requests its tools generate on both success and failure.

The [proposed comparison of several smaller models with one larger model](../investigations/09-routing-work.md) includes a test of both paths.
