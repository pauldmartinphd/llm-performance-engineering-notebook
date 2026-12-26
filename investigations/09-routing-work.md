# 9. Which model should do which job?

[Previous investigation](08-research-agents.md) · [Investigations](README.md) · [Machines](../hardware/README.md) · [Findings](../takeaways/general-principles.md)

Suppose I ask a model to find the paper cited in a footnote and check whether the authors actually said what someone has attributed to them. I’ve given it two jobs. Locating the paper may be as simple as following a link. Determining what the authors meant may require reading the paper, examining the data and comparing the methods with those of another study. Why should I tie up my largest model doing the first job?

I have wondered for some time whether I could get the capabilities I wanted from a large model by using several smaller ones and being judicious about which questions I asked each one. I’m building out the system across several servers so I can investigate this. I want to know whether I can get an answer of comparable quality in less time and keep control over who has access to the information I use to obtain it.

## What I have tried on each machine

The [original two-server proposal](../results/reference-notes/undated-local-ai-infrastructure-proposal.md) put a large reasoning model on one machine and several other models on a second machine. Much of what I wanted to learn about that arrangement I could begin to investigate with the equipment I already had.

| Machine | What I tried | What I learned |
|---|---|---|
| [Galactus](../hardware/galactus/README.md) | I [left DeepSeek 1017 and GLM-5.3-Flash loaded](../results/lab-notebook/2026-11-10-maya-dual-model-production.md), each on two of the four V620s. | I could switch between models without reloading them. They still shared the same CPU and memory channels. I timed them separately. |
| [Magneto](../hardware/magneto/README.md) | I assigned Qwen3.6 through oMLX to [work on behalf of DeepSeek](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md). | I could assign compression, summarization and delegation separately. A [search sometimes bypassed the worker](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) altogether. |
| [SilverSurfer](../hardware/silversurfer/README.md) | I [timed Qwen](../results/qwen-3.8-flash-next.md) and later [loaded NemoChonk Nano](../results/lab-notebook/2026-12-21-gufo-nano.md) under Gufo. | I have a short completion for Qwen. The Nano log shows a single inference session, so I still need to measure the delay when a background task and an interactive request arrive together. |

These are observations from different configurations and dates. My [next pairing on Galactus](06-sharing-galactus.md#the-next-pair) is DeepSeek 1214 and Mistral 5 Flash (NemoChonk Flash). The smaller Nano model is the one I tried on SilverSurfer. I have no benchmark here for a very small browser model or for the system as a whole.

## Following a footnote

In the [December extraction test](../results/lab-notebook/2026-12-21-hermes-extraction.md) the extractor returned 92,033 characters from a Wikipedia article. It retained the links but dropped the superscript citation markers. Suppose I want to know whether a particular statement in that article is supported by the paper cited at the end of the sentence. Here is how I would divide up that job.

1. **Locate the reference.** I would have the browser retrieve the page and preserve the relationship between the sentence, the footnote and the link. A very small, fast model could help choose which link to follow when several sources are cited. If the link is unambiguous, the browser can follow it without asking a model.
2. **Find the evidence.** A local search of the paper might be sufficient. If the paper is a scan I might first need a [specialized model for reading the page](../results/reference-notes/2026-12-model-selection.md#specialized-models). I want the exact passage, the page number and enough of the surrounding text to tell what the authors measured.
3. **Evaluate the assertion.** I would give a model the assertion and the passages. If one paper discusses a different population, or two papers appear to disagree, I would have a more capable model examine the discrepancy. I want to know what changed its conclusion and where it found the evidence.

I would also run all three steps with one model using the same tools. If improving the extractor saves most of the time, I would like to find that out before dedicating another server to the problem.

## What leaves the house?

The question I’m researching may itself be private even if every source I consult is public. Suppose I’m checking a statement in an unpublished report. A search for the title of a published paper would disclose my interest in that paper. A search containing a paragraph from my report could disclose the report itself. I want to decide which information I’m willing to send before the agent constructs a query.

A local model can call a remote tool. In the December tests, a failed local extraction could have caused a URL to be sent to a second service. I don’t know whether that happened. I would repeat the test with a fictitious report and a web page I control, record the destination and contents of each request, and deliberately make the first attempt fail. I would also run the task using only local documents and check whether any request left my machines. The [extraction record](../results/lab-notebook/2026-12-21-hermes-extraction.md#two-unresolved-questions-about-dispatch) identifies the two places where a fallback might have occurred.

## Would I have been better off using the larger model?

I would start with the [same set of assertions](08-research-agents.md#what-i-would-count-as-a-correct-answer) and run each of the following comparisons with the same sources and the same restrictions on what may leave the machines.

| Comparison | Question |
|---|---|
| Larger model alone, then smaller model alone | Which questions did each answer correctly, and how long did I spend correcting the others? |
| Same model at every step, then different models by task | How much did I gain by changing the model after accounting for the tools, additional prompts and transfers? |
| Specialist with and without review | Which errors did the reviewer catch? Which cases should have been referred but never reached it? |
| Same tasks isolated, then concurrent | How long did I wait for an interactive answer while another model was reading a document? |

I would count the time from the original question through verification, including failed retrievals, retries and my own corrections. I would report incorrect or unsupported answers alongside elapsed time. Otherwise a system could appear to improve simply by giving up earlier on the difficult questions.

The [November and December handoffs](08-research-agents.md#where-the-time-goes) establish that I can delegate work. Whether I can do as well as a much larger model, do it faster and keep the information private is the question I’m working on now.
