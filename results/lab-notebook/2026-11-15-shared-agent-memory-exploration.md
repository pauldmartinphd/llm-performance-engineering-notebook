# Persistent learning and a shared memory service for Hermes and Oh My Pi

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Preference, architecture exploration, and proposed validation; no shared-memory deployment demonstrated.

**Discussion:** November 15, 2026. [Evidence ledger](../raw-logs/2026-11-15-harness-learning/README.md).

Although a smaller tool catalog appealed to me, I specifically liked the possibility that Hermes could accumulate information about my environment and workflows over time. That changed the comparison from selecting the lightest coding harness to deciding where durable knowledge should live. I agreed to explore a shared, self-hosted knowledge store that Hermes and Oh My Pi could both use. That agreement was to investigate the idea; the export ends with a deployment plan rather than a working service.

## What learning means here

The discussion separated concise user/environment memory, searchable session history, reusable procedural skills, and background review of earlier work. These mechanisms save and retrieve information outside the model; they do not update its weights. A small always-loaded memory can therefore coexist with a much larger history and skill library without placing all of it in every request.

The assistant described Hermes as supporting automatic memory and skill updates, and Oh My Pi as offering optional memory backends and experimental learning mechanisms. Those were documentation/source summaries. The conversation did not capture the installed versions, effective review schedule, memory-provider status, or a successful automatic update. Specific default capacities and review frequencies quoted in the answers should not be assumed to describe the running Desktop backend.

Automatic retention also depends on selecting the right information and saving it accurately. A remembered inference can become a false fact, and a once-correct setting can become obsolete. The proposed evaluation included visible update notifications and review of saved memories and skills. No change to those settings was confirmed. Background review may itself invoke the main model, so its token and timing cost belongs in the performance comparison.

## Hindsight was the proposed common service

The assistant identified Hindsight as a candidate with documented integrations for both harnesses. The proposed operations were **retain** for storing extracted knowledge, **recall** for retrieving relevant evidence, and **reflect** for synthesizing across stored material. The design would share a memory bank while keeping each agent's chat history, active context, and execution loop separate.

| Proposed choice | Reason and status |
|---|---|
| Always-on LAN host | Avoid tying memory availability to the MacBook; host not deployed in this record |
| Existing local model endpoint | Use local inference for memory processing; actual route and resource contention untested |
| One shared bank identifier | Allow both integrations to address the same knowledge store |
| Project-tagged observations plus global memories | Keep repository context distinguishable from general preferences |
| Initial recall limit of 1,024 tokens | Bound added context while testing usefulness; not a measured optimum |
| Existing native Hermes memory retained | Add shared retrieval without assuming migration is required |
| Versioned native skill files | Keep executable procedures separate; shared factual memory does not synchronize skill files |

The supplied container and client configuration examples contained placeholders and were explicitly described as untested. Progress labels such as “Configured shared memory” are not proof of a change when the final answer presents only a plan. There is no service log, health response, bank listing, saved client configuration, or successful recall result in the export.

The proposed division was Hermes as a persistent general assistant and Oh My Pi as a specialized coding agent, with Open WebUI remaining useful for the existing interactive workflow. This was an assistant recommendation following my stated interest, not a confirmed migration decision or evidence that Oh My Pi had been installed.

## Proposed bidirectional test

First, give Hermes a distinctive, non-sensitive fact about a synthetic test project and verify it is retained with its source. Start a fresh Oh My Pi session and ask about that project without supplying the fact again. Then save a new project-specific decision through Oh My Pi and ask Hermes to retrieve it in a fresh session. Successful retrieval in both directions would establish sharing more directly than matching configuration files.

The next questions are whether project scoping behaves as intended, whether a corrected decision supersedes its older value, and whether recalled statements retain usable provenance. Retention and recall latency, added prompt tokens, background inference, and interference with interactive requests should be measured before increasing the recall budget or depending on reflection. These are open checks, not completed tests.

Private documents are excluded from these notes and should not become test fixtures for the proposed experiment. The conversation raised separate protected storage for confidential material; neither bank tags nor automatic secret scrubbing were established as an access-control boundary. No material was ingested during this notebook update.

The decision reached was to explore shared memory because accumulated knowledge matters to my workflow. Choosing a backend, deploying it, validating bidirectional retrieval, and determining whether the saved knowledge improves later work remain open.
