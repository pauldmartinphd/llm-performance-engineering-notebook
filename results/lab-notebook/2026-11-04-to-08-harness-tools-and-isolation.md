# Agent harnesses: tools, model compatibility, and execution boundaries

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Learning notes and exploration; compatibility and isolation tests proposed, not run.

**Discussion:** November 4–8, 2026, with a November 15 clarification of the harness comparison. [Evidence ledger](../raw-logs/2026-11-15-harness-learning/README.md).

I started by asking how Hermes plugins worked. The useful distinction was between the model that selects an action, the inference server that runs the model, and the harness that executes the action and returns its result. This explains why adding an agent does not require training another model, while connecting an ordinary chat endpoint does not by itself establish reliable tool use.

## The interfaces serve different purposes

| Component | What I learned | Consequence for this setup |
|---|---|---|
| Tool | An executable operation with an interface the model can request | A generated request still needs validation, execution, and a returned result |
| Toolset | A group of enabled tools | Selecting capabilities also changes the instructions and schemas presented to the model |
| Skill | A reusable procedure, sometimes with scripts and reference files | The model must discover and follow it; saving a skill does not change model weights |
| Native plugin | Code extending a runtime through tools, providers, commands, or hooks | An event hook can run without a model choosing a tool |
| MCP server | A standard interface exposing tools, resources, or prompts | It may be supplied by the application developer, a third party, or a custom adapter |
| Harness | The loop managing requests, tool results, history, limits, and execution | It can be a small program or a much larger agent application |

An MCP server need not be a separate network machine. It can be a local process communicating over standard input/output, an embedded integration, or a remote service. MCP standardizes the connection; it does not automatically limit permissions or reduce the size of the tool catalog in context.

For Open WebUI, the discussion distinguished backend Python Workspace Tools, OpenAPI services, and MCP integrations. It described direct Streamable HTTP MCP connections and `mcpo` as a bridge from local-process MCP to an OpenAPI endpoint. GitHub, browser automation, filesystem, Git, and memory adapters were candidates. A small Maya monitoring/benchmark API was another possible custom tool service. These were integration ideas, not installation results. The later [Open Terminal record](2026-11-11-openwebui-terminal.md) documents the execution environment actually added.

## Why Maya still matters

The model's native tool format and the client-facing API are separate. In a structured API path, the serving stack must represent tool definitions and results in the model's expected format, then return generated calls in a form the harness can execute. Maya does not need to implement the requested filesystem operation or understand the benchmark itself. It does need to preserve the tool-calling exchange correctly. A raw-text parser in the harness is an alternative architecture only when that harness explicitly implements it.

The conversation initially overstated compatibility, then distinguished documentation support from a working deployment. Maya's documented OpenAI- and Anthropic-compatible paths were discussed as candidates for different harnesses. Gufo's model-specific tool behavior and a reported Claude Code cache incompatibility remained matters to verify in the installed build. I do not retain the broad compatibility table as a set of passed tests.

The proposed first test was a tool with string and integer arguments, followed by a second call dependent on its result, and a final answer using both observations. Follow-up cases would cover malformed arguments, streaming calls, multiple calls, large results, and calls after compaction. Success on the first exchange would establish only basic compatibility. The [later Hermes research tests](2026-11-13-hermes-search-and-delegation.md) demonstrate selected working paths, not every model/harness combination discussed here.

## Tool count does not measure capability

Pi was discussed as a minimal baseline built around read, write, edit, and shell operations. A shell can invoke search tools, Git, APIs, tests, or another agent process, so four interfaces can expose a very broad set of capabilities. Dedicated tools can instead provide structured results, more precise editing, clearer permissions, and managed worker lifecycles. Fewer schemas may reduce initial overhead while requiring more commands and model turns to finish the same task.

Oh My Pi was explored as a substantially extended coding harness, with language-server navigation, debugging, hash-anchored editing, browser tools, and managed subagents. OpenCode, Jan Agent, LM Studio, and Claude Code were also considered. The distinction between a chat application, model runner, and harness describes roles; one product can perform several. No installation or local ranking of these candidates was established in these conversations.

The discussion also considered Claw Code and related projects. Their popularity and architectural ancestry did not establish suitability or measured performance. The useful selection criteria remained tool reliability, recovery, context retention, cache behavior, and independently checked task completion.

An early recommendation treated Hermes as the natural next step beyond Open WebUI. The November 15 discussion revised that position after considering Open WebUI's documented delegation and other agent features. My configured Open WebUI already covered much of the desired work. Hermes remained interesting for accumulated memory and procedures, and Oh My Pi for specialized development tools, rather than because another application was required to execute a tool. Installed feature availability and comparative benefits still needed testing.

## Isolation was an architecture choice, not a completed deployment

I asked whether Hermes could run Pi in a sandbox. The discussion separated permission prompts from enforced isolation, and isolating shell commands from isolating the entire agent process. A local execution backend uses its account's access; selecting a container backend does not automatically confine independently running plugins, MCP servers, or browser sessions.

The proposed Linux arrangement was a whole-process rootless container with a disposable checkout, a separate home directory, limited mounts, and access to the remote inference endpoint. A microVM or separate VM was considered for stronger separation. The model server would remain outside the worker environment. A container with networking disabled would need an explicit route or proxy before Pi could reach Maya.

Hermes launching Pi would add a second agent loop and expose Pi as a subprocess, without automatically controlling its internal tool calls or state. Sandboxing Pi directly was therefore proposed as the simpler starting point. No isolation configuration was applied or escape/boundary test recorded here.

## Open comparison

The experiment remains to hold the model, repository revision, task, permissions, sampling, and resource limits constant while varying the harness. Repeated runs should use independent correctness checks and distinguish initial prefill, later uncached prefill, decoding, tool execution, retries, and total completion time. External benchmark spreads discussed in the conversation motivated this test; they are not local results or evidence of a universal winner.
