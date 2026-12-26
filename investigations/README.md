# Investigations

[Notebook](../README.md) · [Results by model](../results/README.md) · [Results by machine](../hardware/README.md) · [Lab notebook](../results/lab-notebook/README.md) · [Findings](../takeaways/general-principles.md)

Once I had a model running on [Galactus](../hardware/galactus/README.md), I wanted to know how much room there was for improvement. If I knew how many bytes of weights the model had to read to generate a token and how quickly the machine could read them, how closely could I predict the generation rate? The discrepancy between the estimate and the measurements led me to look at how the engine scheduled the work. Later I had much the same problem estimating how long an agent would take to complete a task from the speed of the underlying model.

| Investigation | Question | What I found |
|---|---|---|
| [1. Baseline measurements](01-establishing-a-baseline.md) | How much did the memory upgrade change the machine? | I could keep twice as much data in RAM. Sustained bandwidth remained near 150 GB/s. |
| [2. Prefill bottlenecks](02-following-the-prefill-bottleneck.md) | Why did the GPUs appear slower than the CPU? | The short prompt limited the effective microbatch. A separate scheduler change improved 8K prefill by 13.7%. |
| [3. Speculative decoding](03-making-speculation-useful.md) | How many tokens should the drafter propose? | The highest draft acceptance rate and the fastest generation occurred at different settings. |
| [4. Engine comparisons](04-from-the-fork-to-maya.md) | Did my fork improve on llama.cpp? | The builds I could identify ran at nearly identical rates. I switched to Maya for the next tests. |
| [5. Long prompts](05-tuning-long-prompts.md) | How could I shorten the wait for the first token? | Larger chunks helped DeepSeek and slowed GLM-Flash. |
| [6. Sharing Galactus](06-sharing-galactus.md) | Could I leave two models loaded? | I gave each November service two GPUs. The next pairing is DeepSeek 1214 and NemoChonk Flash. |
| [7. Unified memory](07-other-local-machines.md) | Which limits remain when the CPU and GPU share RAM? | I encountered allocation limits on SilverSurfer and found that a requested acceleration path on Magneto performed no work. |
| [8. Research agents](08-research-agents.md) | What does it cost to verify a claim? | I timed a handoff and examined extraction failures. The comparison of completed tasks is still a proposal. |

For the procedures and controls, see [How I measure inference](../results/methodology.md). The [unsuccessful approaches](../takeaways/refuted-hypotheses.md) include settings that prevented a model from loading and settings that ran successfully but made it slower.
