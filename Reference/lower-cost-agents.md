# Cost per accepted task

[Reference notes](README.md) · [Proposed research comparison](../Model%20Hosting/Agents/Research%20Tasks.md)

A model may perform most of the steps in a workflow and still account for very little of its cost. For example, locating a source may require several inexpensive calls, while resolving a disagreement between two sources may require a long review. I would want to know how often the review was necessary, how many errors escaped it and what it cost to obtain a correct result.

I drew the following examples from *A practical architecture for lower-cost agents*. The figures and links are from that undated note. They describe other workloads and have not been reproduced on my machines.

At home I have an additional reason to divide up the work. A browser may need only the title of a public paper. The agent checking a statement in a private document needs the statement itself. My [routing experiment](../Model%20Hosting/Agents/Model%20Routing.md#data-disclosed-to-external-services) asks how little information I can give the browser and still find the right paper.

## When a second model was useful

In the [Hightouch identity resolution study](https://hightouch.com/blog/llm-judges-identity-resolution), the task was to detect records that had been incorrectly grouped as belonging to the same person. On the easier synthetic set, Jev referred 22% of cases to Opus.

| Method | Accuracy on easier set | Cost per 1,000 profiles | Seconds per profile | Cost per 1,000 on harder set |
|---|---:|---:|---:|---:|
| Jev with referral | 98.8% | $0.88 | 0.63 | $2.94 |
| Opus alone | 99.0% | $3.86 | 2.2 | $5.39 |

The proportional savings fell from about 77% to 45% on the harder set. The note also describes a model that was overconfident in its errors. If I relied on the worker's confidence alone, the cases I most wanted reviewed could be precisely those that it kept. I would measure missed errors at different referral thresholds and repeat the comparison at the error frequency I expect to encounter.

The [Gartner forecast](https://www.gartner.com/en/documents/8552673) discussed in [The Register](https://www.theregister.com/ai-and-ml/2026/11/03/open-models-can-do-90-of-agentic-work-at-a-twentieth-of-the-cost-of-a-frontier-llm-gartner/5307132) concerns 90% of workflow steps by 2030. The one-twentieth cost figure was a best case. Neither figure gives the cost of completing my research task. The [discussion of routing](https://news.ycombinator.com/item?id=50397429) suggests a useful control. A planning mistake can invalidate all of the subsequent work, so I would also test having the reviewer plan the task and the smaller model carry it out.

## Independent work and shared hardware

The [Memdoor workflow](https://github.com/guregodevo/memdoor/tree/main/examples/workflows/team-solve) gives two agents fresh contexts and passes their proposals to a solver through files. Tests and review follow. The reported mean of 9.8 out of 10 came from five passes over the same ten problems, with a median time of 40 minutes. Repeating ten problems gives information about variation across runs, but it leaves the range of problems quite small.

A regression test provides a convenient way to repeat this experiment. I would let the harness reproduce the failure, give the worker the relevant code, and have a separate runner execute acceptance tests that the worker cannot edit. Then I could determine whether two diagnoses reduced the number of unsuccessful repairs enough to pay for the extra work.

The [Hermes delegation documentation](https://hermes-agent.nousresearch.com/docs/user-guide/features/delegation) and [discussion](https://www.reddit.com/r/hermesagent/comments/1xy0fo7/bots_subagents/) distinguish immediate delegation from a persistent handoff. Neither arrangement requires a separate model per agent. The [batching observation](https://www.reddit.com/r/LocalLLaMA/comments/1xjx63n/just_rediscovered_batching_and_swarming_while/) suggests measuring aggregate throughput and the delay experienced by each worker separately.

## When to train an adapter

The [Hugging Face training description](https://huggingface.co/blog/harness-hub/harness-adapters) used verifiable tasks in Pi, Hermes and OpenCode. The [later evaluation](https://huggingface.co/blog/harness-adapters-at-scale) reported 53–72% fewer tool calls on tasks that **both** the base model and the adapter solved. Comparing only the shared successes leaves out the cost of failed attempts. It also gives no direct measure of elapsed time.

I would compare the base, specialized and merged adapters under the same limits on previously unseen tasks. If the cost per accepted task falls by a measured amount, dividing training and maintenance costs for the period by that amount gives the number of accepted tasks needed to recover those costs. I would make that calculation only after checking that the types and severity of errors remained acceptable.
