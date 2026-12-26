# Maya v1.1.93 full GLM-5.3 benchmark excerpts

Selected terminal output pasted into the December 3–4 retest conversation, exported December 5. The excerpts normalize whitespace and Markdown export formatting, and omit unrelated shell output. Batch K appears twice in the export with identical timings and the same printed timestamp. The short CSV counts it once. Batch A has a partial capture. Its context comes from the inherited baseline arguments. The long CSV adds the configured context from Batch K.

## Placement and allocation diagnostics

### Automatic split and watchdog

```text
glm prefill: CUDA2 chunks of 1 tokens (the split's smallest)
glm prefill: CUDA3 chunks of 1 tokens (the split's smallest)
glm split: layers [0, 1) on CUDA0, [1, 2) on CUDA1, [2, 42) on CUDA2, [42, 78) on CUDA3 (one 64 KB host hop per boundary per token)
INFO context=1048576 kv=int8 kv_resident=32768 expert_slots=1177 expert_cache_mib=25746 engine_kind=glm-fast experts=19200 vram_slots=1177 vram_gb=25.1 ram_slots=20128 ram_gb=430.0 mtp=1 dflash=0 vision_lend=0 cpu_threads=0 cpu_threads_max=0 pcie_share=1.00 logit_bias=1 prefill_batched=0
```

```text
maya serve: CUDA0: 29402 MiB of VRAM free with everything loaded
maya serve: CUDA1: 29402 MiB of VRAM free with everything loaded
maya serve: CUDA2: 1846 MiB of VRAM free with everything loaded
maya serve: CUDA3: 1598 MiB of VRAM free with everything loaded
```

```text
glm mv: CUDA3 dense GEMVs on the original kernels
maya serve: no progress for 180 s during a request (the request: restoring a conversation -1) - stopping the engine so the server starts it again (issue #29)
```

### Invalid manual split

```text
glm settings from the environment: MAYA_GLM_CPU_CAL=/opt/project-maya/data/glm-cpu-cal.txt, MAYA_GLM_PREFILL_MB=4096, MAYA_GLM_PREFILL_SUB=256, MAYA_GLM_RAM_HEADROOM_GB=16, MAYA_GLM_RAM_RESIDENT=1, MAYA_GLM_RESERVE_MB=1024, MAYA_GLM_SPLIT=20,40,59
glm-dsa: no attention.indexer.types - the GLM-5.2 schedule (llama.cpp's rule, context_length 1048576)
maya generate: glm split: layer 20 shares the previous layer's indexer top-k, so a part cannot start there; the nearest full-indexer layers are 18 or 22 (glm-dsa boundaries: 1,2,6,10,14,18,22,26,30,34,38,42,46,50,54,58,62,66,70,74)
```

### Baseline 8K prefill stages

```text
glm prefill: CUDA2 chunk 1/1, 8191 tokens, wall 38063 ms | the copy lane 35655 ms: copies 1972 (25.7 GB/s), ring wait 1823, gaps 17, mixer windows 31842 | lead 2351, tail 57 | pcie 50.70 GB (ram 50.70, disk 0.00) + 0.64 GB vram | experts: staged 2417, resident 880 (291371 rows), prestaged 0, cpu 802 (26620 rows, 4644 ms) | plan 44 ms host, disk wait 0 ms, hop in 8 ms | layer lane 245.3/228.9 ms max/min
glm prefill: CUDA3 chunk 1/1, 8191 tokens, wall 46822 ms | the copy lane 44229 ms: copies 2713 (25.8 GB/s), ring wait 1958, gaps 23, mixer windows 39535 | lead 2292, tail 302 | pcie 69.98 GB (ram 69.98, disk 0.00) + 0.72 GB vram | experts: staged 3294, resident 660 (243449 rows), prestaged 0, cpu 1173 (46259 rows, 6127 ms) | plan 52 ms host, disk wait 0 ms, hop in 9 ms | layer lane 250.3/210.0 ms max/min
glm prefill: 8191 tokens in 185871.6 ms (22.69 ms/token, 44 tok/s), 1 chunk of 8192 tokens | CUDA0 53551 ms, CUDA1 47358 ms (hop in 8 ms), CUDA2 38063 ms (hop in 8 ms), CUDA3 46822 ms (hop in 9 ms)
```

