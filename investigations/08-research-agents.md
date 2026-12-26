# 8. Measuring the cost of a research task

[Previous investigation](07-other-local-machines.md) · [Investigations](README.md) · [Next: routing work](09-routing-work.md) · [Findings](../takeaways/general-principles.md)

When I used the same inference server with Open WebUI and Hermes, I had the impression that Hermes was considerably slower. Timing the model by itself was unlikely to tell me why. I had to find out what each program asked the model to do, what it did on the model’s behalf and how many times the two exchanged information before I got an answer.

I had come to think that much of the utility I attributed to a model came from the agent framework. I could [give a model a new tool](../results/lab-notebook/2026-11-04-to-08-harness-tools-and-isolation.md) without changing a single weight in the model. I could just as easily prevent it from answering a question correctly by giving it the wrong passage from a document.

In the [November Open WebUI comparison](../results/lab-notebook/2026-11-15-openwebui-reasoning-effort.md), DeepSeek generated individual tokens faster, but its investigation covered roughly 40–50 websites. The two models had done different amounts of work. The first problem, then, is deciding what would constitute a completed task.

## What the model had to work with

When I [uploaded a document to Open WebUI](../results/lab-notebook/2026-11-11-to-15-docling-and-retrieval.md), I knew what I had given Open WebUI. An answer I got back made me question how much of the document Open WebUI had given the model. I changed the way I converted, indexed and retrieved the text. I found the subsequent answers useful, but had changed too many things at once to know which had helped.

In November I encountered a similar problem with [web searches](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md). An empty list of results could mean that the search engine had returned a page intended to determine whether a person was using the service. On another occasion the parent model discussed delegating a task, but there was no corresponding request to the worker. The text of the answer alone would have told me very little about either failure.

By December I wanted the agent to check the individual assertions in a draft report against a collection of tens of thousands of documents. My [existing verification tools](../results/lab-notebook/2026-12-10-hermes-delegation.md#what-an-inventory-could-establish) could establish that a quotation occurred on a page. They did not even have a field for the assertion I was trying to verify.

## What I would count as a correct answer

Suppose that I want to document the claim that DeepSeek 1214 processed an 8K prompt at 353 tokens/s. A search of the [December output](../results/raw-logs/2026-12-local-inference/README.md#six-benchmark-cases) will find that number. The same output also contains 169 tokens/s for the same prompt length on the same four GPUs. Both values are correct. A citation to either line is of little use unless I can tell which configuration produced it.

Now suppose I add that I reproduced the result after moving the model files to another dataset. The [storage record](../results/lab-notebook/2026-12-22-galactus-model-storage.md) confirms the move and the benchmark record confirms the rate. The benchmark preceded the move. An agent could quote both sources accurately and still leave me with a statement that neither supports.

This gives me a small test I can repeat with public material. For each assertion, the agent must identify the relevant passage, locate it in the source, explain any qualification and identify what remains unsupported. I would also include passages that disagree and documents that fail extraction. Otherwise I could improve the apparent accuracy of the system simply by dropping the more difficult documents.

## Where the time goes

In November the [Hermes CLI](../results/lab-notebook/2026-11-15-harness-overhead-and-delegation.md) reported 25,631 bytes of system instructions and 47,007 bytes of schemas for 30 tools. The two together accounted for 72,638 bytes before the user supplied a question. I would need the tokenized request and any prefix reuse to determine how much of this the model processed on each turn.

On December 10 I [delegated a tool inventory](../results/lab-notebook/2026-12-10-hermes-delegation.md) from DeepSeek to Qwen4. It took 19.58 seconds. The task record tells me which model ran and how many tokens it used. I have no corresponding time for DeepSeek doing the inventory itself. The [web extraction test](../results/lab-notebook/2026-12-21-hermes-extraction.md) exposed a similar gap between the amount of text an extractor returned and the amount of text I could establish that the model received.

## Which work to delegate

I would start with one copy of [Nano on SilverSurfer](../results/lab-notebook/2026-12-21-gufo-nano.md) for interaction and routine research. I can give an independent search to a worker in a separate context even if the same model serves both requests. For an investigation that has to survive a restart, I would keep the task, source locations, intermediate results and unresolved questions with the project and test recovery through the Hermes Kanban board.

I want to be able to refer a difficult question to DeepSeek on Galactus. The planned [DeepSeek 1214 and NemoChonk Flash pairing](../results/reference-notes/2026-12-model-selection.md#deepseek-1214-and-nemochonk-flash) would also let me compare an independent review of the same evidence. I would reserve a slower model such as Kimi for questions where it improves the answer enough to justify the wait. The December records establish neither an automatic escalation policy nor a successful concurrent run of these services.

## A comparison I can repeat

1. **Measure one worker.** Give each model the same assertions, documents, tools, time limit and scoring rules. Record missing documents, incorrect citations and unsupported conclusions separately. Include the time I spend checking and correcting the answer.
2. **Change the routing.** Compare a local worker alone, a reviewer alone and a worker that refers uncertain cases to the reviewer. Choose referral criteria on a separate set of examples. Include difficult cases where an incorrect answer sounds convincing.
3. **Vary the number of workers.** Hold the total work and budget fixed. Compare a single search with two independent searches, then vary server concurrency with the same request stream. Record completed assertions per hour and the median and 95th percentile wait for the first token of an interactive request.
4. **Account for failures.** Charge failed attempts, retries, review and any model loading to the run that incurred them. Divide total cost by the number of answers that pass the independent check. If none pass, report the failure count and total cost. There is no finite cost per accepted answer in that case.

A higher aggregate generation rate can coexist with a longer wait. In the [MacBook Qwen4 test](../results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md), the benchmark reported 90.8 tokens/s for a batch of eight, compared with 73.0 for one request. Average time to first token rose from 1.36 to 16.10 seconds. I would need to measure both on SilverSurfer before deciding whether to add sessions or load a second model.

The [lower-cost agent notes](../results/reference-notes/lower-cost-agents.md) describe studies of this problem on other workloads. I have yet to complete the comparison on my own machines. The [next investigation](09-routing-work.md) describes how I am dividing the work and which information I want each model and each tool to have.
