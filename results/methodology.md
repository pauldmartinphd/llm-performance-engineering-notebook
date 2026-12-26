# How I measure local inference

I record how long it takes the engine to read a prompt and how long it takes to generate the answer. If a change reduces one of these times and increases the other, I need both measurements and the length of the request to decide whether it helped.

The [lab notebook](lab-notebook/README.md) gives the conditions and individual runs. The [investigations](../investigations/README.md) explain why I changed those conditions.

I used AI to help design many of these tests, write the scripts and interpret the output. I keep the proposed explanation with the measurement when I can. For instance, I could check the suggestion that one GPU was doing most of the work by counting scheduler splits. I needed a second experiment to see whether distributing those splits actually made the model faster.

For [an agent using several models](#measuring-a-delegated-task), I have to follow the request beyond the inference server. A model can spend less time generating its answer while I spend more time waiting for the tools it called.

## What the measurements mean

| Term | Meaning | What to check |
|---|---|---|
| Prefill, or prompt processing | Reading input and building the state needed to answer | Prompt length, new versus cached tokens, chunk size, and effective batch |
| Decode, or generation | Producing output tokens after the prompt | Prompt content, context already present, output length, sampling, and speculation |
| Time to first token | The wait before output begins | Includes work beyond the engine's prefill time; do not substitute total request time |
| Single-request rate | Speed for one request | Does not establish aggregate throughput across simultaneous requests |
| Aggregate rate | Total output across requests | Does not establish each user's latency |
| Configured context | The maximum history the setup permits | Is not evidence that a prompt of that length ran |

For bespoke short CLI prompts, I report generation throughput only. Prefill comparisons use dedicated tests with an explicit prompt length.

A token is a piece of text, often a word fragment, word, or punctuation. `pp8192` labels an 8192-token prefill test; `tg128` labels a 128-token generation test. Chat wrappers and model tokenizers can change the actual count, so target lengths and observed counts are recorded separately.

## Memory and precision are separate controls

**System RAM** holds model data on the CPU side. **VRAM** is memory on a discrete GPU. **Unified memory** is shared by CPU and GPU, so the reported pools cannot automatically be added together.

A **weight quantization** such as Q4 or Q8 changes how model weights are stored. A **KV cache** holds attention state from previous tokens; changing its precision is a different experiment. A **computation precision** setting can change intermediate rounding without changing either the weights or the cache format.

A **batch** groups work so the engine can reuse weights and run larger matrix operations. A **microbatch** is a smaller execution group within it. A Maya prompt **chunk** is another engine-specific grouping and is not interchangeable with every llama.cpp batch control. **Workspace** is temporary memory used during computation.

**Tensor parallelism**, or TP, divides calculations across devices. Layer partitioning assigns different parts of the model to different devices. Both can use several GPUs, but they do not create the same execution schedule. I record the observed layout rather than infer it from a requested flag.

## Repeating a comparison

I start with a question and a baseline, then change the setting intended to answer it. Before interpreting the rate, I check that the requested path activated. If the engine silently changes a batch, chunk, or parallel layout, the row describes the effective setting.

I keep individual repetitions and any closing baseline. A small difference is less persuasive when the same setup varies by more than that difference. Where a test changes several things at once, I describe the combined result and leave their separate effects unresolved.

I record startup failures and options that failed to activate separately from completed timing runs. A quality comparison requires its own evaluation.

## Fresh prompts and reused state

A repeated long request may reuse nearly its whole prompt. The engine then processes only a small suffix. I do not compare that suffix rate with a fresh full-prompt rate. The November 2 Maya matrix illustrates this directly: repeated long requests sometimes processed only one new token.

Some historical runners excluded any cached row; others allowed a small amount of reuse. Each entry states its rule. A printed `ok` status means the runner's checks passed, not that an independent audit proved zero reuse or numerical accuracy.

## Checking that the experiment ran as intended

The [December DeepSeek calibration](lab-notebook/2026-12-16-deepseek-1214.md) requested two-way tensor parallelism. The engine divided a width of 2,304 into nine blocks of 256 and could not distribute them evenly between two devices. It fell back to assigning layers to separate GPUs. All four cards still appeared in the log. If I had checked only the device list and the requested setting, I would have described the wrong experiment.

I keep failed starts and changes of execution path in the same entry as the successful run. If a proposed test stops during initialization, the failure may explain why the setting was unusable, but it gives me no timing for that setting.

## What belongs with a result

A useful record identifies the model/export, machine, engine revision, effective configuration, workload, cache state, repetitions, metric, and source. Where the source lacks one of these, I state the resulting limit on the comparison rather than fill the gap from a filename or a later configuration.

Reported spreads retain their original meaning. Printed llama-bench deviations and spreads from two CLI runs are not automatically confidence intervals. Different prompts, versions, quantizations, and memory populations remain separate comparisons.

## Worked method: July GLM-5.2

The following sections preserve the detailed method developed during the July Galactus investigation. The [August common baseline](lab-notebook/2026-08-15-to-16-common-baseline-2tb.md) uses the later build and 2 TB memory population. These historical commands and fitted constants are examples to check, not universal settings.

A companion article presents the patch investigation as a narrative: [A Scientific Method for Measuring the Limits of Local LLM Inference Speed](https://technicomplabs.io/posts/2026/08/measuring-local-llm-inference-limits/).

### 1. Establish the memory-bandwidth limit (STREAM and the RFO correction)

When the CPU has to read the active experts from RAM for each token, sustained bandwidth places a lower bound on the time spent reading them. I measure that bandwidth before using it to estimate a generation rate.

I run a STREAM thread sweep and apply the **read-for-ownership (RFO) correction**. STREAM undercounts write traffic, because an ordinary store first reads the cache line it will overwrite. I multiply the Scale result by 1.5 and the Add and Triad results by 4/3. Copy needs no correction if it compiled to non-temporal stores.

The correction depends on the generated stores. A corrected Copy result above the theoretical peak indicates that the assumed traffic model needs checking; it is consistent with non-temporal stores, but is not by itself proof of them. On Galactus, all four kernels converge on about **152 GB/s** after correction, which is 81% of the 187.7 GB/s theoretical peak for 8-channel DDR4-2933. Bandwidth reaches its maximum at 16 threads and declines beyond that count.

### 2. Compute the theoretical peak and predict decode

Compute the theoretical DRAM peak (`channels × transfers/s × 8 bytes`) and find what fraction of it I reach. Galactus's measured 152 GB/s is **81% of the 187.7 GB/s peak**, which suggests that the platform is delivering a substantial fraction of its nominal bandwidth. A result near 50% would warrant checking memory topology, clocks, and benchmark behavior before attributing the gap to inference software.

Predict decode before measuring it, with a two-term model:

```
time_per_token ≈ C + (bytes_read_per_token ÷ bandwidth)
```

`C` approximates the remaining per-token cost for a particular model, build, and placement; it must be fitted and checked when those conditions change. `bytes_read_per_token` is the active-expert footprint at my quantization. On Galactus, `C ≈ 90 ms`, and the model predicted three GLM-5.2 configurations at **5.5 / 6.2 / 3.9 t/s** against measured values of **5.53 / 6.01 / 3.87**. Agreement supports the model over the configurations tested. A discrepancy can reveal a missing cost or a configuration error; neither agreement nor disagreement alone establishes the cause.

### 3. The iterative test loop

Change one variable at a time, and treat each change as an experiment with a predicted outcome.

1. I set the baseline: the current configuration, measured correctly (see §5). I record it before changing anything.
2. Change one variable and sweep it across a sensible range. Read the shape of the curve, not only the peak.
3. Move to the next variable. Carry forward the best setting only after I understand why it won.

Two Galactus sweeps show the shape:

| Threads | GLM-5.2 decode (t/s) |
|---|---|
| 24–32 | ~5.5 (peak) |
| 96 | 2.76 |
| 128 | 1.29 (SMT collapse) |

| n_ubatch | GLM-5.2 pp8192 (t/s) |
|---|---|
| 512 | 25.90 |
| 2048 | 62.64 |
| 8192 | 104.97 |

The thread sweep peaks at half the physical cores and then collapses onto the SMT siblings. The ubatch ladder rises monotonically and is worth a factor of 4. The sweeps establish where those trends hold and where a setting stops helping.

### 4. Check interactions between settings

Some settings change the conditions under which another setting is tested. I check those interactions before interpreting a result.

The `-p` option silently clamps `n_ubatch`. Before that interaction was caught, the op_offload tests on Galactus had run at ub 512 rather than the intended ub 8192. Those results described the small-batch regime, where streaming dominated and op_offload reduced throughput. At ub 8192, it produced a substantial gain. The earlier runs could not answer the question they were intended to test.

Placement also changes the execution path. Resident experts placed with `-ot` do not follow the same path as op_offload; on GLM-5.2, the resident path ran 17% slower at pp2048. The scheduler patch affected prefill and left measured decode unchanged. These distinctions matter when choosing a comparator or investigating a regression.

I record these dependencies with the configuration, especially when a requested value differs from the effective value.

### 5. Measurement hygiene

I encountered several tool behaviors that complicated the measurements:

- The `-p N` option clamps `n_ubatch` to N. Set `-ub` explicitly, use a sufficiently large `-p`, and verify the effective micro-batch size.
- In the tested builds, llama-cli required terminal-aware capture: piping it through `tee` breaks its terminal display, and `--log-file` drops the timing lines. Capture with `script -q`, or read the JSON timings from `llama-server`.
- `GGML_SCHED_DEBUG` output appears only with `-v`, because `llama-bench` otherwise installs a null log callback.
- `llama-fit-params` turns off if I pass any of `-ngl`, `-ts`, `-ot`, or `-ncmoe`.
- Check placement and throughput separately. An equalized split histogram and faster prefill are separate facts; `GGML_SCHED_DEBUG=2 … -v | grep '## SPLIT' | sort | uniq -c` confirms whether the histogram moved.

### 6. Record results and the refuted hypotheses

For a repeatable comparison I need the configuration that actually ran, including the flags and build. I use the following fields to describe a run.

```
date, experiment, configuration (exact flags + build), metric, value, source
```

I record the failures as well. The [negative-results table](../takeaways/refuted-hypotheses.md) records what was tested and why an approach was set aside. The Galactus investigation tested or ruled out the following for this workload: NUMA imbalance, container overhead, `--poll`, strict CPU affinity, `CPU_REPACK`, transparent huge pages, `-sm row`, pipeline parallelism, ZenDNN, and HIP managed memory. These results help prioritize further testing; their scope is this workload, hardware, and set of builds.

---

## Worked example: the scheduler patch

At a microbatch of 8,192, GLM-5.2 processed the prompt at 104.97 tokens/s. The split histogram showed 731 of 1,186 GPU splits on ROCm0. Although the copies were asynchronous, the scheduler waited for the routing indices at each split. I expected that distributing the work would have little effect as long as that wait remained. Distribution alone gave 105.71 tokens/s.

During a large prefill, the engine could treat all the experts as active and begin copying without waiting for the routing indices. With both changes in place I measured 119.36 tokens/s, an improvement of 13.7%. The four split counts were 285, 300, 294 and 292. The [patch note](../patches/prefill/README.md) gives the implementation.

The distribution-only result mattered because it separated a placement change from a throughput change. The combined patch provided the measured improvement; its behavior on the later common build and other models remains to be tested.

## Measuring a delegated task

In the [December inventory](lab-notebook/2026-12-10-hermes-delegation.md) the worker generated 753 tokens in the course of a task that took 19.58 seconds. There were two API calls and a terminal operation. If I divide 753 by 19.58 I am charging the model for the time the tool and the agent spent doing their work. That is part of the time I waited, but I cannot use it to calculate the model’s generation rate.

For the [proposed routing comparison](../investigations/09-routing-work.md) I would keep the following information for each trial.

| What I need to know | What I would record |
|---|---|
| Did the same work get done? | The question, source revisions, allowed tools, expected evidence and criteria I set before the run. |
| Which model did it? | The requested and actual model, machine and task identifier for each call, including the parent request and any retries. |
| Where did I wait? | Start and finish times for the whole task, time to first token for the interactive request, tool times and individual inference timings. Concurrent calls overlap, so adding their times can overstate the delay. |
| What did the model see? | Source locations and passage identifiers at extraction, after summarization and in the final request. I would use synthetic documents with known markers to trace the text. |
| What did I disclose? | Destinations and fields sent by each tool in the synthetic test, including what it sent on failure. A private document and a public search may require different restrictions. |
| Was the answer usable? | Correct, qualified, contradicted and unsupported assertions, missing sources and the time required to check and correct the answer. |

I would first compare the same model with and without delegation. I would then change only the model assigned to the worker. That would let me distinguish the effect of starting another agent from the effect of giving it a different model.