### Batch I initialization and later allocation failure

```text
glm fast: CUDA0 RAM-resident mode: every non-VRAM expert gets a slot (+16 slack/layer); disk evictions are OFF
glm fast: CUDA1 RAM tier 106.97 GB pinned, 5036 slots
glm fast: CUDA1 RAM-resident mode: every non-VRAM expert gets a slot (+16 slack/layer); disk evictions are OFF
glm fast: CUDA1 warms its expert tiers after the parts before it (MAYA_GLM_WARM_SEQ: one disk stream)
glm fast: CUDA0 warming the expert tiers 10% (11.3 of 112.2 GB, 62 s)
glm fast: CUDA2 RAM tier 81.56 GB pinned, 3840 slots
glm fast: CUDA2 RAM-resident mode: every non-VRAM expert gets a slot (+16 slack/layer); disk evictions are OFF
glm fast: CUDA2 warms its expert tiers after the parts before it (MAYA_GLM_WARM_SEQ: one disk stream)
glm fast: CUDA0 warming the expert tiers 20% (22.4 of 112.2 GB, 107 s)
glm fast: CUDA3 a pinning cap: 0.00 GB more pin, the RAM tier sized to it (0.50 GB kept free above it)
```

```text
maya generate: glm fast: the warmed expert tables did not upload (unknown error)
```

```text
maya generate: pack: out of memory: CUDA0 cannot hold this model's dense weights (5.49 GB needed, 0.99 GB of its 29.98 GB free) - they always go to the GPU, so this model needs a GPU with more memory free, or more GPUs
```

```text
PID     PROCESS NAME    GPU(s)  VRAM USED       SDMA USED       CU OCCUPANCY
2075245 UNKNOWN         4       125433524224    0               UNKNOWN
```

## Batch K configuration evidence

Batch J argument output, followed by the command that derived K from J.

```text
[
"--glm-pack",
"/models/GLM-5.3/UD-Q4_K_XL/pack",
"--max-context",
"1048576",
"--expert-cache",
"auto",
"--prefill",
"32768",
"--kv-streaming",
"on",
"--vram-reserve-mib",
"1024",
"--kv-resident",
"20480"
]
```

```text
jq '.args += [
"--expert-profile",
"/opt/project-maya/data/expert-profile-glm53.bin"
]' production/maya-glm-batch-j.json \
> production/maya-glm-batch-k.json
./maya.sh --config production/maya-glm-batch-k.json --bench
```

## Built-in short benchmarks

### Baseline

```text
loaded in 553 s
decode     7.2 tokens/s  (256 tokens)
decode     6.9 tokens/s  (256 tokens)
decode     7.9 tokens/s  (256 tokens)
prompt      49 tokens/s  (2048 tokens)
prompt      44 tokens/s  (8192 tokens)
prompt      50 tokens/s  (2048 tokens)
prompt      44 tokens/s  (8192 tokens)
prompt      51 tokens/s  (2048 tokens)
prompt      44 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=18091 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4611 / CUDA1 4756 / CUDA2 3568 / CUDA3 5156 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 61 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA1 61 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 61 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 61 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1140 / CUDA1 1198 / CUDA2 1076 / CUDA3 1290 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-03 21:03
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-production.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 92% of drafts accepted
decode (writing the answer): median 7.2 (6.9-7.9) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 50 (49-51) tokens/s
prompt reading: 8K tokens, median 44 (44-44) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=18091 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4611 / CUDA1 4756 / CUDA2 3568 / CUDA3 5156 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 61 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA1 61 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 61 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 61 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1140 / CUDA1 1198 / CUDA2 1076 / CUDA3 1290 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 553 s, warm-up 49 s, decode 121 s, prompts 684 s, stop 87 s (total 1493 s); all 1495 s
```

