# Local AI-assisted reverse engineering: team workshop

[Notebook record](../../lab-notebook/2026-11-16-rea-classroom-demo.md) · [Student follow-up](follow-up.md) · [Instructor notes and native exercise](instructor/README.md)

**Format:** 75-minute instructor-led demonstration; Windows and macOS; one capable computer per team. No grading, submission, or formal deliverable.

**Status:** This guide uses the revised November 16 plan. The live sequence starts with the Notes example and leaves Ghidra for the end. Some students needed help finishing setup. The record gives no team-by-team results or successful native analysis.

The goal is to see how a local model can direct a real software investigation and then check its conclusions against evidence. OpenCode runs the agent loop, LM Studio serves the model, REA provides MCP analysis tools, and Ghidra performs native analysis when required. OpenCode connects separately to LM Studio and REA. **Do not install Hopper for this workshop.**

## Preparation and room organization

Form teams around the most capable Windows and Mac computers. Three or four people per machine was the proposed arrangement: one operates, others diagnose setup issues, interpret output, and suggest questions. Rotate the operator when the investigation begins. Demonstrate each checkpoint, but allow teams that have passed it to advance.

Prepare a USB drive with:

- A tool-capable GGUF model that fits the team machines; optionally a smaller fallback.
- LM Studio installers for the required platforms.
- The selected Ghidra release ZIP and full JDK installers for Windows x64, macOS ARM64, and Intel Mac where needed.
- The REA Notes sample ZIP.
- Optional native license-checker binaries for the instructor exercise. Students can also use the built-in targets in the [follow-up](follow-up.md#inspect-a-program-already-on-your-computer).

The proposed drive format was exFAT to accommodate both operating systems and model files larger than 4 GB. Copy model files to local storage before loading them. A Windows example in the source imported from a USB drive letter; the sequence here instead copies first, consistent with the stated preparation plan. Node, OpenCode, and REA installation may still need network access, so the USB kit is not a demonstrated fully offline installer.

| Minutes | Activity |
|---|---|
| 0–5 | Teams and architecture |
| 5–15 | LM Studio and model |
| 15–25 | OpenCode connection |
| 25–35 | Install REA and connect it to OpenCode |
| 35–40 | Verify a REA tool call |
| 40–60 | Investigate Notes |
| 60–75 | Compare findings, continue the investigation, or add Ghidra |

Start the Notes investigation as soon as the model and MCP connections work. If those connections are still blocked around minute 40, join a working team. Add Ghidra after the Notes investigation if time permits.

## 1. Start LM Studio and load the model

Use the [LM Studio download](https://lmstudio.ai/) for the operating system and architecture. Import the supplied GGUF file, then load it and start the local API server on port `1234`. The discussion proposed at least 32K loaded context where memory permits; this is a starting point to pretest, not a measured minimum for REA.

If the `lms` CLI is available, import the local copy:

```sh
lms import /path/to/local/model.gguf
```

Windows PowerShell uses a quoted Windows path, for example:

```powershell
lms import "C:\models\model.gguf"
```

The model path and identifier are placeholders. A listed model's advertised context and the actual loaded context are separate settings.

Check the API from macOS Terminal:

```sh
curl http://127.0.0.1:1234/v1/models
```

Or Windows PowerShell:

```powershell
Invoke-RestMethod http://127.0.0.1:1234/v1/models
```

**Checkpoint:** The local endpoint returns the expected model listing. This establishes discovery, not yet a successful model completion or tool call.

## 2. Install OpenCode and connect the local model

OpenCode Desktop is available for Windows and macOS. For the CLI, the commands below are for OpenCode v2. [OpenCode installation guide](https://opencode.ai/docs/#desktop)

macOS with Homebrew:

```sh
brew install anomalyco/tap/opencode-v2
```

Windows with Node.js/npm already installed:

```powershell
npm.cmd install --global @opencode/cli
```

You can also download the standalone Windows CLI from the OpenCode installation guide. Open the workshop folder in Desktop or start the CLI there.

```sh
opencode models
opencode
```

OpenCode v2 discovers LM Studio models from the default local server. [OpenCode provider documentation](https://opencode.ai/docs/providers/#runtimes)

Select the local model through `/models`. Ask it to explain the difference between disassembly and decompilation. Check the selected provider and LM Studio's request activity rather than relying on the model's statement about its identity.

**Checkpoint:** OpenCode receives a response from the locally served model. No cloud API key is intended for this route.

## 3. Register REA with OpenCode

Check the Node installation first:

```sh
node --version
npm --version
npx --version
```

The observed REA installer rejected Node 22.22.3 and printed minima of 22.23.4, 24.22.1, and 26.12.1 for those release lines. Magneto succeeded using Homebrew Node 26.13.1. Check the version actually selected by the shell, not merely the version installed elsewhere.

For the Notes example, register REA with OpenCode before configuring a native provider. On macOS:

```sh
npx -y rea-agents@latest setup --client opencode
npx -y rea-agents@latest doctor --client opencode --json
opencode mcp list
```

On Windows, use PowerShell with `npx.cmd` to avoid a blocked PowerShell script wrapper:

```powershell
npx.cmd -y rea-agents@latest setup --client opencode
npx.cmd -y rea-agents@latest doctor --client opencode --json
opencode mcp list
```

Review the setup plan, select OpenCode, and decline Hopper. Fully quit and reopen OpenCode Desktop after registration. The same client registration serves the CLI or Desktop workflow. With Desktop alone, use the REA diagnostic and check the tool call in the app. The model connection to LM Studio is configured separately. [REA client setup](https://rea.tools/get-started/) · [OpenCode MCP configuration](https://opencode.ai/docs/mcp-servers/)

The historical commands request `latest`, so they do not pin a reproducible REA version. Record the resolved package version during preflight along with OpenCode, LM Studio, Ghidra, Java, Node, and the model identifier.

**Checkpoint:** OpenCode lists REA as connected. The next check is an actual tool call.

## 4. Observe an actual tool operation

Start a working directory on macOS:

```sh
mkdir -p ~/rea-demo
cd ~/rea-demo
opencode
```

Or Windows PowerShell:

```powershell
New-Item -ItemType Directory -Force "$HOME\rea-demo"
Set-Location "$HOME\rea-demo"
opencode
```

Use this prompt:

> Call a REA tool and show its result. Identify the JavaScript or Electron analysis capabilities we can use on the Notes sample.

Observe the calls and returned evidence together. Explain how the model selected an operation and how OpenCode returned its result to the conversation.

## 5. Investigate the Notes example

Use the [REA Notes sample archive](https://rea.tools/examples/notes-example.zip) and the [guided investigation](https://rea.tools/first-investigation/). The sample can be supplied on the USB drive and extracted locally. The original macOS download sequence was:

```sh
mkdir -p ~/rea-lab
cd ~/rea-lab
curl -L -o notes-example.zip https://rea.tools/examples/notes-example.zip
unzip notes-example.zip
opencode
```

Windows teams can extract the supplied ZIP with Explorer, then open OpenCode in the extracted workspace. The conversation did not preserve a separate Windows download command.

Give teams the question before the expected answer:

> Use REA to investigate the Notes example in this directory. Determine what happens when the user clicks “Export notes.” Identify the event handler, renderer-to-main-process communication, source of the exported data, output destination, and CSV fields. Cite the relevant files and code locations. Show how the evidence supports the control flow and distinguish inference from observed implementation. Do not modify the application or substitute an online answer for inspecting it.

Follow up:

> What happens if a note title contains a comma, quotation mark, or newline? Establish the behavior from the implementation and, where practical, a small test rather than assuming correct CSV escaping.

This sample is JavaScript/Electron analysis. Completing it does **not** verify Ghidra. The instructor's expected findings and caveats are kept in the [instructor notes](instructor/README.md).

## 6. Add Ghidra and investigate a native executable

Follow the [Windows or macOS Ghidra setup](follow-up.md#add-ghidra-for-native-analysis) if time remains. To check the complete path through OpenCode, inspect the [built-in Windows or macOS executable](follow-up.md#inspect-a-program-already-on-your-computer). This requires a working provider but no separate target download or build.

### Optional instructor exercise

Use the supplied license-checker executable for the team's platform. Windows x64 needs a PE executable; Apple Silicon needs ARM64 Mach-O for local execution; Intel Mac needs x86-64 Mach-O. Do not distribute the instructor source before this activity.

> Use REA with Ghidra to analyze this license-checker executable. Determine how validation works and whether an invalid key can be accepted. Support the explanation with disassembly or decompiled code and demonstrate the behavior through normal input. Do not patch or modify the executable.

The [instructor package](instructor/README.md) contains the deliberately vulnerable C source, expected cases, build command retained from the conversation, and explanation of the correction. It is an optional extension, not a graded submission.

## Troubleshooting and closing discussion

| Symptom | Distinction to check |
|---|---|
| Model endpoint does not respond | Is LM Studio's API server running on the expected address? |
| OpenCode has no local model | Check the loaded model, provider selection, endpoint, and release-specific discovery behavior |
| REA rejects Node | Check the executable actually selected by PATH; Magneto's user-local Node shadowed a newer Homebrew installation |
| PowerShell blocks `npx` | Use the recorded `npx.cmd` wrapper alternative |
| MCP connects but Ghidra fails | Check the full JDK, actual process environment, Ghidra installation, and native decompiler/architecture |
| Prompt exceeds loaded context | Separate initial tool schemas from accumulated history and large analysis output; use bounded requests and preserve evidence outside chat |
| Notes analysis succeeds | This verifies the application-analysis path, not native decompilation |
| Setup consumes the session | Continue with a working team or the Notes path rather than lose all investigation time |

Close by comparing what the agent claimed with what teams could establish from code and execution. Useful discussion includes whether the tools supplied enough evidence, whether a summary lost a key detail, and whether the model recognized uncertainty. No report or submission is required.
