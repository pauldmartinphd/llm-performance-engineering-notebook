# Open WebUI: an isolated terminal, document tools, and file return

[All lab records](README.md) · [Related experiment: 6](../../investigations/06-sharing-galactus.md)

**Record type:** Deployment and functional tests; not an inference-speed benchmark.

**Work:** November 11, 2026, with file-return troubleshooting and completion reported November 15. **System:** Galactus, Project Maya, Open WebUI, and a separate Debian 13 LXC for Open Terminal. [Evidence and source-turn ledger](../raw-logs/2026-11-11-openwebui-tools/README.md).

I added Open Terminal so the models could execute shell commands, use Python, and create files without running those commands in the container that hosts Open WebUI and Maya. The earlier [Open WebUI record](2026-10-29-openwebui-settings-and-next-steps.md) left this deployment pending. This work completed the connection and established shell execution, reported Python and persistence checks, and eventually the correct route for downloading generated files.

## Deployment choice and setup

The November 11 inspection established that Open WebUI and both Maya models share **CT 100**, an unprivileged Proxmox LXC. Open WebUI uses port 8080, DeepSeek port 8081, and GLM-Flash port 8082. The captured container configuration requests 128 cores, 2,097,152 MiB of memory, an 8T root filesystem, GPU device mappings and `/dev/kfd`, and unlimited memlock. Those allocations are limits and device mappings, not measurements of exclusive resource use.

I chose a second LXC instead of the initially proposed Docker VM. Open Terminal was installed directly as a Python package in a virtual environment and run as the non-root `terminal` user. The chosen setup requested eight cores, 32,768 MiB of RAM, and a 64 GB disk. These are the installation choices discussed; a complete final resource configuration was not read back.

| Component | Recorded setting |
|---|---|
| Container | CT 104, hostname `openwebui-terminal` |
| Address and listener | `10.0.0.52:8000` |
| Service | `open-terminal.service` |
| Service user and working directory | `terminal`, `/home/terminal` |
| Executable | `/home/terminal/venv/bin/open-terminal` |
| Launch arguments | `run --host 0.0.0.0 --port 8000` |
| Authentication | `OPEN_TERMINAL_API_KEY` in `/etc/open-terminal.env`; value not retained |
| Restart behavior in supplied unit | `Restart=on-failure`, `RestartSec=5`, enabled for `multi-user.target` |
| Separation | Separate LXC; no GPU passthrough or shared Maya filesystem was requested |

The first Debian 13 setup left nesting disabled and reached a degraded system state. The captured failures were `dev-mqueue.mount`, `run-lock.mount`, and `tmp.mount`. The correction masked `tmp.mount`, enabled `nesting=1`, and rebooted CT 104; I then reported “Running.” This supersedes the earlier recommendation to leave nesting off. The reason for masking `/tmp` was to keep it on disk rather than use a potentially oversized tmpfs; the export contains no separate mount-size measurement.

## Connecting it to a chat

The connection was added under **Admin → Tools → Integrations**, using the Open Terminal URL and API key. An initial URL omitted `:8000`; correcting it to `http://10.0.0.52:8000` was followed by my confirmation that the connection verified.

The working chat procedure was to refresh Open WebUI, start a chat with the model, and select **Open Terminal under System from the control beneath the chat prompt**. Native function calling was the selected mode. The prior assistant corrected its earlier claim that a separate per-model Terminal capability had to be enabled: this setup selected the terminal in the chat. Legacy Code Interpreter remained outside the intended execution path after the earlier blank-response regression.

The distinction between an integration existing and a chat actually using it matters. A model can describe commands or files without having executed them, so I checked the returned tool output rather than treating the answer text as proof.

## Functional tests and failures

| Test | Result | Evidence limit |
|---|---|---|
| Shell identity and OS | Exit status 0; `terminal`, `openwebui-terminal`, Debian GNU/Linux 13.7 (trixie) | Captured tool output establishes the execution user and container userspace |
| Python calculation and file creation | Proposed sum of squares from 1 through 100, expected result `338350`, written under the terminal home | I replied “Confirmed and working”; the numerical output itself was not pasted |
| Persistence after CT 104 restart | File reread after restart was included in that confirmation | Reported pass; no separate post-reboot file transcript |
| Chat execution after outbound firewall changes | `whoami && hostname` returned `terminal` and `openwebui-terminal`, status `done`, exit code 0, `truncated: false` | Captured structured result confirms the permitted request and response path still worked |
| Initial document-tool package install | Failed with `Unable to locate package python3-pptx` | Package-name failure, not a model-tool failure |
| Corrected document-tool installation | I confirmed the installs completed | No full final package inventory or separate Word-to-PDF output retained |
| Presentation creation and download | Initially could not find the generated file in the GUI; resolved November 15 by selecting Open Terminal beneath the chat prompt | Latest user confirmation; no filename or document content retained |

