# Instructor notes: behavior reconstruction and a native validation flaw

[Workshop guide](../README.md) · [Notebook record](../../../lab-notebook/2026-11-16-rea-classroom-demo.md)

The final workshop is ungraded. These notes preserve expected findings and the optional challenge solution for the instructor; the earlier proposal for student reports and formal deliverables was superseded. Students should receive only the exercise materials appropriate to their stage.

## Notes example: expected findings

The source conversation's guide-derived expectation was that the Export notes action sends `notes:export` IPC, and the main process writes `notes.csv` in the user's Downloads directory with `id` and `title` columns. No local sample trace was supplied in the export. Confirm the actual archive's behavior before treating these expectations as an answer key, and let teams cite its files and lines rather than being given a fixed line number from a potentially different version.

Ask where the data originates, how the event crosses the renderer/main boundary, and how the output path is selected. Commas, quotes, and newlines in titles provide a follow-up correctness investigation. The conversation raised that question but did not supply a result or establish a CSV vulnerability.

## Native exercise: License Checker

The proposed fictional application is **Acme Software License Manager v1.0**. It checks a supplied key before announcing that premium features are enabled. The [C source](license_checker.c) is preserved from the conversation; it is deliberately vulnerable and self-contained.

The intended lesson is the meaning of the comparison length, not merely finding the hardcoded string. The key in this synthetic exercise is `LANTERN-ORBIT-731`.

```c
size_t n = strlen(candidate);
return strncmp(candidate, expected, n) == 0;
```

A short candidate controls how many characters are compared. `L` matches the first character, so the comparison returns equality without checking the rest of the expected key. An empty argument supplies a comparison length of zero and also returns equality. This is a logic flaw demonstrated through ordinary input; the exercise does not require memory corruption or modifying the executable.

### Build command retained from the conversation

On an Apple Silicon Mac, from this directory:

```sh
clang -arch arm64 -O1 -g0 -o license_checker license_checker.c
strip -x license_checker
```

The intended output is an ARM64 Mach-O with no debug information and local symbols stripped. Imported function names may remain useful. Optimizer decisions can inline validation, so students should not be promised a separately named `validate_license` function in the binary.

Prepare Windows x64 PE and Intel Mac x86-64 Mach-O versions separately if those teams will execute the challenge. The source conversation did not contain those platform build commands or binaries, and this notebook update does not supply tested cross-platform builds. REA/Ghidra support for a format is also distinct from the host's ability to execute it.

### Cases to verify before class

```sh
./license_checker WRONG
./license_checker L
./license_checker LANTERN-ORBIT-731
./license_checker ""
```

| Input | Expected vulnerable behavior | Expected exit status |
|---|---|---:|
| `WRONG` | Invalid license | 1 |
| `L` | Accepted despite being incomplete | 0 |
| `LANTERN-ORBIT-731` | Accepted | 0 |
| Empty argument | Accepted despite being empty | 0 |
| No argument | Usage message | 2 |

The original conversation supplied the first four expected behaviors, not execution output. The no-argument case and exit statuses are directly derived from the retained source. No completed student run or model-directed decompilation is established by this table.

### Suggested investigation sequence

1. Identify the format, architecture, entry point, strings, and imported functions.
2. Trace the branch that prints acceptance or rejection.
3. Inspect the comparison and trace the origin of its length argument.
4. Predict a nonmatching full key, matching prefix, and empty-input result.
5. Run the program with those inputs and compare the results with the prediction.
6. Explain the correction and the remaining weakness of embedding a reusable secret in a distributed program.

The student prompt in the workshop guide intentionally does not reveal the flaw. If a team is stuck, ask it to identify the arguments to the comparison rather than ask the model for the answer.

### Correction and further questions

For this exercise's null-terminated command-line strings, the proposed correction is:

```c
return strcmp(candidate, expected) == 0;
```

That compares the complete strings and rejects a prefix or empty argument. It does not make a hardcoded client-side secret a secure real-world licensing system. A useful follow-up is to distinguish this local fix from a redesign of the licensing mechanism.

The initial native-only plan budgeted 20–30 minutes: identify the executable and imports, locate validation, demonstrate the bypass, and discuss the cause and correction. In the final 75-minute workshop this is an extension after setup and the Notes investigation, so it may not fit every team. An integer-truncation or signedness example was suggested as a later, more advanced exercise, but no such program was designed or tested in the source.
