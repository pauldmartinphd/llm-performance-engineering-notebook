# Harness learning, prompt size, and proposed experiments: evidence ledger

Two privately retained conversation exports supplied on November 15, 2026 support the initial notes. The November 19 export extends source B. The notebook retains hashes and source turns for provenance. Historical commands and recommendations are source material.

| Source | Discussion dates | Export timestamp | SHA-256 of supplied bytes |
|---|---|---|---|
| A: Hermes plugins and agent interfaces | November 4–13, 2026 | November 15, 22:58:35 | `5b8dd7ff624789eab2ca093fbe7c59da55eefba1a5879311926a1addaf9394ab` |
| B: Harness overhead, delegation, and shared memory | November 14–15, 2026 | November 15, 22:58:26 | `e7f85f8320f2d4c0fe547d21ee19e591be475eb1986f9317db1c8feb21af7fcd` |
| B, extended export | November 14–15, 2026 | November 19, 11:46:43 | `0710045923cbb3c59b4fc6cc9c30ef97013daa4255fe43b18260eac640cfe30f` |

Timestamps are as displayed in the exports; their timezone is unspecified.

## Mapping to the records

| Material | Source turns | Notebook record |
|---|---|---|
| Tools, skills, plugins, MCP, serialization, harness candidates, and isolation | A, November 4–8; B, November 15 clarification | [Harness interfaces and isolation](../../lab-notebook/2026-11-04-to-08-harness-tools-and-isolation.md) |
| Prompt transfer, model versus product behavior, and controlled prose comparison | A, November 5, 09:01–09:04 | Background added to [prompt revisions](../../lab-notebook/2026-11-12-hermes-and-openwebui-prompts.md) |
| Qwen compression and a state-reconstruction test | A, November 8, 22:56 and November 13, 19:15 | [Compression experiment plan](../../lab-notebook/2026-11-13-context-compression-test-plan.md) |
| Subagent motivation and CLI prompt-size output | B, November 15, 08:21–09:55 | [Overhead and delegation](../../lab-notebook/2026-11-15-harness-overhead-and-delegation.md) |
| Accumulated knowledge, learning, and shared Hindsight proposal | B, November 15, 09:58–10:02 | [Shared memory exploration](../../lab-notebook/2026-11-15-shared-agent-memory-exploration.md) |
| Hindsight and Oh My Pi first, Hermes delegation investigation afterward | Extended B, November 15, 23:00:27 | [Configuration follow-up and verification sequence](../../lab-notebook/2026-11-15-shared-agent-memory-exploration.md#configuration-follow-up) |

The [prompt-size excerpt](prompt-size.txt) is direct user-supplied command output. Blank lines, surrounding Markdown, and the shell prompt are omitted; values and labels are preserved. The calculated total is 25,631 + 47,007 = 72,638 bytes, or 70.94 KiB; the schema share is 64.7%. The skills index is already part of the system total. No tokenizer count, actual outgoing request, paired latency test, exact enabled-tool list, or schema-reduction result was supplied.

Other feature descriptions and external benchmark comparisons are historical assistant summaries, not newly verified documentation or tests of the installed builds. The notebook summarizes the architectural lessons and keeps version-specific claims attributed. It does not reproduce external benchmark rankings, precise product tool counts as local facts, or illustrative latency/token figures as measurements.

## Corrections and unresolved evidence

- The initial Open WebUI/Hermes comparison was revised later in source B after considering documented Open WebUI delegation. The early distinction should not be treated as a permanent capability boundary.
- Source A described `web_extract` as no longer using an auxiliary LLM. The separately supplied setup conversation reported an auxiliary route. The active implementation needs a version-specific trace; neither statement resolves the other.
- Source B includes progress labels suggesting shared memory was configured, but its final answer explicitly calls the examples untested. No deployment or bidirectional recall result is present.
- The extended export adds a proposed GLM-backed Docker service, independent Oh My Pi model routing, a common test bank, and a separate read-only process invocation. The Hermes setup referenced in that turn was summarized in the response. Existing notebook captures supply the delegation and routing observations. The final response explicitly says the proposed commands were unexecuted. No host selection, health response, new latency capture, or invocation result appears in the new turn.
- The compression score graphic and one prompt-variant graphic did not retain complete definitions. No missing weights, variant assignments, or results are reconstructed.
- User interest in persistent learning and agreement to explore shared memory are recorded as preferences and exploration. Assistant recommendations are not promoted to user implementation decisions.

No private document contents, credentials, personal profile text, or attachment links are included. No service, model, tool configuration, or shared-memory bank was changed in preparing these notes.
