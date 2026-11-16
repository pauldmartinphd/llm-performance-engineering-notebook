# Hermes on Magneto: model routing and earlier context compaction

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Configuration inspection and reported changes; not a throughput benchmark.

**Work:** November 12–13, 2026. **System:** Hermes Desktop on Magneto, DeepSeek and GLM-Flash on Galactus, and Qwen through local oMLX. [Evidence ledger](../raw-logs/2026-11-12-hermes/README.md).

I already had Hermes connected to a backend, but wanted the smaller model on the Mac to take work away from DeepSeek. The inspection reported that Qwen was already assigned to context compression and long-page summarization. Delegation was a separate route: initially the worker still used DeepSeek, and it needed to be assigned to Qwen. Later [research tests](2026-11-13-hermes-search-and-delegation.md) established that this handoff could work, although it was not consistently selected.

The export includes the prior assistant's inspection summaries and tool-activity labels rather than the underlying configuration files and most tool outputs. The direct model-discovery JSON is an exception. I keep that distinction with the results rather than treating every reported inspection as a fresh readback in this notebook update.

## Routing and the direct Maya connections

The configured local worker was **`Qwen3.6-35B-A3B-oQ4e-mtp`**, served by oMLX at `127.0.0.1:8000`. One question called it Qwen3.5, but the reported configuration and later tests identify Qwen3.6. There is no evidence of a model swap during this record.

| Work | Initial reported route | Later state or decision |
|---|---|---|
| Main agent turns | DeepSeek-V4.1-Flash through the existing OpenWebUI provider | Direct Maya connections were prepared; the export does not retain a final selected-provider readback for every test |
| Context compression | Local Qwen through oMLX | Retained; trigger lowered from 50% to 20% |
| Long-page summarization | Local Qwen through `auxiliary.web_extract` | Retained, but this setting did not itself supply a page-fetching backend |
| Delegated subtasks | DeepSeek | Qwen target configured and subsequently exercised in research tests |
| Session titles | Automatic | Routing these to Qwen was suggested; no applied change established |

I supplied direct `/v1/models` responses from both Maya services:

| Endpoint | Returned model ID | Status | Advertised context |
|---|---|---|---:|
| `http://10.0.0.51:8081/v1` | `deepseek-v4.1-flash` | loaded | 1,048,576 |
| `http://10.0.0.51:8082/v1` | `glm-5.3-flash` | loaded | 1,048,576 |

DeepSeek advertised text and image input; GLM advertised text, image, and video input. These are endpoint metadata, not tests of those input modes. Both responses identify `meta.n_ctx` and `context_length` as 1,048,576; neither establishes successful inference at that length.

The first UI directions were wrong for the installed Desktop build: **Edit Models → Add provider** opened API Keys rather than a custom-endpoint form. The replacement procedure used `~/.hermes/config.yaml`, adding provider entries with `api`, `default_model`, and per-model `context_length`. The internal keys were `maya-8081` and `maya-8082`, with the URLs above. I requested recognizable labels, so the proposed display names became **DeepSeek V4.1 Flash**, **GLM 5.3 Flash**, and **OpenWebUI**, using each provider's `name` field without renaming its internal key.

The purpose of direct connections was to remove Open WebUI's middleware from Hermes's tool loop while retaining Open WebUI for browser chats. The discussion described possible prompt/default/filter transformations through Open WebUI, but did not capture a forwarded request. It therefore does not prove that the existing route had altered a particular request. This extends the earlier [API-routing discussion](2026-11-11-openwebui-services-and-access.md#direct-maya-api-versus-the-open-webui-api), not a measured comparison of proxy overhead.

## Matching context and changing compaction

The prior assistant reported that Open WebUI's model metadata and Hermes Desktop's session log agreed on a **1,048,576-token** DeepSeek window. An earlier 1,000,000-token log value was identified as an older fallback, not the current Desktop value. Hermes's reported reasoning effort was `medium`; Open WebUI's preset and global parameters were at Default. Neither “Default” nor an absent override identifies the effective server sampling values.

Compression initially triggered at **50%**, about **524,288 tokens**. Qwen's model configuration declared **262,144 tokens**, so the planned summarizer had a smaller context window than the parent. The assistant reported changing and rereading the Hermes threshold to **20%**, around **209,715 tokens**, while leaving DeepSeek's window unchanged.

This creates roughly 52K tokens of nominal space below Qwen's declared ceiling. It is not a hard bound on the summarization request: the trigger can be crossed by a large turn, and summary instructions, retained text, output allowance, and the build's message-trimming behavior affect the actual request. No near-limit compaction test or successful `/compress` trace was supplied. The change is a reported configuration improvement, not proof that overflow is impossible.

The [compression test plan](2026-11-13-context-compression-test-plan.md) supplies a concrete continuation-quality experiment. It also preserves a conflicting documentation claim that newer `web_extract` implementations no longer call an auxiliary model. The saved routing description above does not settle whether the active build used that path.

## Thinking and the worker's role

The discussion separated a global oMLX thinking default from per-task request overrides. The proposed task-specific settings were:

```yaml
auxiliary.compression.extra_body.enable_thinking: false
auxiliary.web_extract.extra_body.enable_thinking: false
```

These lines describe configuration paths and proposed values, not an exported YAML document. The later recommendation favored thinking off for straightforward web summaries, testing it before adopting it for compression, and keeping thinking available for multi-step delegated work. No explicit application or controlled thinking-on/off result was recorded, so they should not be treated as final saved values.

The intended worker tasks were bounded evidence extraction, log inspection, source lookup, and small well-specified investigations. DeepSeek would integrate the result and retain responsibility for final reasoning. Delegation only moves work when the parent actually calls the delegation tool; it does not automatically move every tool-selection turn to Qwen. Vendor benchmark claims discussed in the conversation do not establish local reliability or a latency gain for this quantized oMLX worker.

## Outcome and limits

The record establishes reachable direct Maya model-discovery endpoints, reported auxiliary routing and earlier compaction, and a subsequently functioning Qwen delegation path. It does not contain a matched DeepSeek-only versus delegated latency study, a compaction-quality evaluation, or complete effective configuration snapshots. The missing web dependencies and inconsistent autonomous tool choices are recorded separately. No model configuration was changed during this notebook update.
