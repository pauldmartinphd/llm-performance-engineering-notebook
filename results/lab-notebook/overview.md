# How to read the lab notebook

[Chronological index](README.md) · [Models](../README.md) · [Machines](../../hardware/README.md) · [Investigations](../../investigations/README.md) · [Findings](../../takeaways/general-principles.md)

I use AI both as the subject of these experiments and as an aid in conducting them. For example, in [May](2026-05-06-moe-throughput-predictions.md) I had a model use the April measurements to estimate what would happen if I changed expert placement or tried speculative decoding. In [July](2026-07-14-1108-v3-diagnostic-run.md) I used it to help work through the diagnostic runs. A prediction, a proposed command and the output I got when I ran a command on Galactus are three different pieces of information.

I have kept the detailed July sessions with their original language. I revisited the introductions and the [investigations](../../investigations/README.md) with the benefit of the subsequent experiments. That is why an explanation I considered in a session may differ from what I concluded later.

I keep the measurements with the experiment that produced them. For example, the November [DeepSeek placement test](2026-11-09-deepseek-tp2-and-tp4.md) includes a request for four-way tensor parallelism. The engine used two. That run tells me something about the behavior of the engine, but it gives me no basis for reporting a four-way rate.

The [model index](../README.md) is the quickest way to locate a particular result. The [machine index](../../hardware/README.md) helps when the hardware changed between runs. The [investigations](../../investigations/README.md) connect experiments that addressed the same question, sometimes several months apart.

## Dates and evidence

Where possible, I use the date I ran the experiment. A file's modification time may tell me when a log was written without telling me when the run began. The [undated entries](README.md#undated-runs) cover experiments for which I have no reliable run date. Importing another copy of a log adds evidence for the original run.

I kept the [July background](../reference-notes/2026-07-notebook-background.md) and the session records because my interpretation changed as I collected more information. The July entries open with the result. Expand the session record to follow the discussion, including unsuccessful attempts and explanations I subsequently discarded. Some [earlier filenames](filename-map.md) lead to sections of a combined record.

A terminal capture, a screenshot and a summary of a missing attachment support different conclusions. For example, I can calculate the acceptance rate from the [SilverSurfer counters](2026-11-02-silversurfer-gufo.md), but I cannot recover the exact request settings from a subsequent conversation about a log I no longer have. I identify these gaps where they affect a comparison.

## Reading the numbers

Prefill measures how fast the engine reads the prompt. Decode measures how fast it generates the answer. In `llama-bench`, `pp8192` denotes an 8,192-token prompt and `tg128` denotes 128 generated tokens. A chat request labeled 8K may contain a different number of tokens after the server adds its template. A request that reuses most of the preceding conversation may contain very few new tokens.

The [measurement guide](../methodology.md) explains the metrics, memory accounting and controls. The [reproduction guide](../../REPRODUCE.md) links the original procedures. Commands in the session records describe what I ran or considered at the time. The build and machine details determine which of them apply to a later test.
