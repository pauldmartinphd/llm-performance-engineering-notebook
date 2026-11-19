# A 75-minute team demonstration of local AI-assisted reverse engineering

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Classroom design, partial setup report, and follow-up exercises.

**Preparation:** November 15–16, 2026. **Follow-up:** November 18–19, 2026. [Evidence ledger](../raw-logs/2026-11-16-rea-class/README.md) · [Workshop instructions](../teaching/2026-11-16-rea-workshop/README.md) · [Student follow-up](../teaching/2026-11-16-rea-workshop/follow-up.md) · [Instructor exercise and source](../teaching/2026-11-16-rea-workshop/instructor/README.md).

I wanted an engaging demonstration near the end of the semester in which students could assemble a local model, an agent harness, and reverse-engineering tools, then watch them investigate unfamiliar software. The final format was ungraded, with no submission or formal deliverable. Students would work in teams around the strongest available Windows and Mac computers while I demonstrated the sequence.

## Decisions and changes to the plan

The initial idea was a native vulnerability exercise using the Hopper installation already present on Magneto. I later specified **Ghidra, with no Hopper in the classroom installation**. I also selected the official REA Notes example as the common investigation and requested instructions for both Windows and macOS. These choices supersede the earlier Hopper-based assignment and its proposed report requirements.

The intended sequence was LM Studio, OpenCode connected to LM Studio, REA connected to OpenCode, and an investigation driven through REA. The first schedule placed Java and Ghidra before the investigation. Later on November 16, I asked whether we could move Ghidra to the end. The Notes example uses REA's JavaScript analysis, so getting the model and MCP connections working is enough to start that investigation. This leaves Java, Ghidra, and native-decompiler setup until teams have something they can investigate.

Hopper was still an option for my Mac. Its absence on Windows concerns where the provider can run. The platform of the executable being inspected is a separate question. Ghidra gave us a common provider to discuss, with experimental Windows x64 support and different native-decompiler requirements on Mac. [REA provider support](https://rea.tools/get-started/) · [Hopper FAQ](https://www.hopperapp.com/faq.html)

## Time and hardware constraints

The class period is **1.25 hours, or 75 minutes**. The earlier estimate for a complete from-scratch setup and investigation was 55–105 minutes, not a measured classroom duration. Forming teams around capable machines reduces the number of installations and avoids requiring every laptop to run the model. It does not remove Java, Node, or native-decompiler compatibility problems.

| Time | Planned activity |
|---|---|
| 0–5 minutes | Form teams around capable computers and explain the architecture |
| 5–15 minutes | Start LM Studio and import/load the model |
| 15–25 minutes | Connect OpenCode to the local model |
| 25–35 minutes | Register REA with OpenCode |
| 35–40 minutes | Verify an actual REA operation |
| 40–60 minutes | Investigate the Notes sample |
| 60–75 minutes | Compare findings, continue the investigation, or add Ghidra |

This was the revised planning budget. Faster teams could proceed after their checkpoints passed, and teams still blocked near minute 40 could join a working team. Setup time by team was not recorded.

I proposed putting the model download on a thumb drive. The discussion expanded this into a preparation kit containing a GGUF model, Windows and Mac LM Studio installers, the Ghidra release archive, architecture-appropriate JDK installers, and the Notes sample. Copying the model to local storage before inference avoids making the USB drive part of the running workload. An exFAT drive and a smaller fallback model were suggested. No exact model, quantization, file size, RAM requirement, or successful import was recorded.

The record was prepared across November 15–16. One assistant reply incorrectly introduced November 17 as the class date; I do not treat that as a scheduling decision or evidence of when the demonstration occurred.

## Two exercises with different evidence

**Notes application.** Students trace the Export notes action through the UI, IPC, and file-writing code. The conversation's expected answer was the `notes:export` message, a `notes.csv` file in Downloads, and `id`/`title` columns. Those are historical guide-derived expectations; no local sample inspection or student result was supplied. The exercise asks teams to establish the path from actual code and investigate comma, quotation-mark, and newline handling rather than trust the model's description.

**Native license checker.** The supplied C program compares a candidate key against a fixed string using `strncmp`, but takes the comparison length from the candidate. A matching short prefix therefore passes; an empty argument requests a zero-length comparison and also passes. The exercise asks students to recover that logic from a compiled binary, demonstrate the result through normal input, and explain a fix without patching the executable. Finding the embedded string alone is not the central lesson. Full-string comparison fixes the prefix bug but does not make a hardcoded client-side license design secure.

The source, expected cases, Mac compilation command, suggested prompts, and instructor explanation are preserved with the exercise. Windows x64 PE, Apple Silicon ARM64 Mach-O, and Intel Mac x86-64 Mach-O artifacts need separate preparation; the export supplied only the Apple Silicon build command. No compiled classroom binaries or successful REA/Ghidra decompilation were supplied.

## Student follow-up

On November 18, I asked for a writeup for students who had not finished setup. The request gives no indication of which connections those teams reached. A student can get a model response and run REA's JavaScript tools while the native provider is still unavailable, so the follow-up checks each stage, from the LM Studio request through an OpenCode tool call and the Ghidra diagnostic. [Student follow-up](../teaching/2026-11-16-rea-workshop/follow-up.md)

For students who finish installing Ghidra, we chose executables that already come with the operating system. On Windows, students can use `whoami.exe` to trace a documented option and compare the result with the utility's help. On macOS, they can use `/bin/echo` to find the code that suppresses the newline for `-n` and check the output byte by byte. This removes the need to distribute or compile a target binary. The setup for the native provider still depends on the platform, and the source contains no completed student analysis of either executable.

The November 19 announcement draft suggested Qwen3.8-27B at Q4 or better for students with enough RAM or VRAM and mentioned a later class demonstration of practical uses. It gives neither the original classroom model nor a comparative measurement. The export preserves the draft and gives no posting or later demonstration result.
