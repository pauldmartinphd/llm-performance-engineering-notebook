# December terminal and benchmark excerpts

These selections come from output pasted into the December conversations. I omitted unrelated commands, system identifiers, network details, configuration files and repeated progress messages. I normalized spacing and removed Markdown escapes on the case headings. The selections preserve the printed units and the order within each test. The dates below refer to the work. The conversations were exported on December 25, 2026.

## DeepSeek 1214 pack and calibration

[December 15–16 entry](../../../Lab%20Log/2026-12-16-deepseek-1214.md) · *Move Test Configurations!*

The pack inspection preceded setup of the separate drafter. The layout warning comes from startup during calibration.

```text
DRY RUN UD-Q8_K_XL: 47284 tensors in 9 files (BF16 16.36 GB, F32 0.47 GB, MXFP4 288.78 GB, MXFP8 202.76 GB); Engram layers [1, 14] from DeepSeek-V4.1-Flash-1214-UD-Q8_K_XL-00008-of-00009.gguf; drafter none; vision none; model_name DeepSeek-V4.1-Flash-1214
file 7 DeepSeek-V4.1-Flash-1214-UD-Q8_K_XL-00008-of-00009.gguf: 2 tensors, 202.76 GB (MXFP8)

ds4: WARNING - --tp 2: the experts' 256-value blocks split n_ff 2304 no other way (MAYA_DS4_TP_GGUF_UNEVEN=1: whole blocks, as even as they go) (MAYA_DS4_TP_ERROR=1: make this an error)
ds4: tensor parallel 2 -> 1: the experts' 256-value blocks split n_ff 2304 no other way (each GPU its own layers)

ds4: Engram RAM ONLY: 2 complete tables (Q6_K/Q5_K/IQ4_NL/FP8), 202.758 GB locked; reads use memcpy
ds4: the experts VRAM leaves over (~220.4 GB) are read in place from the model's files (copied into RAM after the GPUs' share when the RAM holds them all; --mmap-experts on keeps them in place) (1920.0 GB of RAM free to keep them: the most-routed 220.4 GB read ahead; prompts in chunks of 32768)
ds4: strict RAM: all 11788 CPU experts selected, no disk fallback

[1/2] without drafting: loaded in 802 s; warming up - one short answer (not counted) ...
[1/2] without drafting: chat: 15.0 tokens/s (384 tokens)
[1/2] without drafting: code: 15.3 tokens/s (384 tokens)
[1/2] without drafting: tool calls: 15.1 tokens/s (384 tokens)
[1/2] without drafting: 15.2 tokens/s combined (chat, code and tool calls alike), 54% of the drafts accepted
[2/2] DSpark: loaded in 208 s; warming up - one short answer (not counted) ...
[2/2] DSpark: chat: 18.7 tokens/s (384 tokens)
[2/2] DSpark: code: 27.1 tokens/s (384 tokens)
[2/2] DSpark: tool calls: 30.0 tokens/s (384 tokens)
[2/2] DSpark: 24.2 tokens/s combined (chat, code and tool calls alike), 77% of the drafts accepted
[ok] speed calibration: the DSpark drafter is faster on this PC - 24.2 against 15.2 tokens/s (+60%, chat, code and tool calls combined): Maya drafts with it
(each kind with the drafter against without: chat 18.7 against 15.0, code 27.1 against 15.3, tool calls 30.0 against 15.1 tokens/s)
```

## Six benchmark cases

[CSV of the six summaries](../../Data%20Tables/maya-deepseek-1214.csv). The opening result line repeats the last case. The outer timing table and Maya's internal wall times use different boundaries.

