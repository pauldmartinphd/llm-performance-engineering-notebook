# 4. Comparing llama.cpp, llamda and Maya

[Previous: speculation](03-making-speculation-useful.md) · [Investigations](README.md) · [Next: long prompts](05-tuning-long-prompts.md)

Support for a new model, its speculative decoder and the V620s was often available in separate branches well before I could test the combination in an upstream build of llama.cpp.

I [forked llama.cpp](../results/lab-notebook/2026-10-21-llamda-amd-fork.md) and called the project **llAMDa.cpp**. I combined the AMD changes, support for newer models, GLM multi-token prediction and my July scheduler patch. I wanted to know whether I had also made the engine any faster.

## Fork Performance

Once upstream supported the same model file I could compare the two builds on Galactus.

The [October 22 comparison](../results/lab-notebook/2026-10-22-glm53-build-comparison.md) made that distinction clear. Both benchmarks used the same named GLM-5.3-Flash UD-Q4_K_XL export, 32 CPU threads, CPU-resident routed experts, and an 8192-token prompt.

| Printed build | Prefill at 8192 tokens | Generation at 256 tokens |
|---|---:|---:|
| llama.cpp `184f65360` | 284.36 ± 16.33 | 10.16 ± 0.04 |
| llamda `ca3b1fc30` | 284.20 ± 16.42 | 10.09 ± 0.02 |

All rates are in tokens/s. I measured almost exactly the same performance with both builds. I had measured a 13.7% improvement from the [scheduler changes on GLM-5.2](02-following-the-prefill-bottleneck.md#scheduler-wait). I had no basis for extending that result to the entire fork or to GLM-5.3-Flash. I [withdrew the announcement](../results/lab-notebook/2026-10-29-llamda-experimental-fork-retrospective.md).

Some CLI commands created a second problem. Both `llama-cli` and `llamda-cli` printed the same upstream build banner. The command name did not establish which implementation or shared libraries actually ran. I could retain their timings, but I could not use those labels as a sound fork-versus-upstream comparison.

## Expert Placement

The [earlier GLM-Flash captures](../results/lab-notebook/undated-glm53-flash-placement.md) measured about 19.1–19.4 generated tokens/s with automatic placement. Forcing the routed experts into system RAM produced about 13.7–14.4 without an explicit cache allocation. The effective tensor placement was not captured, so I could not identify the exact reason for the difference.

Larger requested expert caches were not consistently faster. Some configurations failed to allocate memory. The [80 GiB cache record](../results/lab-notebook/2026-10-29-glm53-expert-cache.md) also lacked a matching cache-disabled control. Those tests preserved useful questions about residency and execution, but did not establish a general cache-size rule.

An implementation that waits for an entire batch of weights to arrive before starting computation can leave the GPU idle during the transfer. If the CPU then waits for the GPU to finish before preparing the next batch, the two delays accumulate. I examined how other inference engines scheduled these operations.

## Maya Results

Project Maya credits [Strata](https://github.com/Niko1221/Strata) as the origin of its inference engine. In the [Maya code I examined](../results/lab-notebook/2026-10-29-llamda-experimental-fork-retrospective.md), a GPU could begin work on experts as their weights arrived while transfers continued into other buffers. This was a much more extensive change to the way the work was scheduled than the one I had made in July.

I ran Project Maya v1.1.24 on Galactus on October 23. My measurements here are for Maya. I did not run a separate comparison with Strata.

| Model | Recorded generation rate | Conditions |
|---|---:|---|
| GLM-5.3-Flash UD-Q4_K_XL | 31.6 tokens/s | Four V620s; native speculative path; three-answer benchmark |
| DeepSeek-V4.1-Flash-1017, identified as UD-Q8_K_XL | 29.3 tokens/s | Four V620s; DSpark calibration |

I could [turn speculation off and on in Maya](../results/lab-notebook/2026-10-23-maya-glm53-speculation.md) and measure how much it helped each model.

Maya read the 8K GLM prompt at about 240–242 tokens/s, somewhat slower than the roughly 284 tokens/s I measured with llama-bench. The engines also used different prompts, context allocations, placement, and speculative paths. Dividing one generation rate by another would hide those differences.

## Operational Observations

The October 24 dashboard showed 90 requests and 86,075 output tokens, with a reported aggregate generation rate of 28.0 tokens/s. Its last request measured 31.6 tokens/s. That supported a picture of ongoing use beyond a short calibration.

A dashboard combines requests with different prompts and cache histories. It is therefore useful operational evidence, but not a replacement for a controlled benchmark. The [snapshot record](../results/deepseek-v4.1-flash.md#october-24-dashboard-from-ongoing-use) keeps the two kinds of evidence separate.

The Flash models provided the combination of response time and capability I needed for interactive development and research. On October 28 I [selected Maya](../results/lab-notebook/2026-10-28-maya-priority-and-upstream-status.md) for these services and retained llama.cpp to evaluate upstream changes.

I also returned to the [full GLM-5.3 model](../results/glm-5.3.md). In December I more than doubled its 8K prompt processing rate on the same version of Maya. That comparison helped me decide when I could afford to devote the whole machine to a single model.

## Conclusions

At generation rates approaching 30 tokens/s, the time required to process a long prompt could account for most of the elapsed time. I therefore measured [time to first token and prompt processing](05-tuning-long-prompts.md) separately from generation.
