# Open WebUI tools: evidence and source-turn ledger

**Discussion:** November 6–15, 2026; most deployment work occurred November 11. **Recorded:** November 15, with the user's subsequent completion and privacy clarifications in the notebook-update chat.

This ledger identifies evidence from the supplied Claude conversation without copying private uploaded-document names or contents. The original export has 726 speaker turns. Turn numbers below count each `## User:` or `## Assistant:` block, beginning with the deployment handoff. The original export remains the source; it is not copied into the repository. Screenshot references in the export do not supply the screenshot binaries, and their contents were not independently inspected during this update.

[Selected, redacted test excerpts](test-excerpts.md) retain the useful outputs. They omit private document text, filenames and upload IDs. The original commands are historical evidence, not instructions to execute them now.

## Records

- [Open Terminal, tools, and file return](../../lab-notebook/2026-11-11-openwebui-terminal.md).
- [Docling extraction, retrieval, and timeout](../../lab-notebook/2026-11-11-to-15-docling-and-retrieval.md).
- [Service startup, isolation, and HTTPS](../../lab-notebook/2026-11-11-openwebui-services-and-access.md).
- [REA and LM Studio on Magneto](../../lab-notebook/2026-11-15-magneto-rea-lm-studio.md).

## Source-turn map

| Turns | Material retained in the notebook | Evidence status |
|---|---|---|
| 1–12 | Earlier handoff, shared CT 100 deployment, host/container resource inspection | Handoff contains prior reports and proposals; turn 11 has actual configuration output |
| 13–56 | CT 104 setup, failed mount units, nesting correction, Python package and systemd service | Failed units captured; recovery and service startup reported by user |
| 57–68 | Maya production paths and systemd startup choice | Supplied launch commands and user decision; no final unit or reboot readback |
| 69–86 | Admin integration, missing port correction, shell result, Python/persistence confirmation | Shell output captured; later general firewall success claim superseded by failed enforcement tests |
| 87–112 | Existing web research, Docling deployment, conversion smoke test, uploaded-file conversion, document-access modes | User reports research already working; conversion logs and Markdown response captured; private content omitted |
| 113–122 | Failed egress controls, nftables implementation, missing `firewall=1`, retest | Direct before/after request statuses and interface output |
| 123–138 | Document/analysis tools, package failure, virtual-environment alternative, agent-harness discussion | Package availability output and failure captured; some install/behavior checks only proposed |
| 139–148 | Initial screenshot interpretation and selected embedding/reranking settings | No screenshots retained; user “Done,” but no complete settings readback |
| 149–158 | Post-firewall terminal execution, laptop denial, CT 105 missing rules file, final access checks | Structured tool result and curl outcomes captured |
| 159–164 | Terminal polling logs, qualitative document answers, installation confirmation, proposed additional tools | Good answers reported; logs do not prove the individual retrieval components ran |
| 165–198 | DNS correction, Docling egress checks, Ghidra failures and successful smoke test, update timers, IPv6 change | Resolver/service outputs, timed headless analysis, timers, dry run, and empty global IPv6 address listings captured |
| 199–216 | API passthrough question and rejected payload-capture plan; Caddy HTTPS | Direct Maya access retained; HTTPS reported working; optional port-8080 block unconfirmed |
| 377–382 | Address-based Open WebUI access and proposed on-demand TLS | No final config or successful remote response captured; unrelated storage passage separated |
| 515–540 | Restricted Tailscale access to Open WebUI and split-DNS discussion | Policy proposals and screenshot interpretations; no final saved-policy or DNS test result |
| 695–696 | Later conversion timeout and proposed 900-second setting | Error image not supplied; historical diagnosis and proposed setting, subsequently resolved by user follow-up |
| 717–722 | Generated presentation download and wrong filesystem view | User-reported problem; screenshot interpretation and workaround, subsequently resolved by user follow-up |
| 723–724 | REA/Hopper/LM Studio setup | Installer output reports three changes; license/demo activation and doctor check still outstanding in supplied record |

The broader Proxmox, router, storage, and home-automation turns are preserved in separate topic transcripts outside the repository. Incidental Open WebUI references in those general-administration exchanges are not promoted to new application tests. Mixed-topic storage passages from turns 378 and 534 are retained with the unrelated storage transcript.

## Completion clarifications from the current chat

The user initially said the fixes had been applied and things appeared to work, then narrowed the statement: **the file converted after the setting change**. This confirms the later Docling conversion outcome; it is not a blanket confirmation of every open proposal. No conversion duration or environment readback accompanied it.

The user separately confirmed how the presentation download was resolved: **selecting Open Terminal in the UI beneath the chat prompt exposed its working context**. The presentation could then be downloaded. This supersedes the unresolved file-return status at the end of the supplied export.

The user specified that the uploaded documents are private and that neither their filenames nor the presentation name should appear in the notes. The repository therefore contains only curated test excerpts and generic descriptions of those documents. No original document content, screenshot binary, generated presentation, API key, or full conversation export is copied here.

No new inference, conversion, firewall, service, or agent-integration test was run while preparing this documentation. External documentation claims inside the historical conversation were not revalidated as current recommendations.

**Source fingerprint:** SHA-256 `ab65b679f5887a4eb15670dd647d0c223a96bca7500f0ae4494a63df1b56801b`. The supplied export header reports November 15, 2026, 22:34:31 as its export time. No private source filename is needed to identify this record.
