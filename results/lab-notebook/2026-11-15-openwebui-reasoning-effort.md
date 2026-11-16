# Open WebUI: research token usage and per-question reasoning effort

[All lab records](README.md) · [Related experiment: 6](../../investigations/06-sharing-galactus.md)

**Record type:** Comparison of reported usage and completed interface configuration; not a controlled inference benchmark.

**Discussion:** November 14–15, 2026. **System:** Open WebUI with DeepSeek-V4.1-Flash and GLM-5.3-Flash served by Project Maya on Galactus. **Sources:** [conversation and evidence ledger](../raw-logs/2026-11-15-openwebui-reasoning/README.md).

I began by comparing the time and token usage of two research answers. GLM produced fewer tokens in its final call, while DeepSeek generated individual tokens faster. The more important difference emerged later in the discussion: DeepSeek had searched roughly 40–50 websites and had done substantially more research. The cumulative totals therefore describe different amounts of work, rather than a controlled comparison of the cost of producing an equivalent answer.

The practical change was to add a **Thinking** control to each model in Open WebUI, so I could choose reasoning effort before submitting a question. I confirmed that the setup was done on November 15. The conversation records the menu configuration and a documentation-based compatibility check, but does not retain the installed settings or an end-to-end request trace.

## Reported token usage and speed

The export contains the earlier assistant's transcription of two screenshots. The image files themselves were not supplied with the Markdown export, so the following values remain transcribed observations rather than independently checked screenshot measurements.

| Metric | GLM-5.3-Flash | DeepSeek-V4.1-Flash |
|---|---:|---:|
| Final-call prompt tokens | 25,600 | 65,196 |
| Final-call completion tokens | 3,311 | 6,950 |
| Cumulative input tokens | 116,579 | 899,308 |
| Cumulative output tokens | 21,262 | 51,336 |
| Cumulative total tokens | 137,841 | 950,644 |
| Reported prompt processing rate, tokens/s | 240.4 | 194.8 |
| Reported generation rate, tokens/s | 19.2 | 22.3 |
| Reported prompt processing time, seconds | 70.9 | 9.1 |
| Estimated final-call generation time, seconds | 172.4 | 311.7 |

The generation estimates divide completion tokens by the rounded reported rate. DeepSeek's value is about 311.7 seconds, correcting the export's 311.2 seconds; these are estimates, not measured end-to-end research times. GLM's final call generated about 52.4% fewer tokens and took an estimated 1.81 times less generation time. DeepSeek's reported decode rate was about 16.1% higher.

The cumulative totals add correctly within each model. DeepSeek used about 6.90 times as many total tokens, but that ratio mixes input processing and generation across the research session. The difference was 812,803 tokens, of which 782,729 were input tokens: **96.3% of the difference came from input**, correcting the conversation's 84% statement. The final-call completion ratio was 2.10, while the cumulative output ratio was 2.41; those describe different quantities.

The prior assistant attributed Open WebUI's distinction between final-call and cumulative usage to its documentation and an issue report. No per-request accounting trace was retained. Likewise, the prompt counts divided by the reported processing rates do not reproduce the displayed processing times. Cache reuse and differing accounting scopes are plausible explanations, but these captures do not establish fresh-prefill work or a cache-hit count. I therefore do not combine the displayed times into a claimed total research latency.

## Why DeepSeek used more tokens

I clarified that DeepSeek had looked at approximately 40–50 websites. Additional searches and retrieved pages can enlarge later requests, and repeated model calls can process overlapping context. This provides a concrete explanation for much of the input-token difference without requiring the conclusion that DeepSeek was simply reasoning inefficiently.

The export does not contain a complete tool trace, a comparable GLM website count, or a scored comparison of the two answers. More extensive research may find useful evidence, but the number of pages alone does not establish a better answer. These observations support distinguishing research breadth, reasoning length, decode throughput, and time to a useful answer; they do not establish a general efficiency ranking between the models.

## Adding reasoning effort to Open WebUI

I wanted an effort selector available for each question, rather than repeatedly editing advanced parameters or changing a global token budget. The conversation selected Open WebUI's **Model Controls** for this purpose.

The setup was described as follows:

1. Open **Workspace → Models** and edit the model.
2. Locate **Model Controls**, described as below Advanced Params, and add a control.
3. Name the control **Thinking**, choose **Menu**, and set its parameter to `reasoning_effort`.
4. Enter the model-specific labels and values below, choose the default, and save.
5. Repeat for the other model. Select the desired effort from the control beside the message input before submitting a question.

These paths retain the wording used during setup. The export does not identify the installed Open WebUI version or include a settings-panel screenshot.

| Model | Menu label | Parameter value | Default discussed |
|---|---|---|---|
| DeepSeek-V4.1-Flash | Off | `none` | |
| DeepSeek-V4.1-Flash | Low | `low` | |
| DeepSeek-V4.1-Flash | Medium | `medium` | Medium |
| DeepSeek-V4.1-Flash | High | `high` | |
| DeepSeek-V4.1-Flash | Max | `max` | |
| GLM-5.3-Flash | Off | `none` | |
| GLM-5.3-Flash | Low | `low` | |
| GLM-5.3-Flash | High | `high` | High |
| GLM-5.3-Flash | Max | `max` | |

The initial DeepSeek proposal used Low, Medium, High, and Maximum; the final comparison added Off and shortened Maximum to Max. The payload value stayed `max`. Medium for DeepSeek and High for GLM were the recommended defaults. My final “Done.” confirms completion of the setup, but is not a separate readback of each option or default.

The discussion described the selected effort as persisting until changed. Thus “per-question” means that I can change it before the next submission, not that it automatically resets after every message. The two model definitions have separate menus.