### Batch A

```text
loaded in 572 s
decode     8.3 tokens/s  (256 tokens)
decode     6.3 tokens/s  (256 tokens)
decode     9.5 tokens/s  (256 tokens)
prompt      50 tokens/s  (2048 tokens)
prompt      45 tokens/s  (8192 tokens)
prompt      51 tokens/s  (2048 tokens)
prompt      45 tokens/s  (8192 tokens)
prompt      52 tokens/s  (2048 tokens)
```

### Batch B

```text
loaded in 558 s
decode     8.5 tokens/s  (256 tokens)
decode     6.2 tokens/s  (256 tokens)
decode     9.5 tokens/s  (256 tokens)
prompt      60 tokens/s  (2048 tokens)
prompt      83 tokens/s  (8192 tokens)
prompt      65 tokens/s  (2048 tokens)
prompt      83 tokens/s  (8192 tokens)
prompt      67 tokens/s  (2048 tokens)
prompt      84 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=19419 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4915 / CUDA1 5056 / CUDA2 3872 / CUDA3 5576 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 32 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA1 32 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 32 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 32 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1320 / CUDA1 1364 / CUDA2 1208 / CUDA3 1462 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-03 22:01
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-b.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 94% of drafts accepted
decode (writing the answer): median 8.5 (6.2-9.5) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 65 (60-67) tokens/s
prompt reading: 8K tokens, median 83 (83-84) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=19419 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4915 / CUDA1 5056 / CUDA2 3872 / CUDA3 5576 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 32 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA1 32 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 32 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 32 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1320 / CUDA1 1364 / CUDA2 1208 / CUDA3 1462 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 558 s, warm-up 38 s, decode 117 s, prompts 392 s, stop 96 s (total 1200 s); all 1202 s
```

### Batch C

```text
loaded in 661 s
decode     7.7 tokens/s  (256 tokens)
decode     6.1 tokens/s  (256 tokens)
decode     9.3 tokens/s  (256 tokens)
prompt      60 tokens/s  (2048 tokens)
prompt      98 tokens/s  (8192 tokens)
prompt      66 tokens/s  (2048 tokens)
prompt      94 tokens/s  (8192 tokens)
prompt      67 tokens/s  (2048 tokens)
prompt     100 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 24 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 24 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA2 24 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 24 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 07:02
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-c.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 93% of drafts accepted
decode (writing the answer): median 7.7 (6.1-9.3) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 66 (60-67) tokens/s
prompt reading: 8K tokens, median 98 (94-100) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 24 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 24 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA2 24 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 24 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 661 s, warm-up 38 s, decode 118 s, prompts 349 s, stop 94 s (total 1261 s); all 1263 s
```

### Batch D

```text
loaded in 669 s
decode     6.6 tokens/s  (256 tokens)
decode     5.8 tokens/s  (256 tokens)
decode     8.9 tokens/s  (256 tokens)
prompt      70 tokens/s  (2048 tokens)
prompt     105 tokens/s  (8192 tokens)
prompt      72 tokens/s  (2048 tokens)
prompt     107 tokens/s  (8192 tokens)
prompt      73 tokens/s  (2048 tokens)
prompt     107 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 64 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 64 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 64 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA3 64 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 07:26
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-d.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 93% of drafts accepted
decode (writing the answer): median 6.6 (5.8-8.9) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 72 (70-73) tokens/s
prompt reading: 8K tokens, median 107 (105-107) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 64 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 64 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 64 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA3 64 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 669 s, warm-up 35 s, decode 128 s, prompts 320 s, stop 94 s (total 1245 s); all 1247 s
```

### Batch G

