# 2. Why GLM-5.2 processed prompts slowly

[Previous: the baseline](01-establishing-a-baseline.md) · [Investigations](README.md) · [Next: speculation](03-making-speculation-useful.md)

The first result suggested that I would be better off leaving GLM-5.2's expert computations on the CPU. This seemed odd. During **prefill**, the engine has the entire prompt available and can process many tokens together. If several of those tokens use the same expert, one transfer of its weights to a GPU may serve all of them. I needed to determine how many tokens the engine was actually processing together.

With the help of AI I put together a [16-phase diagnostic script](../experiments/galactus-diag.sh). I had to revise it several times just to get through the tests. The [third run](../results/lab-notebook/2026-07-14-1108-v3-diagnostic-run.md) produced 94 rows of results, and I got another 50 out of the fourth. The comparison that explained the discrepancy required only five of the batch sizes.

## Effective Batch Size

In the build of llama-bench I was using, the length of the prompt limited the effective microbatch size. Asking for a microbatch of 8192 while testing a 512-token prompt still exercised the smaller case.

A **microbatch** is the group of tokens the engine processes together in one part of the calculation. The distinction matters because transferring expert weights has a cost. A larger group can reuse those weights for more work before moving on.

I repeated the comparison with an 8192-token prompt and verified the effective sizes. The [measurements](../results/lab-notebook/2026-07-14-1108-v3-diagnostic-run.md#follow-up-tests-and-hardware-monitoring) explain why the initial conclusion changed.

| Microbatch | Expert operations offloaded to GPU | CPU-expert control |
|---|---:|---:|
| 512 | 25.90 | 31.88 |
| 1024 | 41.68 | 32.89 |
| 2048 | 62.64 | 33.31 |
| 4096 | 84.62 | 33.54 |
| 8192 | 104.97 | 33.77 |

Rates are tokens/s. At 512, offload was slower. At 8192, it was about three times as fast as the control. The small-batch result was real, but it answered a narrower question than I had intended.

## Work Distribution

The scheduler decides which device runs each part of the computation. Its trace showed **731 of 1186 execution splits on ROCm0**. That concentration suggested that the offloaded expert work was not being spread across the cards as I expected.

A split count is a count of scheduled work segments, not a direct measure of time. Equal counts would show a change in placement, but would not prove that the cards were equally busy or that the model ran faster. I therefore measured both placement and throughput.

I used the [placement tests](../results/lab-notebook/2026-07-14-1813-multi-card-placement.md) and [scheduler traces](../results/lab-notebook/2026-07-14-1813-multi-card-placement.md#scheduler-split-counts) to decide where to change the code. I modified the llama.cpp scheduler to distribute eligible expert operations among the four GPUs in round-robin order by layer. The prefill rate went from **104.97 to 105.71 tokens/s**.

I had succeeded in distributing the work almost evenly. I had accomplished very little in the way of speeding it up.

## Scheduler Wait

Before the scheduler could decide which experts to copy, it had to read the routing indices back from the GPU. Even if it could start a copy and do other work while it waited for that copy to finish, it still had to wait for the indices before it could start.

For sufficiently large batches, I changed the scheduler to assume it would need all the experts. This allowed it to start copying the weights immediately at the expense of transferring some weights it might never use.

I tested the two changes together on [July 21](../results/lab-notebook/2026-07-21-prefill-patch.md).

| Configuration | Prefill, tokens/s | What it established |
|---|---:|---|
| Original scheduler | 104.97 | Baseline |
| Distributed work only | 105.71 | Placement changed; throughput barely changed |
| Distribution plus removal of the routing-index wait | 119.36 | A measured 13.7% prefill gain |

The final split counts were 285, 300, 294, and 292. Decode did not show a measured gain from this prefill change. The [patch documentation](../patches/prefill/README.md) preserves the exact edits and checks.

## Alternative Hypotheses

I checked container overhead, memory topology, CPU threads, affinity, and transfer behavior. The container's memory bandwidth was within about 1% of the host's. The sampled diagnostic intervals showed no swap traffic or reported CPU steal. A four-stream host-to-device test reached 65.7 GB/s.

Those observations narrowed the search. They did not mean that every transfer path could sustain that rate or that utilization was balanced at every moment. The complete tests and failures remain in the [July records](../results/lab-notebook/README.md#july-2026) and the [unsuccessful-approach summary](../takeaways/refuted-hypotheses.md).

## Conclusions

I had reduced the time GLM-5.2 took to read the question. At 5.51 tokens/s, it took just as long to write the answer. That led me to [speculative decoding](03-making-speculation-useful.md). I later included the scheduler changes in [my fork](04-from-the-fork-to-maya.md), but moved to Maya before I could isolate their effect on the newer Flash models.