```text
openwebui | 4x AMD RADEON PRO V620 Azure | amdgpu | deepseek-v4.1-flash DeepSeek-V4.1-Flash-1214 | 1024K DSpark on, 87% of drafts accepted | f8cbd3e0+changes | v1.2.19 | decode 24.8 (23.9-33.5) | prompt 2K 143 / 8K 169 | 2026-12-16
case    wall_seconds    exit_status
baseline        587     0
tp2     489     0
adaptive        584     0
cpu32   471     0
cpu48   578     0
baseline-end    575     0
===== baseline =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 90% of drafts accepted
decode (writing the answer): median 27.2 (22.6-34.2) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 144 (143-146) tokens/s
prompt reading: 8K tokens, median 169 (169-170) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 322 s, warm-up 18 s, decode 30 s, prompts 188 s, stop 27 s (total 584 s); all 587 s
===== tp2 =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 88% of drafts accepted
decode (writing the answer): median 31.3 (26.3-38.8) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 215 (214-217) tokens/s
prompt reading: 8K tokens, median 353 (353-354) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 323 s, warm-up 12 s, decode 26 s, prompts 98 s, stop 27 s (total 485 s); all 488 s
===== adaptive =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 80% of drafts accepted
decode (writing the answer): median 25.0 (23.2-34.1) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 143 (143-145) tokens/s
prompt reading: 8K tokens, median 170 (170-170) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 320 s, warm-up 17 s, decode 30 s, prompts 187 s, stop 27 s (total 581 s); all 584 s
===== cpu32 =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 90% of drafts accepted
decode (writing the answer): median 24.4 (21.4-32.6) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 143 (143-145) tokens/s
prompt reading: 8K tokens, median 169 (169-169) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 204 s, warm-up 16 s, decode 32 s, prompts 188 s, stop 27 s (total 467 s); all 470 s
===== cpu48 =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 89% of drafts accepted
decode (writing the answer): median 25.5 (22.1-33.6) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 143 (142-145) tokens/s
prompt reading: 8K tokens, median 169 (169-170) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 313 s, warm-up 16 s, decode 31 s, prompts 188 s, stop 27 s (total 575 s); all 578 s
===== baseline-end =====
setup: config.json, context 1048576, GPUs [0, 1, 2, 3], drafting: DSpark on, 87% of drafts accepted
decode (writing the answer): median 24.8 (23.9-33.5) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 143 (142-145) tokens/s
prompt reading: 8K tokens, median 169 (169-169) tokens/s
layout: GPUs: dev0,dev1,dev2,dev3 | engine: engine_kind=ds4 | drafting: DSpark on (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 310 s, warm-up 16 s, decode 30 s, prompts 188 s, stop 27 s (total 571 s); all 574 s
```

The subsequent suite stopped before running a case.

```text
THP test refused: defrag mode is not defer/never (always defer [defer+madvise] madvise never). No services stopped.
```

## Gufo and Hermes on SilverSurfer

[December 19–21 entry](../../../Lab%20Log/2026-12-21-gufo-nano.md) · *Update Gufo and Qwen!*

The Q8 container log includes both starts. The second followed the download of both weight shards. The version check used the image selected for inspection.

```text
Error loading model '/models/UD-Q8_K_XL/NemoChonk-Nano-95B-A7B-Preview-UD-Q8_K_XL-00001-of-00002.gguf': Failed to open GGUF: Failed to open or map file: /models/UD-Q8_K_XL/NemoChonk-Nano-95B-A7B-Preview-UD-Q8_K_XL-00001-of-00002.gguf: cannot open: No such file or directory
Error loading model '/models/UD-Q8_K_XL/NemoChonk-Nano-95B-A7B-Preview-UD-Q8_K_XL-00001-of-00002.gguf': No text provider found for model architecture

gufo version 0.44.0 (6162ae2)
Extension API: 0.3.122
nemochonk_nano 0.1.0 (src/models/nemochonk_nano)
provider nemochonk-nano: available

2026-12-21 15:20:32 [INFO] [loader] event=load_started kind=text artifact=/models/UD-Q4_K_XL/NemoChonk-Nano-95B-A7B-Preview-UD-Q4_K_XL-00001-of-00002.gguf rss_mib=140 host_available_mib=112755
2026-12-21 15:20:47 [INFO] [cache] schema=component-cache-v1 event=configured sessions=1 snapshot_entries=128 capacity_bytes=28331094016 staging_capacity_bytes=0 automatic_bytes=34254385152 max_bytes=52211802112 disk_capacity_bytes=0 disk_metadata_allowance_bytes=0 slot_pinned_bytes=0 owned_manifest_bytes=0 ram_cache=on disk_backing_bytes=0 borrowable_bytes=11999903744 own_grant_bytes=22254481408
2026-12-21 15:20:47 [INFO] [loader] event=load_completed kind=text elapsed_ms=14404 monotonic_us=181806420775 model=nemochonk-nano-95b-a7b-q4 sessions=1 context_tokens=1048576 speculative=mtp draft_limit=7 disk_cache=off rss_mib=3619 host_available_mib=49789 gpu_device_used_mib=73798 gpu_device_total_mib=131072 state_reserved_mib=11520 state_mapped_mib=0 state_pooled_mib=2272 state_outstanding_mib=9248
2026-12-21 15:20:47 [INFO] [server] event=listening monotonic_us=181806422761 address=http://0.0.0.0:8080 max_connections=16 max_body_bytes=134217728
```