```text
loaded in 661 s
decode     7.3 tokens/s  (256 tokens)
decode     5.8 tokens/s  (256 tokens)
decode     8.9 tokens/s  (256 tokens)
prompt      65 tokens/s  (2048 tokens)
prompt     103 tokens/s  (8192 tokens)
prompt      68 tokens/s  (2048 tokens)
prompt     105 tokens/s  (8192 tokens)
prompt      72 tokens/s  (2048 tokens)
prompt     105 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 07:58
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-g.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 92% of drafts accepted
decode (writing the answer): median 7.3 (5.8-8.9) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 68 (65-72) tokens/s
prompt reading: 8K tokens, median 105 (103-105) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1192 / CUDA1 1362 / CUDA2 1362 / CUDA3 1460 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 661 s, warm-up 36 s, decode 127 s, prompts 325 s, stop 95 s (total 1244 s); all 1246 s
```

### Batch F

```text
loaded in 645 s
decode     7.4 tokens/s  (256 tokens)
decode     6.0 tokens/s  (256 tokens)
decode     9.0 tokens/s  (256 tokens)
prompt      62 tokens/s  (2048 tokens)
prompt      99 tokens/s  (8192 tokens)
prompt      69 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
prompt      70 tokens/s  (2048 tokens)
prompt     102 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 32 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA1 32 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 32 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA3 32 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1194 / CUDA1 1362 / CUDA2 1362 / CUDA3 1462 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 08:57
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-f.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 93% of drafts accepted
decode (writing the answer): median 7.4 (6.0-9.0) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 69 (62-70) tokens/s
prompt reading: 8K tokens, median 99 (96-102) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19425 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3737 / CUDA1 5056 / CUDA2 5056 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 32 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA1 32 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 32 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA3 32 threads, takes 0 1 2 2 3 4 5 5 6 | VRAM free MiB: CUDA0 1194 / CUDA1 1362 / CUDA2 1362 / CUDA3 1462 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 645 s, warm-up 36 s, decode 123 s, prompts 341 s, stop 97 s (total 1242 s); all 1244 s
```

### Batch H

```text
loaded in 573 s
decode     6.3 tokens/s  (256 tokens)
decode     6.4 tokens/s  (256 tokens)
decode     7.6 tokens/s  (256 tokens)
prompt      69 tokens/s  (2048 tokens)
prompt      91 tokens/s  (8192 tokens)
prompt      70 tokens/s  (2048 tokens)
prompt      95 tokens/s  (8192 tokens)
prompt      66 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19745 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3857 / CUDA1 5156 / CUDA2 5156 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1196 / CUDA1 1364 / CUDA2 1364 / CUDA3 1462 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 09:17
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-h.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 92% of drafts accepted
decode (writing the answer): median 6.4 (6.3-7.6) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 69 (66-70) tokens/s
prompt reading: 8K tokens, median 95 (91-96) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3787 ram_slots=19745 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 18) on CUDA0, [18, 38) on CUDA1, [38, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 63-63 / CUDA1 49-49 / CUDA2 49-49 / CUDA3 42-42 | RAM-tier slots: CUDA0 3857 / CUDA1 5156 / CUDA2 5156 / CUDA3 5576 | warmed experts: CUDA0 3840 / CUDA1 5120 / CUDA2 5120 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA2 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1196 / CUDA1 1364 / CUDA2 1364 / CUDA3 1462 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 573 s, warm-up 39 s, decode 131 s, prompts 352 s, stop 97 s (total 1193 s); all 1195 s
```

### Batch J

