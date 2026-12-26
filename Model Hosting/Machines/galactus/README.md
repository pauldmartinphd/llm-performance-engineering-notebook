# Galactus

[Machines](../README.md) · [Models](../../../Test%20Results/Models/README.md) · [Lab log](../../../Lab%20Log/README.md)

I designed Galactus as an inference server for a personal AI assistant that I could use across my research and open source projects. I began planning the system shortly after the release of DeepSeek.

In the [March tests](../../../Lab%20Log/2026-03-23-galactus-build.md), both [Kimi K2.5](../../../Test%20Results/Models/kimi-k2.5.md) and [Qwen 3.5 397B](../../../Test%20Results/Models/qwen-3.5-397b.md) exceeded the combined memory of the four GPUs. The improvement in Qwen generation after I replaced the memory modules led me to measure the effect of host memory bandwidth. In [July](../../../Lab%20Log/2026-07-14-0700-baselines-and-memory-bandwidth.md) I traced the way llama.cpp processed [GLM-5.2](../../../Test%20Results/Models/glm-5.2.md) prompts. The specifications below include the August memory upgrade.

I used Proxmox to host the [llama.cpp and Maya experiments](../README.md#galactus). I ran inference in the Open WebUI container and later added the terminal and document conversion services in [separate containers](../../../Lab%20Log/2026-11-11-openwebui-services-and-access.md).

| Component | Detail |
|---|---|
| **CPU** | AMD EPYC 7713. 64 cores / 128 threads, Zen 3 (Milan). One NUMA node (NPS1). CPUs 0–63 are physical cores (CCD *k* = CPUs 8k…8k+7). CPUs 64–127 are SMT siblings. ISA: AVX2 and FMA. No AVX-512. |
| **RAM** | 2 TB in eight 256 GB DDR4-2933 3DS RDIMMs, one per channel. I installed these in August and replaced a failing module on August 15 before repeating STREAM. The [earlier 1 TB configuration](../../../Test%20Results/Raw%20Data/galactus/galactus_dmidecode_memory.txt) used eight 128 GB rank-8 3DS RDIMMs rated at 2666 MT/s. I ran them at that speed until April 10 and at 2933 MT/s during the July GLM-5.2 investigation. |
| **Measured bandwidth** | Corrected STREAM bandwidth was [about 152 GB/s with 1 TB](../../../Test%20Results/Raw%20Data/galactus/galactus_triad.txt), or 81% of the 187.7 GB/s theoretical peak. The [2 TB rerun](../../../Test%20Results/Raw%20Data/galactus/galactus_triad_2tb.txt) reached about 148–151 GB/s. Both configurations saturated near 16 threads. |
| **GPU** | 4 × AMD Radeon Pro V620 (gfx1030), 30,704 MiB each, or about **120 GiB** of VRAM in total. The hardware tests reported all 12 peer directions enabled. The [Maya transport test](../../../Lab%20Log/2026-11-05-maya-v1154-prefill-and-peer-ar.md) later fell back to the host. |
| **GPU fabric** | Single-pair peer copy 16.2 GB/s. Four concurrent pairs 49.4 GB/s. Host to device 22.3 GB/s on one stream (about PCIe 4.0 ×16), and **65.7 GB/s across 4 concurrent streams**. The prefill patch uses this 4-stream headroom. |
| **Storage** | ZFS on SATA SSD. I measured 1.5 GB/s direct and 2.1 GB/s buffered in the earlier tests. In December I moved the weights to a [separate dataset](../../../Lab%20Log/2026-12-22-galactus-model-storage.md) mounted at `/models`. |
| **Software** | llama.cpp and later Project Maya on ROCm in an LXC container. STREAM inside the container was within 1% of the host result with unrestricted cgroups. This comparison measures memory bandwidth alone. |
| **Kernel tuning applied** | The original settings were THP `always` and `defer+madvise`. The [December 1214 test](../../../Lab%20Log/2026-12-16-deepseek-1214.md) records a later change. I considered disabling C-states but did not keep it. See [galactus_kernel_tuning.txt](../../../Test%20Results/Raw%20Data/galactus/galactus_kernel_tuning.txt). THP showed no measured effect for this workload, because the mmap-backed weights are file pages, not anonymous pages. |

## What I could keep loaded

I keep the [models, assignments and next comparison](../../README.md#galactus) together. My [December storage change](../../../Lab%20Log/2026-12-22-galactus-model-storage.md) moved the files out of the root dataset while preserving the `/models` path in CT 100.

In [November](../../../Lab%20Log/2026-11-10-maya-dual-model-production.md) I ran GLM-5.3-Flash and DeepSeek 1017 on separate pairs of cards. I used all four cards for the [full GLM-5.3](../../../Test%20Results/Models/glm-5.3.md) and [DeepSeek 1214](../../../Lab%20Log/2026-12-16-deepseek-1214.md) tests in December. My [next pair](GPU%20Sharing.md#the-next-pair) is DeepSeek 1214 and Mistral 5 Flash. I am also investigating which tasks I can [move to other machines](../../Agents/Model%20Routing.md).

## Thermal testing and fan control

The fan tests recorded in [Program Fan Curves](https://chatgpt.com/c/6abe841f-bd64-83ea-af62-6c838ac0b595) show that airflow through the GPU duct also has a substantial effect on the adjacent memory. All thermal measurements in this section were taken on 2026-10-01. These notes were added on 2026-10-21.

### Fan mapping and overheating incident

| Header | Cooling assignment |
|---|---|
| FAN1 | CPU |
| FAN2 | Two high-pressure 80 mm server fans feeding the four-GPU duct |
| FAN3 | Case intake/exhaust |
| FAN4 / FAN5 | Bottom chamber |

Reducing chassis airflow allowed the DIMMs beside the GPU stack to exceed approximately 84–85 °C, followed by ECC/RAS trouble. The available record does not identify the error types or counts, so this records the observed sequence rather than a diagnosis of permanent DIMM damage. The hotspot was localized to the bare RDIMMs adjacent to the GPUs, particularly channels B/C/D. This incident is not established as the cause of the August DIMM replacement noted above.

### Measured response to FAN2

| FAN2 command | Approximate RPM | Hottest DIMM (DDR4C) during inference |
|---|---:|---|
| 50% | 3,900 | Approximately 74 °C under heavy inference |
| 70% | 5,100 | Generally low 70s, roughly 70–74 °C; workload-dependent and not dramatically cooler than 50% |
| 100% | 6,700 | Approximately 63 °C after about 10 minutes |

At the 13:37 observation, about ten minutes after switching FAN2 to 100%, the channel temperatures were A: 53 °C, B: 61 °C, C: 63 °C, D: 62 °C, E: 58 °C, F: 59 °C, G: 59 °C, and H: 52 °C. The surrounding zone cooled as well: card-side temperature fell from about 41 to 35 °C, motherboard temperature from about 38 to 35 °C, and CPU temperature from about 49–52 to 47 °C.

The 100% observation was about 11 °C below the approximately 74 °C heavy-inference reading. Assuming the inference load remained broadly comparable, this shows that FAN2 has substantial cooling authority over the memory hotspot as well as the GPUs. The larger improvement from 70% to 100% suggests a nonlinear response, consistent with high-pressure fans driving air through a restrictive duct, but these observations do not isolate that mechanism or establish a controlled steady-state fan sweep. In particular, the 63 °C reading is a ten-minute observation, not a demonstrated equilibrium temperature.

The practical conclusion is that the existing cooling can address this localized hotspot when FAN2 supplies sufficient airflow. An additional DIMM duct or baffle did not appear necessary from these tests.

### Proposed control strategy

I use low FAN2 duty during long idle periods, then increase airflow as DDR4C warms, with a steep ramp around 68–74 °C and full duty by the mid-70s. FAN3, FAN4, and FAN5 can remain at 100%. The first-pass FAN2 curve from the discussion is:

| DDR4C temperature | FAN2 command |
|---|---:|
| ≤50 °C | 30% |
| 55 °C | 35% |
| 60 °C | 45% |
| 65 °C | 55% |
| 68 °C | 70% |
| 70 °C | 80% |
| 72 °C | 90% |
| ≥74 °C | 100% |

This curve is a proposal to test, not a verified deployed configuration or a manufacturer temperature limit. The low-duty idle settings were not validated by the three inference measurements above. The intended behavior is quiet operation with cool memory and an aggressive increase in airflow before the DIMMs approach the temperatures associated with the ECC/RAS incident.

## Cost (July 2026)

The original 1 TB build cost $9,050 in total (RAM $5,600 at $5.47/GB). The RAM is now 2 TB (8 × 256 GB DDR4-2933 3DS RDIMM) at $7,800 (about $3.81/GB), upgraded in August 2026. The four V620s cost $1,600 in total. At July 2026 street prices, DDR4 was about $5.15/GB and DDR5 about $30.94/GB. A DDR5 or Genoa machine would cost $16–21k for an estimated +46% decode. I evaluated that option and decided against it. The DDR5 evaluation is in the lab notebook: [Session 6](../../../Lab%20Log/2026-07-14-1529-ubatch-ladder-and-economics.md).

## Models in the early tests

| Model | Quant | Size | Notes |
|---|---|---|---|
| GLM-5.2 | Unsloth UD-Q4_K_XL | 753.86 B / 435 GiB | arch `glm-dsa`, 75 MoE layers, 256 experts / 8 active, MLA attention |
| DeepSeek-V4-Flash-0731 | Unsloth UD-Q8_K_XL | 162 GB | MXFP4 routed experts; DSpark drafter |
| Kimi K2.5/K2.6, MiniMax M2.7, Qwen 3.5 397B | various | — | see [model results](../../../Test%20Results/); they fit in 2 TB |

## Hardware monitoring during the July inference tests

I retained the original vmstat, ROCm, memory, and CPU-frequency captures from the July 14 diagnostic runs. The v3 and v4 vmstat logs contain 1,175 and 1,758 samples respectively, with zero reported swap usage, swap traffic, I/O wait, and CPU steal in those samples. The v3 average CPU-frequency readings range from 2038 to 3100 MHz. These observations describe the sampled intervals on the 1 TB configuration; they do not establish a thermal limit or sustained per-core frequency.

[The July diagnostic reconstruction](../../../Lab%20Log/2026-07-14-diagnostic-reconstruction.md) connects those monitors to the microbatch and placement experiments, and the [archive inventory](../../../Test%20Results/Raw%20Data/2026-10-22-galactus-archive/README.md) links the complete original captures.