The package correction installed the available Debian document tools and moved `python-pptx` to Python packaging. The discussed toolset included `python-docx`, `openpyxl`, LibreOffice Writer/Calc/Impress, Pandoc, Poppler, Tesseract, and fonts. An initial `pip --user --break-system-packages` suggestion was replaced by a tools virtual environment at `/home/terminal/tools` with `--system-site-packages`. A service override placed its `bin` directory first on `PATH`. The conversation did not retain the proposed `which python3` check, so the exact interpreter selected by every model-issued command remains uncaptured.

## The file-browser confusion and its resolution

On November 15 I reported that Open WebUI had used the terminal to generate a presentation, but I could not see how to download it. The prior assistant interpreted the screenshots as showing the Pyodide filesystem: `/mnt/uploads`, and a home directory containing `pyodide` and `web_user`, rather than the Debian terminal workspace. The screenshot binaries were not supplied with the export, so that identification is retained as the assistant's reading of the images.

The suggested fallback was to find the output in CT 104 and copy it out with `pct pull`. I subsequently found the intended UI route instead: **select Open Terminal beneath the chat prompt to see its working context, then download the presentation there**. This resolves the download issue. No fallback copy is established, and the appearance of a Pyodide browser does not by itself show that I re-enabled the earlier failing Code Interpreter path.

The presentation name and the names and contents of uploaded private documents are deliberately omitted from these notes and evidence excerpts.

## Reverse-engineering tools in the same execution environment

I also wanted the model to use the terminal for binary analysis. Package discovery found candidates for binutils, multiarchitecture GDB, QEMU user emulation, ARM cross-compilers, NASM, ELF utilities, YARA, and archive/filesystem tools. `radare2` had no candidate; `rizin` and `python3-lief` were unavailable under those names. The subsequent plan omitted the unavailable disassemblers and used PyPI for `lief`, `keystone-engine`, `unicorn`, and `pwntools`. Availability checks are not proof that every package was installed or exercised.

Ghidra provides a direct functional result. The first headless attempt failed because `/opt/ghidra/support/analyzeHeadless` did not exist. A later invocation of `ghidra-update` by name also failed; using `/usr/local/sbin/ghidra-update` avoided the command lookup problem. The eventual captured run used **Ghidra 12.2** and **OpenJDK 25.0.5**, imported `/usr/bin/ls`, and reported successful analysis, save, and import. The analysis table reported **7 seconds**, while startup separately reported **2,029 ms**. These are component timings from one smoke test, not total model-task latency or a firmware-analysis benchmark. The log also contained relocation and external-block warnings, so “analysis succeeded” does not mean every external reference was resolved.

The discussion favored a coding-agent harness for sustained projects while retaining Open WebUI for shorter terminal tasks. Hermes and its own terminal backend remained proposals in that conversation; no Hermes deployment or comparative agent-quality test was completed there. A separate [November 12–13 record](2026-11-12-hermes-routing-and-compaction.md) documents the existing Hermes Desktop setup and later Qwen delegation tests. The later [LM Studio setup](2026-11-15-magneto-rea-lm-studio.md) is a separate machine and integration.

## Maintenance and remaining limits

CT 104 and Docling's CT 105 received weekly update timers with `OnCalendar=Sun 04:00`, `RandomizedDelaySec=30min`, and `Persistent=true`. The November 11 timer listing showed upcoming runs on November 15 at 04:23:44 and 04:19:26 EST respectively. This establishes scheduled timers, not that those later runs succeeded. The supplied CT 104 script updates Open Terminal, the tools environment, and Ghidra, retaining three Ghidra versions and restarting Open Terminal; CT 105 updates and restarts Docling.

The unattended-upgrade dry run showed allowed Debian and Debian-Security origins on CTs 100, 104, and 105, pending packages on CT 100, and none on the other two. It does not prove that an upgrade subsequently ran, and the allowed origins were broader than the assistant's description of “security only.” I chose to manage **Maya and Open WebUI application updates manually**. No automatic application update for either is established.

The [network and service record](2026-11-11-openwebui-services-and-access.md) retains the firewall failures, corrections, and access tests. Resource contention with simultaneous Maya generation, complete package versions, a final terminal configuration export, and backup coverage remain unmeasured or uncaptured. No commands from this historical conversation were executed while writing these notes.
