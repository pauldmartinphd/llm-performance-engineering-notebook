# Fitting full GLM-5.3 to Galactus

[Lab log](README.md) · [November placement test](2026-11-09-full-glm53-placement.md) · [Galactus deployment history](../Model%20Hosting/Machines/galactus/GPU%20Sharing.md)

**Experiments: December 3–4, 2026.**

In November, the full GLM-5.3 UD-Q4_K_XL pack ran on all four V620s after I corrected the layer split. At 6.7 tokens/s mean decode and 47 tokens/s for 8K prefill, I returned to Flash for daily use. After updating Maya from v1.1.70 to v1.1.93 (build `4c85ea5b`), I retested the full pack on the EPYC 7713 with 2 TB of RAM and four Radeon Pro V620s using HIP. I wanted to keep the 1,048,576-token context setting while making prompt processing practical on this host.

The selected configuration, Batch K, raised the December baseline from **44 to 96 tokens/s at 8K prefill** and from **7.2 to 8.9 tokens/s median decode**. In a separate run it read a fresh 131,072-token prompt at **85.90 tokens/s**, then generated 256 tokens at **6.97 tokens/s**. The December baseline and Batch K both used v1.1.93, so the comparison measures the combined configuration changes on that build.

## Layer placement and prefill

Automatic placement gave the first two cards one layer apiece and left about 29,402 MiB free on each. The other two held 40 and 36 layers. The prefill log reported one-token chunks and the engine watchdog stopped the request after 180 seconds without progress. I then tried `20,40,59`, which failed at initialization because layer 20 reuses the previous layer's attention indexer. Each partition must start at a layer with a full indexer.

With `22,42,58`, Maya assigned layers `[0,22)`, `[22,42)`, `[42,58)`, and `[58,78)` to GPUs 0–3. GPU expert slots rose from 1,177 to 3,792 and the short benchmark completed. The first completed run still read 8K at only 44 tokens/s. The per-card log showed a single large chunk moving through the four GPUs in sequence, with expert staging and copy-lane activity accounting for much of each stage. Batch A increased the requested chunk and mixer sub-batch sizes, removed the fixed 4,096 MB prefill budget, and changed CPU and KV settings. It reached only 45 tokens/s at 8K. The next set of changes, which allowed the GPUs to pipeline smaller chunks while increasing expert prestaging and enabling batched speculative expert work, reached 83. Both runs changed several settings together, so the individual contribution of pipelining remains unmeasured.

## Short benchmarks

Maya's built-in benchmark used three greedy 256-token answers with thinking off and separate 2,048- and 8,192-token prefill measurements. Rates are medians in tokens/s. The range is the minimum and maximum of the three decode answers. [Individual samples](../Test%20Results/Data%20Tables/maya-december-full-glm53-short.csv) · [Terminal excerpts](../Test%20Results/Raw%20Data/2026-12-04-maya-full-glm53/benchmark-excerpts.md)

| Run | Change | Decode (range) | 2K prefill | 8K prefill |
|---|---|---:|---:|---:|
| Baseline | Valid `22,42,58` split, 8K chunks, 256-token mixer sub-batches | 7.2 (6.9–7.9) | 50 | 44 |
| A | 32K maximum chunk, 1,024-token sub-batch, 32 shared CPU threads, 20,480-token resident KV window | 8.3 (6.3–9.5) | 51 | 45¹ |
| B | Four-chunk pipeline, prestage 64 experts, batched speculative expert work | 8.5 (6.2–9.5) | 65 | 83 |
| C | Eight-chunk pipeline, `18,38,58` split, 24 shared threads | 7.7 (6.1–9.3) | 66 | 98 |
| D | C with 64 shared threads | 6.6 (5.8–8.9) | 72 | 107 |
| G | D with 48 shared threads | 7.3 (5.8–8.9) | 68 | 105 |
| F | D with 32 shared threads | 7.4 (6.0–9.0) | 69 | 99 |
| H | G with a 2,048-token sub-batch, four chunks, prestage 160 and CPU/transfer changes | 6.4 (6.3–7.6) | 69 | 95 |
| J | Return to G's pipeline, restore the `22,42,58` split and use 1,024 MiB reserve per GPU after recovery | 8.1 (7.3–8.8) | 67 | 95 |
| **K** | **J with the full-model expert profile** | **8.9 (6.4–9.6)** | **68** | **96** |
| L | K with 131,072 configured tokens | 9.1 (6.7–9.9) | 64 | 96 |

¹ Two 8K samples appear in the capture for A. The remaining completed runs report three at each length.

