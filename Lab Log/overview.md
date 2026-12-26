# How to read the lab log

[Chronological index](README.md) · [Models](../Test%20Results/Models/README.md) · [Machines](../Model%20Hosting/Machines/README.md) · [Investigations](../Model%20Hosting/Investigations.md) · [Findings](../Model%20Hosting/Findings.md)

I used AI to help design the experiments, generate benchmark scripts and analyze the output. In [May](2026-05-06-moe-throughput-predictions.md), for example, I used an AI-generated report to estimate the effects of speculative decoding and expert placement from the April results. The [July diagnostic runs](2026-07-14-1108-v3-diagnostic-run.md) provided measurements against which I could check proposed explanations.

I have kept the detailed July sessions with their original language. I revisited the introductions and the [investigations](../Model%20Hosting/Investigations.md) with the benefit of the subsequent experiments. That is why an explanation I considered in a session may differ from what I concluded later.

I keep the measurements with the experiment that produced them. For example, the November [DeepSeek placement test](2026-11-09-deepseek-tp2-and-tp4.md) includes a request for four-way tensor parallelism. The engine used two. That run tells me something about the behavior of the engine, but it gives me no basis for reporting a four-way rate.

The [model index](../Test%20Results/Models/README.md) is the quickest way to locate a particular result. The [machine index](../Model%20Hosting/Machines/README.md) helps when the hardware changed between runs. The [investigations](../Model%20Hosting/Investigations.md) connect experiments that addressed the same question, sometimes several months apart.

The [December 26 status entry](2026-12-26-personal-assistant.md) records my decision to use the system for assistance with Technicomp Benchtop Linux. I distinguish this assessment of its suitability for my projects from a benchmark comparing models or development tools.

## Dates and evidence

Where possible, I use the date I ran the experiment. A file's modification time may tell me when a log was written without telling me when the run began. The [undated entries](README.md#undated-runs) cover experiments for which I have no reliable run date. Importing another copy of a log adds evidence for the original run.

I kept the [July background](../Reference/2026-07-notebook-background.md) and the session records because my interpretation changed as I collected more information. The July entries open with the result. Expand the session record to follow the discussion, including unsuccessful attempts and explanations I subsequently discarded. Some [earlier filenames](filename-map.md) lead to sections of a combined record.

A terminal capture, a screenshot and a summary of a missing attachment support different conclusions. For example, I can calculate the acceptance rate from the [SilverSurfer counters](2026-11-02-silversurfer-gufo.md), but I cannot recover the exact request settings from a subsequent conversation about a log I no longer have. I identify these gaps where they affect a comparison.

## Reading the numbers

Prefill measures how fast the engine reads the prompt. Decode measures how fast it generates the answer. In `llama-bench`, `pp8192` denotes an 8,192-token prompt and `tg128` denotes 128 generated tokens. A chat request labeled 8K may contain a different number of tokens after the server adds its template. A request that reuses most of the preceding conversation may contain very few new tokens.

The [measurement guide](../Test%20Results/methodology.md) explains the metrics, memory accounting and controls. The [reproduction guide](../Test%20Results/REPRODUCE.md) links the original procedures. Commands in the session records describe what I ran or considered at the time. The build and machine details determine which of them apply to a later test.
