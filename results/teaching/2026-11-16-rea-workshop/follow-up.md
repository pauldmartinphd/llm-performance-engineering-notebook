# Finish the local REA workshop

[Workshop guide](README.md) · [Classroom record](../../lab-notebook/2026-11-16-rea-classroom-demo.md)

If your team is still setting up, first check that OpenCode can run the model in LM Studio and call REA. Once those connections work, you can add Ghidra and use it to examine a program that came with your operating system. The native exercise uses an existing executable and requires no sample download or compilation.

## Finish the model and tool connections

1. [Load the model and start the LM Studio API server](README.md#1-start-lm-studio-and-load-the-model).
2. [Select the local model in OpenCode](README.md#2-install-opencode-and-connect-the-local-model). Send a short prompt and check that the request appears in LM Studio.
3. [Register REA with OpenCode](README.md#3-register-rea-with-opencode) and restart OpenCode Desktop. Check that REA is listed, then [have OpenCode call a REA tool](README.md#4-observe-an-actual-tool-operation). LM Studio supplies inference and OpenCode starts the REA MCP process. The [Notes example](README.md#5-investigate-the-notes-example) is a way to test that tool connection before adding Ghidra.

The class follow-up suggested Qwen3.8-27B at Q4 or higher precision if your machine has enough RAM or VRAM. Allow room for the model and the context you load. The class discussion did not establish a memory cutoff or compare the models on these exercises.

## Add Ghidra for native analysis

Use a full 64-bit JDK 21 or newer and the Ghidra 12.1.4 release archive documented by REA. Extract Ghidra and locate the folder containing `ghidraRun.bat` on Windows or `ghidraRun` on macOS. Run the commands in the same terminal so setup sees the paths that passed diagnostics. See REA's platform instructions for native-decompiler preparation on a fresh macOS installation. [REA setup guide](https://rea.tools/get-started/)

**Windows x64 (PowerShell)**

```powershell
$env:GHIDRA_INSTALL_DIR = "C:\tools\ghidra_12.1.4_PUBLIC"
$env:JAVA_HOME = "C:\tools\jdk-21"
& "$env:JAVA_HOME\bin\java.exe" -version
& "$env:JAVA_HOME\bin\javac.exe" -version
npx.cmd -y rea-agents@latest doctor --provider ghidra --json
```

Replace both example paths with the folders on your computer. REA documents experimental, read-only support for x86 and x64 PE files on fixed local NTFS drives. [REA setup guide](https://rea.tools/get-started/)

**macOS (Terminal)**

```sh
export GHIDRA_INSTALL_DIR="$HOME/Tools/ghidra_12.1.4_PUBLIC"
export JAVA_HOME="$(/usr/libexec/java_home -v 21)"
"$JAVA_HOME/bin/java" -version
"$JAVA_HOME/bin/javac" -version
npx -y rea-agents@latest doctor --provider ghidra --json
```

Replace the Ghidra path with your extracted folder. The command selects JDK 21. If you installed a different supported JDK, select its version or set `JAVA_HOME` to its absolute path. If the doctor reports a missing native decompiler, use the REA instructions for your Mac's architecture before continuing. [REA setup guide](https://rea.tools/get-started/)

After the diagnostic passes, rerun REA setup for OpenCode from that terminal. On macOS use `npx -y rea-agents@latest setup --client opencode`. On Windows use `npx.cmd -y rea-agents@latest setup --client opencode`. Review the plan for the Ghidra settings and restart OpenCode Desktop. The app may be launched with a different environment from the terminal, so check that REA's generated registration carries the installation paths. An actual Ghidra analysis from OpenCode verifies the whole chain. [OpenCode MCP configuration](https://opencode.ai/docs/mcp-servers/#local)

## Inspect a program already on your computer

Work in a folder on your local disk and open that folder in OpenCode. On Windows, choose a fixed NTFS drive if your home folder is on a network drive. Give REA the absolute path of the copied executable. For each explanation, ask for the function address and an instruction or decompiler excerpt that supports it. If symbols are missing or a branch is ambiguous, record the uncertainty.

### Windows x64 — `whoami.exe`

```powershell
$lab = "$HOME\rea-lab"
New-Item -ItemType Directory -Force $lab | Out-Null
Copy-Item "$env:WINDIR\System32\whoami.exe" "$lab\whoami.exe"
Set-Location $lab
```

Use REA with Ghidra to identify the executable format and architecture, then look for the code that handles `/user` and `/groups`. Pick one option and trace it from argument handling to the code that supplies the output. Run `& "$env:WINDIR\System32\whoami.exe" /?` to compare the recovered options with the program's help. The installed utility can also show your own account and group details with `/user` and `/groups` if you want to verify output locally. [Microsoft command reference](https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/whoami)

### macOS — `/bin/echo`

```sh
mkdir -p ~/rea-lab
cp /bin/echo ~/rea-lab/echo
cd ~/rea-lab
```

Use REA with Ghidra to identify the Mach-O architecture that Ghidra opened. Find where the program handles a leading `-n` and trace the branch that controls the final newline. Use the path `/bin/echo` for the comparison since the shell may supply its own `echo`.

```sh
/bin/echo 'Hello, world' | od -An -t x1
/bin/echo -n 'Hello, world' | od -An -t x1
```

Compare the final bytes in the two outputs with the branch Ghidra recovered. A trailing `0a` is a newline.
