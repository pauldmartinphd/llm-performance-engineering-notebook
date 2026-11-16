# A 75-minute team demonstration of local AI-assisted reverse engineering

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Classroom design, exercise artifacts, and preparation decisions; classroom completion not reported.

**Preparation:** November 15–16, 2026. [Evidence ledger](../raw-logs/2026-11-16-rea-class/README.md). [Workshop instructions](../teaching/2026-11-16-rea-workshop/README.md) · [Instructor exercise and source](../teaching/2026-11-16-rea-workshop/instructor/README.md).

I wanted an engaging demonstration near the end of the semester in which students could assemble a local model, an agent harness, and reverse-engineering tools, then watch them investigate unfamiliar software. The final format was ungraded, with no submission or formal deliverable. Students would work in teams around the strongest available Windows and Mac computers while I demonstrated the sequence.

## Decisions and changes to the plan

The initial idea was a native vulnerability exercise using the Hopper installation already present on Magneto. I later specified **Ghidra, with no Hopper in the classroom installation**. I also selected the official REA Notes example as the common investigation and requested instructions for both Windows and macOS. These choices supersede the earlier Hopper-based assignment and its proposed report requirements.

The intended sequence was LM Studio, OpenCode connected to LM Studio, REA connected to OpenCode, and an investigation driven through REA. Ghidra and a full Java JDK were added as the native-analysis prerequisites. The architecture separates inference, agent orchestration, MCP tools, and the native analysis engine rather than presenting them as one application.

The official Notes example was described as a small Electron/JavaScript application. Tracing its export operation tests REA's application-analysis path, but does not establish that Ghidra works. The native license checker remains a distinct optional exercise that makes the Ghidra connection relevant. The [workshop guide](../teaching/2026-11-16-rea-workshop/README.md) preserves that distinction.

## Time and hardware constraints

The class period is **1.25 hours, or 75 minutes**. The earlier estimate for a complete from-scratch setup and investigation was 55–105 minutes, not a measured classroom duration. Forming teams around capable machines reduces the number of installations and avoids requiring every laptop to run the model. It does not remove Java, Node, or native-decompiler compatibility problems.

| Time | Planned activity |
|---|---|
| 0–5 minutes | Form teams around capable computers and explain the architecture |
| 5–15 minutes | Start LM Studio and import/load the model |
| 15–25 minutes | Connect OpenCode to the local model |
| 25–40 minutes | Prepare Ghidra and register REA |
| 40–45 minutes | Verify the API, MCP connection, and an actual REA operation |
| 45–65 minutes | Investigate the Notes sample; native extension where ready |
| 65–75 minutes | Compare findings and discuss evidence and model limitations |

This is a planning budget, not an assurance that every installation fits. The proposed fallback was to let teams with native-provider problems continue with the JavaScript example, and to join working teams if setup was still consuming the investigation period. Faster teams could proceed once their checkpoints passed instead of waiting for every machine.

I proposed putting the model download on a thumb drive. The discussion expanded this into a preparation kit containing a GGUF model, Windows and Mac LM Studio installers, the Ghidra release archive, architecture-appropriate JDK installers, and the Notes sample. Copying the model to local storage before inference avoids making the USB drive part of the running workload. An exFAT drive and a smaller fallback model were suggested. No exact model, quantization, file size, RAM requirement, or successful import was recorded.

The record was prepared across November 15–16. One assistant reply incorrectly introduced November 17 as the class date; I do not treat that as a scheduling decision or evidence of when the demonstration occurred.

## Two exercises with different evidence

**Notes application.** Students trace the Export notes action through the UI, IPC, and file-writing code. The conversation's expected answer was the `notes:export` message, a `notes.csv` file in Downloads, and `id`/`title` columns. Those are historical guide-derived expectations; no local sample inspection or student result was supplied. The exercise asks teams to establish the path from actual code and investigate comma, quotation-mark, and newline handling rather than trust the model's description.

**Native license checker.** The supplied C program compares a candidate key against a fixed string using `strncmp`, but takes the comparison length from the candidate. A matching short prefix therefore passes; an empty argument requests a zero-length comparison and also passes. The exercise asks students to recover that logic from a compiled binary, demonstrate the result through normal input, and explain a fix without patching the executable. Finding the embedded string alone is not the central lesson. Full-string comparison fixes the prefix bug but does not make a hardcoded client-side license design secure.

The source, expected cases, Mac compilation command, suggested prompts, and instructor explanation are preserved with the exercise. Windows x64 PE, Apple Silicon ARM64 Mach-O, and Intel Mac x86-64 Mach-O artifacts need separate preparation; the export supplied only the Apple Silicon build command. No compiled classroom binaries or successful REA/Ghidra decompilation were supplied.

## What the demonstration is intended to teach

The shared objective is to distinguish an agent's plausible answer from a conclusion supported by tool output and reproducible behavior. Teams can compare how the model chose tools, whether it cited the relevant code, and where it inferred more than the evidence established. No graded report is required.

The conversation documents preparation and choices, not the outcome of the class. Open questions include the model to distribute, working provider configurations on representative Windows and Mac machines, actual setup time, and whether the native extension fits the period. The [context investigation](2026-11-15-rea-context-and-opencode.md) supplies another practical question: how much analysis the selected model can handle before tool output and history exhaust its loaded context.
