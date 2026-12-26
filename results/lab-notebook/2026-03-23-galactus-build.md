# Building Galactus

[Lab notebook](README.md) · [Investigation 1](../../investigations/01-establishing-a-baseline.md)

**March 23, 2026.** I had been planning Galactus since shortly after DeepSeek came out. I wanted to find out whether I could get the capabilities I was using in ChatGPT on a machine I could run privately at home.

I started with [Kimi K2.5](../reference-notes/2026-03-23-galactus-build.md#kimi-k25-results). Putting eight complete layers on the cards gave me 2.0 tokens/s. I got twice that rate when I left the experts on the CPU and placed the rest of the model on the GPUs. Even at 4.0 tokens/s it took a long time to get an answer.

I then tried [Qwen 3.5 397B](../qwen-3.5-397b.md). With Qwen I could investigate both the placement of the experts and the effect of the memory modules in the server. With Q6, placing 16 expert layers on the cards increased generation from 4.4 to 5.5 tokens/s. With Q4, replacing the mixed DIMMs with a matched set increased generation from 8.5 to 12.4–12.7 tokens/s.

I reconstructed these tests from my [March build notebook](../reference-notes/2026-03-23-galactus-build.md), edited September 30. I have the commands and trial tables but no raw timings, cache histories or repetition counts from which to estimate the variation. The [August comparison](2026-08-15-to-16-common-baseline-2tb.md) used a different installation.

On [April 7](2026-04-07-to-17-thread-and-batch-tests.md) I ran both models again to determine how the number of CPU threads affected the time required to read a prompt and generate an answer.

## The initial installation

The March system used an EPYC 7713 and four V620 GPUs under Proxmox VE 9.1.1, kernel `6.17.2-1-pve`, with BTRFS on NVMe. Inference ran in an unprivileged Debian 13 LXC container, initially configured for 128 logical CPUs, a 770 GB memory ceiling, and 2 TB of disk. llama.cpp was build `b8477-ec2b787eb`, with ROCm 7.2.0 and the HIP backend targeting `gfx1030`. Open WebUI used port 8080 and the local llama-server endpoint on port 8081.

By July I had changed the storage to ZFS on SATA, installed another build and removed the container limits. I have to account for those changes when I compare a later result with one of these runs.

The setup script exposed the render devices but omitted `/dev/kfd`. I added the bind mount recorded in the source. The permissions I used at the time also gave every host user access to the device.

Debian's system clang could not read the installed ROCm device bitcode. Building with ROCm's bundled compiler resolved the mismatch. The source retains the CMake command, install command, and hostname-migration incident.

## Memory population and measured rates

The early mixed population was 4 × 128 GB plus 4 × 64 GB. Its large STREAM test reported about 30 GB/s. Replacing it with 8 × 128 GB matched DDR4-2933 DIMMs produced 141 GB/s Copy and 107 GB/s Triad in the March note. These are recorded STREAM rates; they are not the later July RFO-adjusted 152 GB/s reference.

| March Qwen 3.5 397B configuration | Recorded generation rate |
|---|---:|
| Q6_K_L, CPU experts, mixed DIMMs | 4.4 tokens/s |
| Q6_K_L, 16 expert layers placed on GPUs, mixed DIMMs | 5.5 tokens/s |
| UD-Q4_K_XL, 24 expert layers placed on GPUs, mixed DIMMs | 8.5 tokens/s |
| UD-Q4_K_XL, same recorded 24-layer placement, matched DIMMs | 12.4–12.7 tokens/s |

The placement comparison raised Q6 generation from 4.4 to 5.5 tokens/s. The next comparison changed both quantization and the amount of expert residency, so it does not isolate a quantization gain. The DIMM replacement then improved generation at the same recorded Q4 placement, supporting a material memory-system constraint. It does not establish the original explanation that particular address ranges were operating in single-channel mode; the note contains no controller mapping evidence that would distinguish that mechanism from other causes.

The production command allocated a 16K context and reported 17.4 tokens/s prompt processing. Context capacity is not measured prompt length, so this figure is not a `pp16384` benchmark. Its workload and warm/cold cache conditions are not sufficiently specified for normalization against the later prompt tests.

## Placement and unsuccessful experiments

The March production command assigned six layers' expert tensors to each GPU, with the specific patterns preceding the `exps=CPU` fallback. The [complete source command](../reference-notes/2026-03-23-galactus-build.md#production-configuration-recorded-in-march) preserves the patterns, model path, sampling settings, and server flags. An eight-layer allocation on ROCm0 failed with OOM; aggregate capacity did not establish headroom on that card.

The note also records the Kimi K2.5 thread and placement trials, including a best displayed rate of 4.0 tokens/s with CPU experts on the mixed DIMMs. This result cannot be compared directly with the later Kimi releases or treated as the machine's limit after the memory change.

No gain was visible at the reported precision after `--no-repack`. Polling, the tested flash-attention settings, and the 9B speculative draft did not produce a recorded improvement. The latter lacks acceptance and verification timing, leaving its failure mechanism unresolved. Other attempts failed to load or were unavailable in the tested build, including a KV-cache quantization segfault and the attempted ik_llama.cpp build. These are March observations about particular implementations, not permanent backend limitations.

The unresolved items at the end of the source remain part of that historical record. They do not become a new task list or supersede later completed experiments. This entry adds the build's provenance and early measurements without changing the current common baseline.
