# Hermes prompt overhead and the case for bounded delegation

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Direct CLI size report, perceived latency, and proposed comparisons; no paired timing benchmark.

**Discussion:** November 14–15, 2026. **Measurement supplied:** November 15, 09:44:48, export timezone unspecified. [Evidence ledger and retained size report](../raw-logs/2026-11-15-harness-learning/README.md).

I wanted DeepSeek or GLM to direct smaller agents, but my MacBook did not appear to run a smaller model faster than the server ran the larger ones. I also found Hermes slower to use than my configured Open WebUI, despite both using the same inference backend. The discussion separated the speed of an individual generation request from the total work a harness asks the server and its tools to perform.

## What the CLI reported

The supplied `hermes prompt-size` output identified **platform=cli** and **model=deepseek-v4.1-flash**:

| Reported component | Bytes | Interpretation |
|---|---:|---|
| System prompt total | 25,631 | Includes the skills index and memory/profile blocks |
| Skills index | 11,300 | Part of the system total; do not add it again |
| Memory | 1,415 | Part of the system total |
| User profile | 1,341 | Part of the system total |
| Stable tier | 22,795 | Identity, guidance, and skills |
| Context tier | 0 | No project/cwd content reported in this tier |
| Volatile tier | 2,834 | Memory, profile, and timestamp |
| Tool schemas, 30 tools | 47,007 | Configured schema size reported by the CLI |
| System plus schemas, calculated | **72,638** | **70.94 KiB**; schemas account for **64.7%** |

The report also gave 25,175 system-prompt characters. Bytes, characters, and model tokens are different measurements. The earlier assistant estimated 15K–25K tokens, but no tokenizer output or server usage record supports that range, so I do not use it as a measured token count.

The two nonzero tiers sum to 25,629 bytes, two fewer than the displayed system total. I preserve the report rather than silently changing either value; separators or reporting details could explain the difference, but no implementation trace was supplied.

This establishes the CLI's reported prompt composition. It does not show the exact Desktop request or prove that every configured schema reaches the model. The conversation noted possible deferred tool loading, and the [earlier setup](2026-11-13-hermes-search-and-delegation.md) had already found different Desktop and shell environments. No actual list of the 30 tools or toolset-by-toolset size output followed this report. The generic tool inventory in the answer must not be treated as the installed inventory.

## Why the same backend can feel different

The leading hypothesis was additional input and agent-loop work, not a change in model weights. More instructions, different reasoning settings, extra model calls, repeated tool results, and poorer reuse of an unchanged prompt prefix can all increase time to an answer. Longer context, cache occupancy, and concurrent load can also change decode throughput on the same server. Streaming display adds another distinction between server timing and perceived responsiveness.

The proposed first comparison was the same short question through Hermes and Open WebUI with no tools invoked, matched model settings, and recorded server requests. The relevant counters are total and newly evaluated prompt tokens, cached tokens, prompt-processing time, time to first token, generated/reasoning tokens where available, decode rate, and final completion time. Repeated cold and warm requests should be separated. A second comparison would use a fixed tool task and count model calls, tool time, retries, and approvals.

Tool-schema reduction was proposed before removing small memory blocks. The skills index was another candidate. Deferred tool discovery might reduce initial input while adding discovery turns, so it needs an end-to-end comparison. No toolset was disabled, no prompt reduction measured, and no paired Open WebUI payload supplied in these conversations. The CLI capture supports investigating overhead; it does not establish the cause or size of the latency difference.

## Delegation does not require a faster local model

A subagent is a separate task context, not necessarily a separate model or physical computer. The Mac can run orchestration and tools while parent and workers send inference requests to Galactus. Workers can use the same model as the parent, a second large model, or the local Qwen endpoint.

The possible gains are bounded context, parallel source exploration, overlap between tool execution and inference, and a fresh review of a result. They come with additional prompts, summaries, coordination, and verification. Same-model reviewers can share errors. Concurrent workers on one host still compete for resources; even DeepSeek and GLM on separate GPU pairs share parts of the system. Their [dual-model deployment](2026-11-10-maya-dual-model-production.md) did not establish overlapping-load throughput.

The proposed starting comparison was one DeepSeek agent, DeepSeek with up to two DeepSeek workers, and DeepSeek with GLM workers. A local Qwen worker is a useful additional case because it uses separate hardware, but success in fewer turns may matter more than its nominal generation rate. Each case needs the same task, objective correctness checks, wall time, total tokens, aggregate throughput, and per-request latency under load. Deterministic search, extraction, and test scripts should remain an option when another reasoning loop adds little.

I expressed interest in subagents and questioned whether a swarm was worthwhile; I did not report deploying a swarm or accepting a particular concurrency configuration. The conversation recommended starting small and retaining Open WebUI as a baseline. The [November 13 Qwen handoff](2026-11-13-hermes-search-and-delegation.md) supplies a functional result, but not the controlled concurrency or speed comparison proposed here.

## Working question

The question is how much correct work the complete system finishes per unit time, with enough evidence to check the result. Tool count, model size, agent count, and an attractive benchmark score do not answer it individually. A custom read-only harness was illustrated as a way to capture exact requests and vary one factor at a time; it was not built or executed in this record.
