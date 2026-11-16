# Magneto: REA registration for LM Studio and Hopper

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Captured tool-integration setup; no model or reverse-engineering benchmark.

**Work:** November 15, 2026, at about 20:18. **System:** Magneto, Homebrew Node.js, LM Studio, and the REA reverse-engineering tools. [Evidence and source-turn ledger](../raw-logs/2026-11-11-openwebui-tools/README.md).

The conversation included a separate local-agent setup on Magneto. The captured commands reported Node.js **v26.13.1** and `npx` **11.20.0**, then ran:

```sh
PATH="/opt/homebrew/bin:$PATH" npx rea-agents@latest setup --client lm_studio
```

The setup displayed three changes and recorded approval to apply them: install Hopper as a deep-analysis provider, create the REA MCP registration for LM Studio, and install the REA reverse-engineering skill. Its completion output reported all three steps. The LM Studio configuration target was `~/.lmstudio/mcp.json`; the Hopper launcher was under `~/Applications/Hopper Disassembler.app/Contents/MacOS/hopper`; the skill target was `~/.agents/skills/reverse-engineer-anything`.

The displayed setup plan called for verifying the Hopper package and preserving unrelated client configuration. The transcript does not include an independent config diff or signature-check result, so the observed result is the installer's completion report. It explicitly stated that it would not install or upgrade Node.js, npm, Homebrew, Java, or Ghidra.

A final message still required opening Hopper to choose demo mode or activate a license, followed by `rea doctor`. No subsequent doctor output, LM Studio tool call, loaded-model identity, or analysis result was supplied. The setup therefore establishes reported registration, not a validated model-to-Hopper workflow. The package was requested as `latest`, and no resolved REA package version was captured.

This is distinct from [Ghidra's completed headless smoke test in the Open Terminal container](2026-11-11-openwebui-terminal.md). It does not establish that LM Studio uses the Galactus terminal, Hermes, or either Maya endpoint. No new installation was performed for this notebook update.