D gave the highest 8K prefill rate, but its decode median fell to 6.6 tokens/s. With 48 shared threads, G recovered some of that decode throughput and retained 105 tokens/s at 8K. The selection of K favored decode without giving up most of the prefill gain. Adding the expert profile between J and K made the number of resident experts vary by layer and increased GPU expert slots from 3,792 to 3,848. Median decode rose from 8.1 to 8.9, while the mean of the three answers rose from 8.07 to 8.30. The ranges overlap and I have one run per setting.

The independent CPU pools proposed for E have no captured result. Batch I lowered the GPU reserve to 512 MiB and restored the `22,42,58` split. Maya reported a host-memory pinning failure on the fourth GPU followed by an expert-table upload error. A later attempt reported too little free VRAM for dense weights. KFD still reported about 117 GiB allocated during cleanup, and the VM subsequently hung. J initially failed while VRAM was still occupied, then completed at 1,024 MiB per GPU after recovery and a check for free GPUs. The incident supports retaining the larger reserve. The cause of the pinning and cleanup failures remains unresolved.

## Selected configuration

Batch K used all four GPUs with the `glm-fast` HIP engine and the full GLM-5.3 UD-Q4_K_XL pack. The log prints `CUDA0` through `CUDA3` for the AMD devices. It reported 3,848 VRAM expert slots, 19,363 RAM-tier slots, and 1,026–1,038 MiB free per card after loading. The RAM tier held the remaining experts while streaming KV kept a 20,480-token resident window.

| Setting | Recorded value |
|---|---|
| Pack and context | `--glm-pack /models/GLM-5.3/UD-Q4_K_XL/pack`, `--max-context 1048576` |
| Layer split and expert cache | `MAYA_GLM_SPLIT=22,42,58`, `--expert-cache auto` |
| Expert residency and reserve | `MAYA_GLM_RAM_RESIDENT=1`, `MAYA_GLM_RAM_HEADROOM_GB=16`, `--vram-reserve-mib 1024`, `MAYA_GLM_RESERVE_MB=1024` |
| KV cache | `--kv-streaming on --kv-resident 20480` |
| Prefill | `--prefill 32768`, `MAYA_GLM_PREFILL_SUB=1024`, `MAYA_GLM_PREFILL_MIN_CHUNKS=8,512`, `MAYA_GLM_PRESTAGE=64` |
| CPU expert processing | `MAYA_GLM_CPU_LANE=48` (one shared pool), `MAYA_GLM_PREFILL_CPU_ROW_TIMED=1` |
| Expert profile | `--expert-profile /opt/project-maya/data/expert-profile-glm53.bin` |
| Speculation | Native MTP, `MAYA_GLM_WIN_BATCH=1`; 93% acceptance in the short benchmark |

The short test used `./maya.sh --config production/maya-glm-batch-k.json --bench` with saved CPU-lane timings. Reducing the configured context to 131,072 in Batch L freed room for 466 more GPU expert slots, but 8K prefill stayed at 96 tokens/s and the decode ranges overlapped. I kept the larger configured capacity and skipped the proposed 512K capacity run.

## Fresh prompts through 128K

A separate engine harness loaded Batch K once, warmed up with a 2,048-token prompt, then submitted one documentation prompt of each exact length. It measured native prefill and decode timings and reported zero prompt-cache reuse and 256 generated tokens for each request. [Native timings and input hashes](../Test%20Results/Data%20Tables/maya-december-full-glm53-long.csv) · [Run output](../Test%20Results/Raw%20Data/2026-12-04-maya-full-glm53/benchmark-excerpts.md#fresh-prompt-run)

| Actual input tokens | Prefill, tokens/s | Decode, tokens/s | Prefill time | MTP accepted |
|---:|---:|---:|---:|---:|
| 8,192 | 93.79 | 7.84 | 1m 27s | 201/254 (79.1%) |
| 32,768 | 100.01 | 6.10 | 5m 28s | 189/254 (74.4%) |
| 65,536 | 96.95 | 7.67 | 11m 16s | 200/254 (78.7%) |
| 131,072 | 85.90 | 6.97 | 25m 26s | 206/254 (81.1%) |

At 128K, prefill retained about 92% of the 8K rate and required about 25 minutes. The model completed all four requests and the harness recorded a graceful shutdown. Different prompt contents and one sample per length limit what I can infer from the variation in decode and draft acceptance.

Batch K completed a fresh 128K request with approximately 25 minutes of prefill. For [document review](../Model%20Hosting/Agents/Model%20Routing.md#citation-retrieval), this interval provides a basis for comparing full-document inference with retrieval of selected pages by a second model. I selected Batch K for production testing. The capture ends with the benchmark. I have no production restart or DeepSeek redeployment in this record and no tests of 512K or 1M inputs, answer quality, MTP depth or sustained serving stability.
