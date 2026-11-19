# REA context overflow and the proposed OpenCode workflow

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Reported context failure, architectural investigation, and proposed configuration; no completed comparative run.

**Discussion:** November 15–16, 2026. [Evidence ledger](../raw-logs/2026-11-16-rea-class/README.md).

After [registering REA in LM Studio](2026-11-15-magneto-rea-lm-studio.md), I reported an error that the number of tokens exceeded the context length. The conversation did not retain the model identifier, loaded context setting, request token count, or full error response. Tool definitions were a plausible source of initial overhead, but the evidence does not isolate the cause or establish a successful fix.

## Three different context limits

The discussion separated the model's loaded context window, REA's tool schemas, and the size of the analysis results. Conversation history and reserved generation space also occupy the request. More system memory does not change the context value with which a model was actually loaded.

The proposed REA setting was `REA_MCP_INPUT_SCHEMA_PROFILE=compact`, described in the conversation's documentation review as the default compact schema profile. It reduces schema detail without removing the analysis operations. It does not compact accumulated conversation history. The separate `REA_MCP_MAX_RESPONSE_BYTES` setting was described as a response-size ceiling, with a documented 10 MiB default. A byte limit is not a token budget, and increasing it would not solve an oversized prompt.

Neither setting was read back from my running MCP process. The illustrative context-allocation percentages in the earlier answer were not measurements and are not retained as results. Evidence export and bounded requests were proposed so an investigation could retain full findings outside the immediate model context while asking about individual functions or small batches.

A fresh chat with only REA enabled was suggested to distinguish initial schema overhead from accumulated analysis output. A 32K loaded context was proposed for initial trials, with larger windows considered where memory allowed. No controlled context sweep, successful retry, or analysis trace followed the report.

## The proposed separation of responsibilities

I asked whether OpenCode should run the investigation while LM Studio served the model. The resulting architecture was:

```mermaid
flowchart LR
    User[Investigator] --> OC[OpenCode: agent loop and context]
    OC <-->|Model API| LM[LM Studio: local inference]
    OC <-->|MCP| REA[REA: inspection and evidence]
    REA --> JS[JavaScript and Electron analysis]
    REA --> GH[Ghidra: native analysis]
```

REA belongs on OpenCode's tool connection in this arrangement. The model API connection to LM Studio is separate; LM Studio does not need to relay OpenCode's MCP requests. Hopper was the initially installed native provider on Magneto, but the later classroom decision was Ghidra with no Hopper installation.

The discussion described OpenCode's automatic compaction, overflow recovery, and MCP Code Mode as reasons to investigate it for longer sessions. Those were version-specific documentation claims, not features demonstrated in my installed environment. Compaction can remove useful evidence, and it cannot by itself make a fixed schema payload fit. A more compact tool interface and history management address different sources of overhead.

The historical configuration example was:

```json
{
  "$schema": "https://opencode.ai/config.json",
  "compaction": {
    "auto": true,
    "keep": { "tokens": 12000 },
    "buffer": "20%"
  }
}
```

This was a proposal to merge with existing configuration, not a captured file or tested setting. Its nominal 20% reserve was not an observed compaction threshold. The exact schema and behavior need checking against the installed release before reuse.

## Why changing the model application was not the immediate answer

I also considered Jan. The relevant lesson was that replacing LM Studio with another model server would not remove tool definitions, large tool results, or a growing conversation. Holding the model, quantization, backend, and inference settings constant would be necessary before attributing quality or speed to the serving application.

The recommendation was to retain LM Studio where it already loaded the model and use OpenCode for orchestration. A direct connection to an existing inference server was another possible arrangement. Neither a Jan migration nor a direct Maya connection was implemented in this conversation. The [classroom plan](2026-11-16-rea-classroom-demo.md) explicitly retained local LM Studio so students could see the components working together.

## Verification still needed

The November 16 follow-up clarified where to register REA for OpenCode Desktop. OpenCode starts the REA MCP server, and LM Studio supplies the model over its API. For native analysis, Ghidra runs through REA's provider. The proposed Windows and Mac procedure checks the provider, reruns REA setup for OpenCode with the Ghidra and Java paths in the same terminal, then restarts Desktop. This matters because Desktop can start with a different environment from the shell. [Student setup and verification sequence](../teaching/2026-11-16-rea-workshop/follow-up.md)

Registration, process connectivity, tool discovery, a real tool call, and useful analysis are separate checkpoints. A model identifying its own backend is not sufficient evidence of which endpoint supplied the answer; the selected provider and LM Studio request activity need to agree. Likewise, a listed MCP server does not prove that the native decompiler runs.

The useful follow-up is a bounded analysis with the exact model and loaded context recorded, actual schema/request sizes, successful tool outputs, and any compaction event preserved. That would test whether OpenCode improves this workflow. No such comparison was performed while adding these notes.
