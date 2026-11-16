# Magneto: REA registration for LM Studio and Hopper

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Captured tool-integration setup; no model or reverse-engineering benchmark.

**Work:** November 15, 2026, with the fuller setup output supplied at 20:19:12. **System:** Magneto, Homebrew Node.js, LM Studio, and the REA reverse-engineering tools. [Evidence and source-turn ledger](../raw-logs/2026-11-11-openwebui-tools/README.md).

## Resolving the Node.js selection

The fuller November 15–16 conversation adds the failure preceding this setup. REA rejected **Node 22.22.3**, selected from `~/.local/bin/node`, and printed minimum supported releases of 22.23.4, 24.22.1, and 26.12.1 for those lines. Homebrew already had **Node 26.13.1** installed. The issue was executable selection rather than absence of a compatible installation.

The supplied shell output also showed removal of a separate Node 24 installation, followed by Homebrew refusing to remove Node 26 because `marp-cli` depended on it. No forced removal was shown. The subsequent approach used a temporary PATH prefix to select the existing Homebrew installation. A persistent shell-path change was suggested but not confirmed. [Supplemental evidence](../raw-logs/2026-11-16-rea-class/README.md) preserves the sequence.

## Registration and provider choice

The conversation included a separate local-agent setup on Magneto. The captured commands reported Node.js **v26.13.1** and `npx` **11.20.0**, then ran:

```sh
PATH="/opt/homebrew/bin:$PATH" npx rea-agents@latest setup --client lm_studio
```

The setup displayed three changes and recorded approval to apply them: install Hopper as a deep-analysis provider, create the REA MCP registration for LM Studio, and install the REA reverse-engineering skill. Its completion output reported all three steps. The LM Studio configuration target was `~/.lmstudio/mcp.json`; the Hopper launcher was under `~/Applications/Hopper Disassembler.app/Contents/MacOS/hopper`; the skill target was `~/.agents/skills/reverse-engineer-anything`.

The displayed setup plan called for verifying the Hopper package and preserving unrelated client configuration. The transcript does not include an independent config diff or signature-check result, so the observed result is the installer's completion report. It explicitly stated that it would not install or upgrade Node.js, npm, Homebrew, Java, or Ghidra.

The fuller setup plan explicitly registered `/opt/homebrew/bin/node` as the MCP command, with the REA entry point under the npm execution cache. That reduces dependence on the GUI application's PATH, although it does not prove that the cached REA path remains available indefinitely. No later launch trace was supplied.

I initially objected to Hopper and asked for Ghidra. After discussing Ghidra's Java and native-decompiler requirements, I chose to use Hopper for the moment at 20:27. No Ghidra provider switch or Hopper removal was demonstrated. The following morning I specified Ghidra and no Hopper for the classroom installation; that is a separate plan, not evidence that this Mac's registration changed.

A final installer message still required opening Hopper to choose demo mode or activate a license, followed by `rea doctor`. No subsequent doctor output, LM Studio tool call, loaded-model identity, or analysis result was supplied. The setup therefore establishes reported registration, not a validated model-to-Hopper workflow. The package was requested as `latest`, and no resolved REA package version was captured.

This is distinct from [Ghidra's completed headless smoke test in the Open Terminal container](2026-11-11-openwebui-terminal.md). It does not establish that LM Studio uses the Galactus terminal, Hermes, or either Maya endpoint. No new installation was performed for this notebook update.

## Subsequent context failure and classroom plan

At 20:30 I reported that an initial request exceeded the context length. That establishes a reported failure while trying the integration, but not a successful REA tool call. The model identity, loaded window, and request trace were not captured. The [context and OpenCode entry](2026-11-15-rea-context-and-opencode.md) records the resulting investigation without treating the proposed settings as applied fixes.

The [November 16 classroom plan](2026-11-16-rea-classroom-demo.md) develops the LM Studio/OpenCode/REA/Ghidra arrangement into an ungraded team demonstration, with both a JavaScript application investigation and an optional native vulnerability exercise.
