# Local AI-assisted reverse engineering: team workshop

[Notebook record](../../lab-notebook/2026-11-16-rea-classroom-demo.md) · [Instructor notes and native exercise](instructor/README.md)

**Format:** 75-minute instructor-led demonstration; Windows and macOS; one capable computer per team. No grading, submission, or formal deliverable.

**Status:** This guide consolidates the November 15–16 planning conversation. The commands and version references below preserve that plan; they are not a newly validated installation recipe. The conversation did not supply an exact model, successful OpenCode/REA diagnostic, or classroom result. Check the selected releases on representative machines before using the guide again.

The goal is to see how a local model can direct a real software investigation and then check its conclusions against evidence. OpenCode runs the agent loop, LM Studio serves the model, REA provides MCP analysis tools, and Ghidra performs native analysis when required. OpenCode connects separately to LM Studio and REA. **Do not install Hopper for this workshop.**

## Preparation and room organization

Form teams around the most capable Windows and Mac computers. Three or four people per machine was the proposed arrangement: one operates, others diagnose setup issues, interpret output, and suggest questions. Rotate the operator when the investigation begins. Demonstrate each checkpoint, but allow teams that have passed it to advance.

Prepare a USB drive with:

- A tool-capable GGUF model that fits the team machines; optionally a smaller fallback.
- LM Studio installers for the required platforms.
- The selected Ghidra release ZIP and full JDK installers for Windows x64, macOS ARM64, and Intel Mac where needed.
- The REA Notes sample ZIP.
- Optional native license-checker binaries built for each platform.

The proposed drive format was exFAT to accommodate both operating systems and model files larger than 4 GB. Copy model files to local storage before loading them. A Windows example in the source imported from a USB drive letter; the sequence here instead copies first, consistent with the stated preparation plan. Node, OpenCode, and REA installation may still need network access, so the USB kit is not a demonstrated fully offline installer.

| Minutes | Activity |
|---|---|
| 0–5 | Teams and architecture |
| 5–15 | LM Studio and model |
| 15–25 | OpenCode connection |
| 25–40 | Ghidra and REA setup |
| 40–45 | Verify tool calls |
| 45–65 | Sample investigation |
| 65–75 | Compare findings |

Ghidra is part of the intended setup, but a blocked native provider need not stop the JavaScript investigation. If setup is still consuming the activity around minute 40, join a working team or continue with the Notes sample where the MCP connection works. This fallback protects time for investigation rather than grading installation success.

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

The conversation gave these release-specific installation commands. Refer to the [OpenCode installation guide](https://opencode.ai/docs/) if the chosen release differs.

macOS with Homebrew:

```sh
brew install anomalyco/tap/opencode-v2
```

Windows with Node.js/npm already installed:

```powershell
npm install --global @opencode/cli
```

A standalone Windows binary was also discussed as an alternative. The package names above were not verified by an installation in the source conversation.

On either platform:

```sh
opencode models
opencode
```

The proposed connection used LM Studio discovery at the default endpoint. Select the local model through `/models`. Ask it to explain the difference between disassembly and decompilation. Check the selected provider and LM Studio's request activity rather than relying on the model's statement about its identity.

**Checkpoint:** OpenCode receives a response from the locally served model. No cloud API key is intended for this route.

## 3. Prepare Java and Ghidra

Use the [Ghidra releases](https://github.com/NationalSecurityAgency/ghidra/releases) and a full [Java JDK](https://adoptium.net/). The conversation referenced Ghidra 12.1.4 and a compatible 64-bit JDK, with JDK 21 discussed as a reference. Treat that as the historical plan, not a guarantee that every newer Ghidra/REA combination accepts the same Java release. Verify both `java` and `javac`.

Windows PowerShell:

```powershell
java -version
javac -version
$env:GHIDRA_INSTALL_DIR = "C:\tools\ghidra_12.1.4_PUBLIC"
$env:JAVA_HOME = "C:\path\to\jdk"
$env:REA_ANALYSIS_PROVIDER = "ghidra"
```

macOS Terminal:

```sh
java -version
javac -version
/usr/libexec/java_home
export JAVA_HOME=$(/usr/libexec/java_home)
export GHIDRA_INSTALL_DIR="$HOME/Tools/ghidra_12.1.4_PUBLIC"
export REA_ANALYSIS_PROVIDER="ghidra"
```

Replace the paths with the installations on that machine. The Ghidra directory is the extracted installation, not its ZIP. If multiple JDKs are installed, verify that the chosen `JAVA_HOME`, `java`, and `javac` identify a compatible installation rather than assuming the default selector chose it.

The conversation's documentation review described Windows x64 support as experimental/read-only, limited to supported x86/x64 PE files on fixed local NTFS drives. It also described a possible native-decompiler build requirement on macOS, especially Apple Silicon. These restrictions were not tested on class machines. Pretest a representative Windows and Mac installation; do not make a live native build the critical path for the whole room.

## 4. Register REA with OpenCode

Check the Node installation first:

```sh
node --version
npm --version
npx --version
```

The observed REA installer rejected Node 22.22.3 and printed minima of 22.23.4, 24.22.1, and 26.12.1 for those release lines. Magneto succeeded using Homebrew Node 26.13.1. Check the version actually selected by the shell, not merely the version installed elsewhere.

With the Ghidra environment set in the same terminal, the planned macOS commands were:

```sh
npx -y rea-agents@latest setup --client opencode
npx -y rea-agents@latest doctor --client opencode --json
npx -y rea-agents@latest doctor --provider ghidra --json
opencode mcp list
```

The platform-selector widget in the export did not retain the final Windows command block. The following is a consolidation of those same commands with the conversation's explicit `npx.cmd` workaround for a blocked PowerShell wrapper:

```powershell
npx.cmd -y rea-agents@latest setup --client opencode
npx.cmd -y rea-agents@latest doctor --client opencode --json
npx.cmd -y rea-agents@latest doctor --provider ghidra --json
opencode mcp list
```

Review the setup plan, select OpenCode, preserve unrelated configuration, and decline Hopper. Confirm that the generated MCP process has the Ghidra/JDK environment it needs; environment variables in a terminal do not automatically establish what a separately launched GUI process receives. Restart OpenCode after registration.

The historical commands request `latest`, so they do not pin a reproducible REA version. Record the resolved package version during preflight along with OpenCode, LM Studio, Ghidra, Java, Node, and the model identifier.

**Checkpoint:** REA is connected, and Ghidra diagnostics either succeed or identify a specific unresolved native-provider problem. A connected MCP server alone is not a native analysis result.

## 5. Observe an actual tool operation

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

> Check that Reverse Engineer Anything is connected. Identify the available analysis capabilities and whether Ghidra is configured for native binary analysis. Use actual MCP operations or configuration diagnostics to support the answer; do not assume that an advertised tool is functional.

Observe the calls and returned evidence together. Explain how the model selected an operation and how OpenCode returned its result to the conversation.

## 6. Investigate the Notes example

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

## 7. Optional native investigation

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
