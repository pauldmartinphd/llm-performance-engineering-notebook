# Hermes research: DDGS runtime repair, Qwen delegation, and incomplete recovery

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Functional research tests and reported timings; not a controlled model-speed comparison.

**Work:** November 12–13, 2026. **System:** Hermes Desktop on Magneto, DeepSeek as parent, Qwen3.6-35B-A3B through oMLX as worker. [Evidence ledger](../raw-logs/2026-11-12-hermes/README.md).

The investigation separated three failures that initially looked like one: a missing search dependency, an unreliable search response, and inconsistent selection of the Qwen worker. Installing DDGS made the search tool available. It did not make DuckDuckGo results reliable, and changing the profile did not make DeepSeek delegate every suitable lookup. One delegated workflow completed, while a later retest still bypassed Qwen.

## The first test did not invoke delegation

I supplied a research trace and asked whether delegation had failed. The prior assistant reported checking the corresponding session and finding **no `delegate_task` call, no child session, and no matching oMLX request**. DeepSeek had discussed delegation but used the local terminal instead. The inspected logs ended after terminal initialization, so that first test's completion was unknown.

The narrower conclusion is that delegation was not invoked in the inspected record. It is not a failed Qwen inference or proof that the configured worker could not run. A minimal delegated `pwd` test was suggested to isolate the handoff from web research, but no result for that particular test was retained.

## A selected search backend was not an available tool

The configuration showed the web toolset enabled and DuckDuckGo selected, but the active chat lacked `web_search`. Investigation reported multiple Hermes builds and Python environments: the shell command and Desktop did not necessarily execute the same installation. An initial instruction targeted a versioned environment under `~/.hermes/installs/`; the later diagnosis identified Desktop's active backend as the older environment under `~/.hermes/hermes-agent/venv`.

The final installation instruction was:

```sh
~/.hermes/hermes-agent/venv/bin/python -m pip install ddgs
```

The earlier session could not perform that install because permission was rejected. I then reported completing it. The subsequent inspection summary identified **DDGS 9.16.1** in the environment Desktop used and reported that the backend exposed `web_search`. Desktop also lost its gateway connection during the work; the assistant reported reconnecting it and restarting into a clean chat.

These are reported inspection results; the export does not contain the package listing, tool schema, or gateway health response. Later automatic search calls provide functional support for tool availability. The important correction was to check the running backend rather than infer its dependencies from a different CLI installation or a settings panel.

## Search and document reading were separate from Qwen analysis

I chose DDGS instead of Tavily and preferred local document handling over requiring the existing Docling server. Qwen can interpret text or rendered pages, but a model route alone does not fetch a URL or decode a file. In the inspected setup, `auxiliary.web_extract` was described as summarizing text after a separate extraction step.

The selected workflow used `web_search` for discovery, the browser for source pages, `pdftotext` for PDF text, and local rendering/OCR for scans. The default `SOUL.md` was reportedly updated so DeepSeek would choose these tools without a per-question instruction and delegate substantial analysis to Qwen with the extracted evidence and a bounded question. Docling remained an optional fallback for structure that local extraction lost, not a newly connected Hermes dependency. No private document contents or filenames are retained here.

## Tests and what they established

| Test or observation | Reported result | What remains limited |
|---|---|---|
| Initial research trace | No delegation call or worker request; terminal used | Inspectable trace ended before a final answer |
| Early automatic-search checks | Shell fallback; `web_search` absent from active chat | A configured backend did not establish dependency availability |
| Post-install backend inspection | DDGS 9.16.1; `web_search` available; gateway reconnected | Tool availability was checked before autonomous selection completed |
| Documentation lookup | DeepSeek selected DDGS; two searches returned no results | Automatic selection worked; retrieval did not |
| Same lookup, source fallback | Official README retrieved; local executable lookup returned exit 1; unnecessary clone command waited for approval | No executable on the Mac's `PATH` did not answer the upstream-default question |
| Original documentation run completion | About **14 minutes**, **19 model calls**, eventually correct answer by the assistant's review | Includes recovery and a five-minute approval timeout; not pure inference latency |
| Revised-profile retest | README retrieved but redundant checks continued; assistant stopped the run | Revised fallback had not passed a clean complete test |
| DDGS header workaround | Three test queries still returned empty results | No reliable repair established |
| Qwen release lookup | Parent delegated automatically; worker recovered by opening GitHub and found the release in **31 seconds** | Worker lookup timing, not parent-to-final-answer latency |
| Delegated research workflow | At least one automatic handoff produced a sourced final answer | Subsequent routing remained inconsistent |
| Last retest | DeepSeek bypassed Qwen and started a shell command | Prompt-only routing was not reliable |

The export summarizes these tests through the prior assistant's account of logs; it does not include the underlying timed traces or a common harness. The 31-second worker lookup and 14-minute documentation run are different tasks with different scopes. They must not be divided to claim a delegation speedup. The progress text mentions several searches and retests without unique run identifiers, so the table does not convert every activity label into a distinct completed experiment.

The five-minute delay was attributed to an approval request for a command combining deletion and repository cloning. The record establishes the wait and timeout, not successful execution of that command. It shows why tool selection and approval overhead can dominate time to an answer even when a source is already available.

## The documentation answer corrected an earlier simplification

The public test concerned llama.cpp's `--ctx-size`. The earlier assistant said omitting the flag and passing `--ctx-size 0` were equivalent. Its later review credited Hermes with identifying a distinction: the documented default was `0`, but omission allowed `--fit` to reduce context for available memory, whereas explicitly setting zero requested the model context without that reduction.

This is the dated test conclusion reported in the conversation. The export cites the upstream README and argument/fit sources but supplies no pinned revision or local execution comparison. The notebook therefore preserves the correction without presenting it as a newly verified rule for every later llama.cpp build or for Maya.

## DDGS remained intermittent

The final diagnosis reported that DuckDuckGo sometimes returned **HTTP 202 bot-check pages**, which DDGS surfaced as “No results found.” Other requests from the same Mac obtained actual results, including direct HTTP/browser requests. This supports separating at least some empty-result failures from the model's ability to formulate a query. It does not prove that every empty result had the same cause.

The tested header workaround did not make DDGS reliable. Qwen could sometimes recover by reformulating queries or opening a known primary source directly. DeepSeek then occasionally repeated work already done by the worker. The profile was tightened to let the parent use a source-backed worker result for a routine lookup and to stop when the evidence answered the question. One later bypass showed that saved instructions were not deterministic routing logic.

## Provider decision at the end of the record

Kagi was considered, then rejected because I did not want per-query billing for this local setup. The historical price discussion is not adopted as a current price reference. No Kagi account purchase, MCP connection, or provider switch was reported.

The final proposal was **SearXNG on an existing LAN container host**, with DuckDuckGo plus another engine and Hermes pointed at its JSON endpoint. The Mac's Colima Docker profile was reported broken, so the proposed location moved off the Mac. No SearXNG deployment or successful JSON query was supplied. **Hermes remained configured for DDGS at the end of the conversation.**

The completed work was dependency repair, restored tool exposure, profile guidance, and a demonstrated Qwen handoff. Reliable search, consistent automatic routing, a clean test of the final fallback instructions, and measured end-to-end gains remained open. This notebook update did not install a provider or rerun the research tests.