```text
loaded in 693 s
decode     8.8 tokens/s  (256 tokens)
decode     7.3 tokens/s  (256 tokens)
decode     8.1 tokens/s  (256 tokens)
prompt      66 tokens/s  (2048 tokens)
prompt      92 tokens/s  (8192 tokens)
prompt      67 tokens/s  (2048 tokens)
prompt      95 tokens/s  (8192 tokens)
prompt      68 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=19419 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4915 / CUDA1 5056 / CUDA2 3872 / CUDA3 5576 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1320 / CUDA1 1362 / CUDA2 1206 / CUDA3 1462 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 15:37
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-j.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 93% of drafts accepted
decode (writing the answer): median 8.1 (7.3-8.8) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 67 (66-68) tokens/s
prompt reading: 8K tokens, median 95 (92-96) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3792 ram_slots=19419 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-46 / CUDA1 49-49 / CUDA2 66-66 / CUDA3 42-42 | RAM-tier slots: CUDA0 4915 / CUDA1 5056 / CUDA2 3872 / CUDA3 5576 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1320 / CUDA1 1362 / CUDA2 1206 / CUDA3 1462 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 693 s, warm-up 42 s, decode 111 s, prompts 352 s, stop 93 s (total 1291 s); all 1293 s
```

### Batch K

```text
loaded in 524 s
decode     8.9 tokens/s  (256 tokens)
decode     6.4 tokens/s  (256 tokens)
decode     9.6 tokens/s  (256 tokens)
prompt      67 tokens/s  (2048 tokens)
prompt      95 tokens/s  (8192 tokens)
prompt      68 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
zxc  prompt      68 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3848 ram_slots=19363 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-54 / CUDA1 49-55 / CUDA2 57-74 / CUDA3 42-47 | RAM-tier slots: CUDA0 4902 / CUDA1 5041 / CUDA2 3864 / CUDA3 5556 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1036 / CUDA1 1038 / CUDA2 1034 / CUDA3 1026 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 16:18
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-k.json, context 1048576, GPUs [0, 1, 2, 3], drafting: MTP, 93% of drafts accepted
decode (writing the answer): median 8.9 (6.4-9.6) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 68 (67-68) tokens/s
prompt reading: 8K tokens, median 96 (95-96) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=3848 ram_slots=19363 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 46-54 / CUDA1 49-55 / CUDA2 57-74 / CUDA3 42-47 | RAM-tier slots: CUDA0 4902 / CUDA1 5041 / CUDA2 3864 / CUDA3 5556 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1036 / CUDA1 1038 / CUDA2 1034 / CUDA3 1026 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 524 s, warm-up 35 s, decode 114 s, prompts 348 s, stop 94 s (total 1116 s); all 1118 s
```

### Batch L

```text
loaded in 494 s
decode     9.1 tokens/s  (256 tokens)
decode     6.7 tokens/s  (256 tokens)
decode     9.9 tokens/s  (256 tokens)
prompt      60 tokens/s  (2048 tokens)
prompt      96 tokens/s  (8192 tokens)
prompt      64 tokens/s  (2048 tokens)
prompt      97 tokens/s  (8192 tokens)
prompt      70 tokens/s  (2048 tokens)
prompt      95 tokens/s  (8192 tokens)
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=4314 ram_slots=18821 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 52-61 / CUDA1 50-66 / CUDA2 56-81 / CUDA3 48-57 | RAM-tier slots: CUDA0 4736 / CUDA1 4914 / CUDA2 3762 / CUDA3 5409 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1040 / CUDA1 1034 / CUDA2 1026 / CUDA3 1034 | drafting: MTP  (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
Project Maya v1.1.93 benchmark, 2026-12-04 16:41
GPUs: 4x AMD RADEON PRO V620 Azure; RAM 2004 GB; CPU AMD EPYC 7713 64-Core Processor
setup: maya-glm-batch-l.json, context 131072, GPUs [0, 1, 2, 3], drafting: MTP, 91% of drafts accepted
decode (writing the answer): median 9.1 (6.7-9.9) tokens/s over 3 answers of 256 tokens (greedy, thinking off)
prompt reading: 2K tokens, median 64 (60-70) tokens/s
prompt reading: 8K tokens, median 96 (95-97) tokens/s
layout: GPUs: CUDA0,CUDA1,CUDA2,CUDA3 | engine: engine_kind=glm-fast vram_slots=4314 ram_slots=18821 mtp=1 dflash=0 | lane pool: one shared pool | lane times: read from the saved file | split: [0, 22) on CUDA0, [22, 42) on CUDA1, [42, 58) on CUDA2, [58, 78) on CUDA3 | slots a layer: CUDA0 52-61 / CUDA1 50-66 / CUDA2 56-81 / CUDA3 48-57 | RAM-tier slots: CUDA0 4736 / CUDA1 4914 / CUDA2 3762 / CUDA3 5409 | warmed experts: CUDA0 4864 / CUDA1 5120 / CUDA2 4096 / CUDA3 5376 | lane: CUDA0 48 threads, takes 0 1 2 2 3 4 4 5 6 / CUDA1 48 threads, takes 0 1 2 2 3 4 5 5 6 / CUDA2 48 threads, takes 0 1 2 3 3 4 5 6 6 / CUDA3 48 threads, takes 0 1 2 2 3 4 4 5 6 | VRAM free MiB: CUDA0 1040 / CUDA1 1034 / CUDA2 1026 / CUDA3 1034 | drafting: MTP (engine log kept: /opt/project-maya/.bench-logs/this-r1.log)
wall time: quiet check 1 s, load 494 s, warm-up 38 s, decode 107 s, prompts 352 s, stop 83 s (total 1074 s); all 1076 s
```