The interactive session showed the reasoning setting and the model in the refreshed picker.

```text
Discovered Gufo model: nemochonk-nano-95b-a7b-q4
Principal model: nemochonk-nano-95b-a7b-q4
⚠ 'agent.reasoning_effort' is not a recognized config key — Hermes may not read it; the value printed above comes from your config file.

Reasoning effort:  high
│ ❯ nemochonk-nano-95b-a7b-q4                       │
```

## Delegation on the Mac

[December 10 entry](../../../Lab%20Log/2026-12-10-hermes-delegation.md) · *Local Agentic Framework Configuration*

This is the task result as quoted in the Hermes report. The underlying request trace was unavailable.

```text
status: completed
model: Qwen4-35B-A3B-oQ8e-mtp
api_calls: 2, duration: 19.58s, tokens: 5699 in / 753 out
tool_trace: [terminal, ok]
```

## Galactus model storage

[December 21–22 entry](../../../Lab%20Log/2026-12-22-galactus-model-storage.md) · *Proxmox Model Storage Migration*

The two ownership listings show the container view followed by the host view before the move.

```text
rootfs: galactus-datastore:subvol-100-disk-0,size=8T
unprivileged: 1
144K    /models/.cache
28G     /models/MedGemma-2-26B-A4B
30G     /models/Qwen3.8-27B
59G     /models/Qwen4-35B-A3B
67G     /models/Qwen3.6-27B-MTP
178G    /models/Qwen3.8-Flash-Next
188G    /models/GLM-5.3-Flash
476G    /models/DeepSeek-V4.1-Flash-1214
499G    /models/GLM-5.3
2.3T    /models/Kimi-K3
3.7T    /models
drwxr-xr-x 12 0 0 12 Dec 16 07:07 /models
drwxr-xr-x 12 100000 100000 12 Dec 16 07:07 /galactus-datastore/subvol-100-disk-0/models

Copying /galactus-datastore/subvol-100-disk-0/models/ to /galactus-datastore/models/files/ with host IDs. Open WebUI stays online.
4,058,473,495,525 100%  412.28MB/s    2:36:27 (xfr#271, to-chk=0/339)
Number of files: 339 (reg: 271, dir: 68)
Number of regular files transferred: 271
Total transferred file size: 4,058,473,495,525 bytes
Reading both trees for a full checksum comparison. This can take hours.
STAGED AND VERIFIED. Keep writers paused. Use switch when ready to restart CT 100.
TARGET  SOURCE                            FSTYPE OPTIONS
/models galactus-datastore/models[/files] zfs    rw,noatime,xattr,posixacl,casesensitive
Mount and IDs verified.

CT 100: updated volume size of 'galactus-datastore:subvol-100-disk-0' in config.
rootfs: galactus-datastore:subvol-100-disk-0,size=64G
Filesystem                            Size  Used Avail Use% Mounted on
galactus-datastore/subvol-100-disk-0   64G   25G   40G  39% /
galactus-datastore/models              40T  3.7T   36T  10% /models
```