GLM's shorter menu followed the documented mapping reported in the conversation: `none` → Off, `low` → Low, `medium` and `high` → High, and `xhigh` and `max` → Max. Separate Medium and High entries would therefore have been redundant for that reported mapping. DeepSeek was described as accepting a broader set of named levels and numeric values from 1–100, but the chosen menu uses named values only. These mapping claims were not checked against a captured local build.

### How the control reaches Maya

The intended connection uses the OpenAI-compatible Chat Completions endpoint, with the selected value at the top level of the request:

```json
{
  "reasoning_effort": "high"
}
```

This is a parameter fragment, not a complete request. The conversation distinguished `/v1/chat/completions` from `/v1/responses`, where effort was described as nested under `reasoning`:

```json
{
  "reasoning": { "effort": "high" }
}
```

The prior assistant reported checking Open WebUI and Maya documentation and recommended Chat Completions because of a reported Open WebUI Responses-translation issue. It did not actually inspect the installed request parser, capture an Open WebUI request, or read Maya's request logs. Its initial “Verified” wording consequently establishes only the reported documentation check, not successful end-to-end operation on Galactus.

A direct low/high request comparison was proposed, but no command output was supplied. Even a successful HTTP response would establish acceptance of a request, not by itself prove that the server applied the effort value. A retained request payload together with effective server settings or logs would close that gap. The [November 10 deployment record](2026-11-10-maya-dual-model-production.md) lists historical Maya ports 8081 and 8082; the conversation's example host and port were placeholders, not a new deployment setting.

### Effort is separate from a thinking budget

The discussion initially proposed both reasoning effort and a hard `thinking_budget`, including an 8,192-token budget. I clarified that I meant the effort level and wanted a convenient per-question UI. The completed change concerns the effort menus. No change to Maya's global thinking budget is established here.

An effort setting expresses a requested reasoning mode; it is not a fixed limit on the total tokens consumed by a research session. Even a per-request reasoning limit would not bound all input and output across repeated tool calls. Selecting a lower effort therefore needs to be evaluated against both answer quality and the resulting research behavior.

## FP16 prefill and the overthinking hypothesis

The conversation also examined Maya changes described in pull requests [#869](https://github.com/mw00/project-maya/pull/869) and [#870](https://github.com/mw00/project-maya/pull/870). The prior assistant described `MAYA_DS4_PROMPT_F16=1` as rounding dense prefill matrix outputs to FP16 before conversion back to FP32, and `MAYA_DS4_EXPERT_MMQ=1` as using quantized activations in an expert matrix-multiplication path. Those descriptions and the contributor's numerical results are retained as source claims in the export, not as new local tests.

I explicitly confirmed that **only `MAYA_DS4_PROMPT_F16=1` was enabled** among those two optimizations. The MMQ path was not part of the reported configuration. The [November 9 FP16 entry](2026-11-09-deepseek-fp16-prefill.md) remains the source for the local prefill measurements and their fidelity limits.

Numerical changes during prefill can change later token choices, so unchanged single-token decode code would not prove identical answers. However, this conversation contains no controlled on/off comparison establishing a systematic increase in reasoning length or tool use. The subsequent clarification about 40–50 websites gives a more direct account of the larger research workload. No new precision setting, reserve-memory change, or inference experiment was applied during this discussion.

## Published comparisons discussed

The conversation searched for external evidence after the first comparison proved too broad. The following are **claims reported by the prior assistant**, retained to document the discussion rather than independently validated benchmark results. The underlying papers, pages, and raw data were not supplied or rechecked for this notebook update.

| Report named in the conversation | Result reported there | Limit on using it here |
|---|---|---|
| TreasuryQA Bench, Appendix G | DeepSeek versus GLM-Flash: 13.84M versus 6.56M cumulative tokens; 100,800 versus 26,100 output tokens; 88,700 versus 19,700 reasoning tokens per attempt | Reported same Pi harness and high effort, but different providers; reported accuracy favored DeepSeek, 37.1% versus 27.1%, and median time favored DeepSeek, 8.8 versus 12.8 minutes. Not a local equal-quality comparison. |
| FastMetal, 39 common completed prompts out of 43 | Mean generated tokens 3,524 versus 2,084; visible answers 314 versus 297 words; times 47.8 versus 47.0 seconds | Provider-run comparison under default settings; no answer-quality grading reported. The 12.3× SQL example was an outlier, not the mean. |
| Lyceum checkpoint comparison | DeepSeek original versus 1017 at high effort: median 1,231 versus 616 output tokens | One coding prompt, three trials per setting as described; no checkpoint upgrade was performed here. The existing deployment record already names the 1017 checkpoint. |
| Artificial Analysis and a DGX Spark forum comparison | Hosted output speed 212 versus 46 tokens/s; separate same-hardware median 66 versus 53 tokens/s | Different serving systems and workloads; neither supplies a throughput prediction for Galactus. |

The export retains the source links and other reported quality and tokenizer comparisons. It also cites a coding-agent study using full GLM-5.3, which cannot establish the result for GLM-5.3-Flash. None of these claims is added to the notebook's measured model-result tables.

## Outcome and remaining measurements

The completed operational result is the reported setup of model-specific reasoning-effort menus in Open WebUI. The usage comparison also established why I should inspect research scope before treating a cumulative token ratio as model efficiency.

The remaining useful checks are an installed-version and settings snapshot, a captured request and effective effort value for each menu option, and repeated comparisons with the same task and context. A tool-free comparison would help isolate generation behavior; a separate research comparison should retain tool counts, per-call input and output, cache accounting, elapsed time, and answer quality. The FP16 on/off quality comparison remains unrun in this record. This documentation update performed no inference tests and changed no serving configuration.