## Fresh prompt run

```text
=== 8K prompt ===
{
"target_prompt_tokens": 8192,
"produced": 256,
"prompt": 8192,
"prompt_ms": 87340.3,
"decode_ms": 32668.3,
"finish": "length",
"d_acc": 201,
"d_off": 254,
"reused": 0,
"prefill_tps": 93.794,
"decode_tps": 7.836,
"wall_seconds": 120.129,
"mtp_acceptance": 0.7913385826771654,
"input_sha256": "972f0ecd7b103bc84b5067fb62d6f36b0af067c6e24b3bacaa8dd331a24ab0f1"
}

=== 32K prompt ===
{
"target_prompt_tokens": 32768,
"produced": 256,
"prompt": 32768,
"prompt_ms": 327648.4,
"decode_ms": 41959.2,
"finish": "length",
"d_acc": 189,
"d_off": 254,
"reused": 0,
"prefill_tps": 100.01,
"decode_tps": 6.101,
"wall_seconds": 369.819,
"mtp_acceptance": 0.7440944881889764,
"input_sha256": "da4f8a313d428f3b6891f55e6c5f8307848674f393775f0d51ee780165cac49f"
}

=== 64K prompt ===
{
"target_prompt_tokens": 65536,
"produced": 256,
"prompt": 65536,
"prompt_ms": 675977.5,
"decode_ms": 33384.4,
"finish": "length",
"d_acc": 200,
"d_off": 254,
"reused": 0,
"prefill_tps": 96.95,
"decode_tps": 7.668,
"wall_seconds": 709.987,
"mtp_acceptance": 0.7874015748031497,
"input_sha256": "bf4d6d994b937ddf3dac5d87ad4da2a387b9d417d4b9046192b5e3c691203d14"
}

=== 128K prompt ===
{
"target_prompt_tokens": 131072,
"produced": 256,
"prompt": 131072,
"prompt_ms": 1525922.6,
"decode_ms": 36717.0,
"finish": "length",
"d_acc": 206,
"d_off": 254,
"reused": 0,
"prefill_tps": 85.897,
"decode_tps": 6.972,
"wall_seconds": 1563.94,
"mtp_acceptance": 0.8110236220472441,
"input_sha256": "95b3dfc1f0383bea383b14d690b74d70b818b71e28589305112fef61382ce2bf"
}

Shutting down engine gracefully...
=== FINAL RESULTS ===
Context     PP t/s     TG t/s    Prefill s
8K      93.79       7.84        87.34
32K     100.01       6.10       327.65
64K      96.95       7.67       675.98
128K      85.90       6.97      1525.92
Saved to /opt/project-maya/glm53-long-20261204-164859
```
