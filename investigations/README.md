# Experiments

Each chapter follows one investigation. The [lab notebook](../results/lab-notebook/README.md) has the dated runs.

| Experiment | Question | Result |
|---|---|---|
| [1. Baseline Measurements](01-establishing-a-baseline.md) | What can the hardware do, and which results can we compare? | A measured memory limit and a common five-model baseline |
| [2. Prefill Bottlenecks](02-following-the-prefill-bottleneck.md) | Why were four GPUs so slow at reading a prompt? | A batch-size correction and a measured scheduler improvement |
| [3. Speculative Decoding](03-making-speculation-useful.md) | Can drafting several tokens reduce the cost of generation? | Successful MTP and DSpark tests, with limits on draft length |
| [4. Engine Comparisons](04-from-the-fork-to-maya.md) | Would integrated patches or a different engine improve daily use? | Similar fork/upstream timings, then useful Maya generation rates |
| [5. Long-Prompt Tuning](05-tuning-long-prompts.md) | Which changes reduce the wait before an answer starts? | Model-specific chunk choices and a faster DeepSeek prefill path |
| [6. Dual-Model Deployment](06-sharing-galactus.md) | How much performance must we give up to keep both models available? | Two V620s per model, with GLM-Flash INT8 KV |
| [7. Unified-Memory Systems](07-other-local-machines.md) | What changes when CPU and GPU share memory? | Separate oMLX and Gufo records, with hardware-specific lessons |

For individual results, see the [findings](../takeaways/general-principles.md) and [unsuccessful approaches](../takeaways/refuted-hypotheses.md). The [measurement guide](../results/methodology.md) explains the controls.

## Open Questions

We have yet to measure throughput with both models generating at once. The effects of precision on answer quality and of longer prompts on throughput also remain open.

Later models still lack a matched test of the original scheduler patch. The alternative Qwen/R9700 layouts and speech/OCR services are proposals.

The dated records retain the questions that were open at each stage. A historical plan is not automatically the current work queue.
