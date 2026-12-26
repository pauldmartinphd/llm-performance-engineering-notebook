# Data tables

[Test results](../README.md) · [Models](../Models/README.md) · [Raw data](../Raw%20Data/README.md) · [Measurement method](../methodology.md)

I use these tables to compare runs. The source log can contain several printouts of one result. For example, the [Galactus archive](galactus-archive-benchmarks.md) contains 270 printed rows, including repeated output from the July diagnostics.

| Subject | Files |
|---|---|
| Galactus | [DIMM population](dimm-population.csv), [host STREAM](stream-host-sweep.csv), [2 TB repeat](stream-host-sweep-2tb.csv), [container](stream-container-rebaseline.csv) |
| llama.cpp archive | [Benchmarks](galactus-archive-benchmarks.jsonl) and [CLI](galactus-archive-cli.jsonl) |
| July measurements | [Conversation rows](conversation-llama-bench-results.csv), [diagnostic phases](diag-run-phase-index.csv), [diagnostic rows](diag-run-llama-bench-results.csv), [scheduler changes](patch-session-llama-bench-results.csv) |
| Model comparisons | [Selected measurements](headline-results.csv), [2 TB baseline](rebench-2tb-baseline.csv) and [GLM-Flash history](glm53-flash-historical.csv) |
| Maya v1.1.54 | [Individual observations](maya-v1154-prefill-observations.csv) and [printed summaries](maya-v1154-prefill-summary.csv) |
| November | [Short benchmarks](maya-november-short-benchmarks.csv) and [GLM long prompts](maya-glm-november-long-observations.csv) |
| December | Full GLM-5.3 [short tests](maya-december-full-glm53-short.csv) and [long prompts](maya-december-full-glm53-long.csv), [DeepSeek 1214](maya-deepseek-1214.csv) |
| Unified memory | [oMLX Qwen](magneto-omlx-qwen38.csv), [oMLX settings](magneto-omlx-final-settings.json) and [SilverSurfer summary](silversurfer-gufo-jan-summary.csv) |
