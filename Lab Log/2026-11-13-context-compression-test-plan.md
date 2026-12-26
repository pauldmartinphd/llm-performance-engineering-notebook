# Testing whether a Qwen summary preserves the state of an investigation

[Lab log](README.md) · [Investigation 7](../Model%20Hosting/Machines/Unified%20Memory.md)

**Discussion:** November 8 and 13, 2026. [Evidence ledger](../Test%20Results/Raw%20Data/2026-11-15-harness-learning/README.md).

If Qwen3.6-35B omitted a filename, a constraint or the reason I had abandoned an earlier explanation, its summary could read well and still cause the next agent to repeat the same mistake. I would judge the summary by whether another agent could resume the investigation from it.

## Proposed workload and controls

The proposed input was a synthetic **30K–50K-token** debugging investigation with an answer key. It would distribute exact filenames, function names, commands, errors, and configuration values across the transcript. It would also include failed hypotheses, a setting revised later, a rejected workaround, a final root-cause finding, three outstanding tasks, and a restriction that must remain in force. Synthetic material keeps private documents out of this evaluation.

Qwen would reduce that record to **2,000–3,000 tokens**, preserving established findings separately from speculation and retaining the latest valid state. A fresh main-model session would receive only the summary and answer questions about the rejected hypothesis, current configuration, responsible function, reproduction command, restriction, remaining work, and unverified observations.

| Condition | What it tests |
|---|---|
| Full transcript supplied to the main model | Baseline ability to reconstruct the task state |
| Qwen summary supplied to a fresh main-model session | Whether the smaller compressor preserves enough information to continue |
| Main-model summary supplied to a fresh main-model session | Whether any loss is specific to the compressor choice |

Each condition should be repeated with a fixed answer key and matched continuation questions. Exact-value retention, correct supersession of old facts, unsupported additions, and the next decisions should be scored separately. The export's weighted-score graphic did not preserve actual category weights; no numerical score or pass threshold can be recovered from it.

The conversation suggested roughly **10:1–20:1** compression as an initial target, not a measured achievement. The stated input/output ranges can also produce ratios outside that band, so each run needs its actual token counts. Timing should include input prefill, compression generation, and the resumed agent's work. A smaller model processing a long input is not automatically faster.

## Capacity and source recovery

The smaller compressor must fit the material it is asked to summarize, including instructions and output allowance. A large parent context does not imply a matching auxiliary context. The [later setup record](2026-11-12-hermes-routing-and-compaction.md) reports a 20% trigger for the 1,048,576-token parent and a declared 262,144-token Qwen window. This planned 30K–50K test would assess retention at a moderate size; it would not validate compaction near that trigger or establish that overflow cannot occur.

The broader context-management lesson was to keep active context selective while preserving retrievable source evidence. Skill catalogs, on-demand schemas, bounded tool output, file references, and separate worker contexts reduce different kinds of overhead. A summary is not a replacement for the original evidence when exact details matter later.

## A version conflict to resolve

The November 8 explanation said that newer Hermes `web_extract` used deterministic extraction/truncation and no longer used an auxiliary LLM. The separate November 12–13 setup conversation reported `auxiliary.web_extract` assigned to local Qwen. Neither export pins the relevant implementation sufficiently to reconcile those claims, and the setup investigation found different CLI and Desktop environments.

I would trace one extraction on the running build and look for the corresponding Qwen request. I could then determine whether Qwen had retrieved the text, summarized text retrieved by another tool or handled a separate delegated task. The [December extraction report](2026-12-21-hermes-extraction.md) left this question open.
