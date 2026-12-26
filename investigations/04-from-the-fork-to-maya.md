# 4. Comparing llama.cpp, llamda and Maya

[Previous: speculation](03-making-speculation-useful.md) · [Investigations](README.md) · [Next: long prompts](05-tuning-long-prompts.md)

I was spending more and more time waiting for llama.cpp to support the models I wanted to try. Getting a model to load was only part of the problem. I might have a build that could run it, another that supported its drafter and a third with the changes I wanted for the V620s.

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

The more I looked at the sequence of operations, the more interested I became in how other engines handled the same problem. If the CPU prepares a batch of weights, the GPU waits for the whole batch to arrive and the CPU then waits for the GPU to finish, I can spend a fair amount of time with one processor or the other idle.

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

What mattered to me was that the Flash models were now good enough for much of the work I wanted to do, and I could get an answer in a reasonable amount of time. On October 28 I [decided to use Maya](../results/lab-notebook/2026-10-28-maya-priority-and-upstream-status.md) for those services and kept llama.cpp available to test upstream changes.

I also returned to the [full GLM-5.3 model](../results/glm-5.3.md). In December I more than doubled its 8K prompt processing rate on the same version of Maya. That comparison helped me decide when I could afford to devote the whole machine to a single model.

## Conclusions

I had been treating the speed at which I could generate an answer as the principal obstacle to using a model at home. Once I could generate close to 30 tokens/s, I began to notice how much of the delay occurred [before I saw the first token](05-tuning-long-prompts.md).
