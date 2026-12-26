# 9. Routing requests among specialized models

[Previous investigation](08-research-agents.md) · [Investigations](README.md) · [Machines](../hardware/README.md) · [Findings](../takeaways/general-principles.md)

I have met my original objective of hosting a personal assistant for my open source and research projects. The [December 26 entry](../results/lab-notebook/2026-12-26-personal-assistant.md) describes my decision to use the system for assistance in developing Technicomp Benchtop Linux.

I am extending the system across several servers to evaluate a separate hypothesis. A combination of smaller models may be able to provide assistance of comparable quality to a single larger model in less time if I can identify which requests require the larger model. In this investigation I also consider the information each model and each external service needs to receive.

## Configurations tested

In my [original two-server proposal](../results/reference-notes/undated-local-ai-infrastructure-proposal.md), I assigned a large reasoning model to one machine and several other models to a second. The following experiments address individual components of that proposal.

| Machine | What I tried | What I learned |
|---|---|---|
| [Galactus](../hardware/galactus/README.md) | I [left DeepSeek 1017 and GLM-5.3-Flash loaded](../results/lab-notebook/2026-11-10-maya-dual-model-production.md), each on two of the four V620s. | I could switch between models without reloading them. They still shared the same CPU and memory channels. I timed them separately. |
| [Magneto](../hardware/magneto/README.md) | I assigned Qwen3.6 through oMLX to [work on behalf of DeepSeek](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md). | I could assign compression, summarization and delegation separately. A [search sometimes bypassed the worker](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) altogether. |
| [SilverSurfer](../hardware/silversurfer/README.md) | I [timed Qwen](../results/qwen-3.8-flash-next.md) and later [loaded NemoChonk Nano](../results/lab-notebook/2026-12-21-gufo-nano.md) under Gufo. | I have a short completion for Qwen. The Nano log shows a single inference session, so I still need to measure the delay when a background task and an interactive request arrive together. |

These are observations from different configurations and dates. My [next pairing on Galactus](06-sharing-galactus.md#the-next-pair) is DeepSeek 1214 and Mistral 5 Flash (NemoChonk Flash). The smaller Nano model is the one I tried on SilverSurfer. I have no benchmark here for a very small browser model or for the system as a whole.

## Proposed software development test

On [December 4](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/Build%20Log/2026-12-04.md) I used Agama to install Benchtop Linux Build16.1 in a virtual machine. The installation completed successfully. I had set the installer’s default time zone to UTC and enabled location services and automatic time zone selection in GNOME. Agama displayed UTC as expected. About a minute after I logged in, GNOME switched to US Eastern time.

On [December 5](https://github.com/pauldmartinphd/benchtop-linux-notebook/blob/main/Build%20Log/2026-12-05.md) I confirmed the automatic selection of `America/New_York` on a fresh installation.

For the proposed test I would ask the assistant to use the [Benchtop Linux build log](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Build%20Log) to identify which settings governed time zone selection during installation and after login.

In the first trial I would give the model the full [installation records](https://github.com/pauldmartinphd/benchtop-linux-notebook/tree/main/Test%20Results/Agama%20VM) and build history for the test. In the second I would give the same model only the passages selected by a smaller model. I would check whether each answer identified both stages, cited the corresponding evidence and distinguished the installer default from the setting in effect after login. I would include retrieval and my own review in the elapsed time. I have yet to run this comparison.

## Citation retrieval

In the [December extraction test](../results/lab-notebook/2026-12-21-hermes-extraction.md) the extractor returned 92,033 characters from a Wikipedia article. It retained the links but dropped the superscript citation markers. To determine whether a cited paper supports a particular statement, I would separate the task into three operations.

1. **Locate the reference.** I would have the browser retrieve the page and preserve the relationship between the sentence, the footnote and the link. A very small, fast model could help choose which link to follow when several sources are cited. If the link is unambiguous, the browser can follow it without asking a model.
2. **Find the evidence.** A local search of the paper might be sufficient. If the paper is a scan I might first need a [specialized model for reading the page](../results/reference-notes/2026-12-model-selection.md#specialized-models). I want the exact passage, the page number and enough of the surrounding text to tell what the authors measured.
3. **Evaluate the assertion.** I would give a model the assertion and the passages. If one paper discusses a different population, or two papers appear to disagree, I would have a more capable model examine the discrepancy. I want to know what changed its conclusion and where it found the evidence.

I would repeat all three steps with one model using the same tools to distinguish the effect of model selection from that of improving the extractor.

## Data disclosed to external services

A research question may itself be private even if all the sources I consult are public. For example, a search for the title of a published paper would disclose my interest in that paper. A search containing a paragraph from an unpublished report could disclose the contents of the report. I would specify what information could be transmitted before the agent constructed a query.

In the December tests a failed local extraction could have caused a URL to be sent to a second service. The [extraction record](../results/lab-notebook/2026-12-21-hermes-extraction.md#two-unresolved-questions-about-dispatch) identifies two possible fallback paths. I would use a fictitious report and a web page I control, record the destination and contents of each request and repeat the test after deliberately causing the first retrieval to fail. I would also run the task using only local documents and check for outbound requests.

## Comparison with a single larger model

I would start with the [same set of assertions](08-research-agents.md#criteria-for-verifying-an-assertion) and run each of the following comparisons with the same sources and the same restrictions on what may leave the machines.

| Comparison | Measurements |
|---|---|
| Larger model alone, then smaller model alone | Correct answers, types of error and time spent checking and correcting the answers |
| Same model at every step, then different models by task | Change in total time, including tool execution, additional prompts and transfers |
| Specialist with and without review | Errors caught on review and cases that should have been referred but were missed |
| Same tasks isolated, then concurrent | Time to first token for an interactive request while another model processes a document |

I would count the time from the original question through verification, including failed retrievals, retries and my own corrections. I would report incorrect or unsupported answers alongside elapsed time. Otherwise a system could appear to improve simply by giving up earlier on the difficult questions.

The [November and December handoffs](08-research-agents.md#request-size-and-elapsed-time) demonstrated delegation in individual cases. A comparison of complete tasks is still necessary to quantify the effects of routing on elapsed time, accuracy and the information disclosed to third parties.
