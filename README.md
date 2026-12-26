# LLM Performance Engineering Notebook

I am a computer scientist and have been an open source enthusiast for 25 years. My [research](https://pauldmartin.phd/publications/) includes embedded systems, computer security, privacy and the performance of large language models.

I built [Galactus](Model%20Hosting/Machines/galactus/README.md) to host a personal AI assistant for my research and software development projects. I wanted to run the models on hardware I own, examine and modify the software that runs them, and control what information I disclose to third parties.

## Reading the notebook

| Notebook section | Contents |
|---|---|
| [Model Hosting](Model%20Hosting/README.md) | The configurations I use, what I have learned and the changes I plan to test |
| [Lab Log](Lab%20Log/README.md) | My dated record of builds, measurements, decisions, failures and changes in direction |
| [Test Results](Test%20Results/README.md) | Measurements, methods, [data tables](Test%20Results/Data%20Tables/README.md) and [raw data](Test%20Results/Raw%20Data/README.md) |
| [Reference](Reference/README.md) | Model surveys, proposed architectures, source notes and teaching material |

[Results by model](Test%20Results/Models/README.md) · [Results by machine](Model%20Hosting/Machines/README.md) · [Hosting configuration](Model%20Hosting/README.md#galactus) · [Investigations](Model%20Hosting/Investigations.md) · [Findings](Model%20Hosting/Findings.md)

## Project objective

My projects at [Technicomp Labs](https://technicomplabs.io/) range from modifying firmware to developing and maintaining [Technicomp Benchtop Linux](https://technicomplabs.io/benchtop/). I wanted frontier-level AI assistance across these projects. I envisioned a personal “Jarvis” that I could consult while examining source code, analyzing experimental results or reviewing the literature.

I began planning Galactus shortly after the release of DeepSeek, when OpenAI’s o3 was attracting considerable attention. This notebook documents the experiments I conducted to determine which models I could run locally, how to improve their performance and how to integrate them with the tools I use in my research and development.

## Project status

**December 26, 2026.** I now have the personal assistant I set out to build. On Galactus I can ask it to [find passages in my documents](Lab%20Log/2026-11-11-to-15-docling-and-retrieval.md) or [run Python code and return the files it creates](Lab%20Log/2026-11-11-openwebui-terminal.md).

By the end of 2026 I plan to [switch from Claude to my locally hosted assistant](Lab%20Log/2026-12-26-personal-assistant.md) for help developing Technicomp Benchtop Linux.

Benchtop is an open source workstation distribution derived from openSUSE Aeon and built on Tumbleweed. I run the alpha on my internal computers. I maintain a separate [Benchtop Linux notebook](https://github.com/pauldmartinphd/benchtop-linux-notebook) with the design, build history and installation tests. The [installer images](https://download.opensuse.org/repositories/home:/technicomp:/benchtop:/installer/images/iso/) are publicly available through the openSUSE Build Service.

## Ongoing research

I am extending the system across several servers. I plan to compare [several specialized models working together](Model%20Hosting/Agents/Model%20Routing.md) with a single larger model on the same tasks. I want to determine whether I can reduce the time required to complete each task without sacrificing accuracy. I am particularly interested in small, fast models for web browsing and in models that can extract text from scanned documents.

For example, a model that locates a paper in a few seconds saves me little time if I then have to read the entire paper to find the passage it cited. I plan to include the time I spend [checking sources and correcting errors](Model%20Hosting/Agents/Research%20Tasks.md#criteria-for-verifying-an-assertion) when I compare the two approaches.

## Experimental background

Galactus has an AMD EPYC 7713 processor and four Radeon Pro V620s with approximately 120 GiB of usable GPU memory in total. The [Kimi K2.5 export](Test%20Results/Raw%20Data/model-benchmark-logs/kimi-k2.5-raw.md#thread-sweep) alone occupied 579 GiB. Since most of the weights had to reside in system RAM, I needed to determine how the placement of those weights and the bandwidth available to the CPU and GPUs affected inference.

| Period | Experiment | Principal observation |
|---|---|---|
| March–April | [Kimi K2.5](Test%20Results/Models/kimi-k2.5.md), followed by [Qwen 3.5 397B](Test%20Results/Models/qwen-3.5-397b.md) | At the [highest March Kimi rate](Reference/2026-03-23-galactus-build.md#kimi-k25-results) of 4 tokens/s, generating 1,000 tokens would take 250 seconds. With Qwen Q4, [replacing the mixed memory modules](Lab%20Log/2026-03-23-galactus-build.md#memory-population-and-measured-rates) increased generation from 8.5 to 12.4–12.7 tokens/s. I kept the experts from the same 24 layers on the GPUs. |
| July–August | [GLM-5.2](Test%20Results/Models/glm-5.2.md) and the [llama.cpp scheduler](Test%20Results/patches/README.md) | After correcting the effective microbatch size, I modified the scheduler. The combined changes to work distribution and synchronization increased 8K prompt processing from 104.97 to 119.36 tokens/s. Generation remained at 5.51 tokens/s. |
| October | [My fork of llama.cpp](Model%20Hosting/Inference/Inference%20Engines.md) and [Project Maya](Model%20Hosting/Inference/Inference%20Engines.md#maya-results) | The fork and upstream performed almost identically in the GLM-5.3-Flash comparison. With Maya, whose engine originated in Strata, I measured 31.6 tokens/s for GLM-5.3-Flash and 29.3 for DeepSeek 1017 in separate tests. |
| November–December | [Two resident models](Model%20Hosting/Machines/galactus/GPU%20Sharing.md), [full GLM-5.3](Test%20Results/Models/glm-5.3.md) and [agent frameworks](Model%20Hosting/Agents/Research%20Tasks.md) | I could keep both Flash models loaded. In separate four-GPU tests I increased 8K prefill for full GLM-5.3 from 44 to 96 tokens/s. I examined [retrieval failures](Lab%20Log/2026-12-21-hermes-extraction.md) and timed a [task delegated to Qwen4](Test%20Results/Models/README.md#using-more-than-one-model). |

I used AI to help design the experiments, write [benchmark scripts](Test%20Results/experiments/README.md) and analyze the results. The dated entries distinguish the proposed changes from the configurations I ran and the measurements I obtained.

## Selected measurements

I measure **prefill**, the rate at which the model processes the prompt, separately from **decode**, the rate at which it generates the answer. All rates in the table are in tokens/s. A dash means I have no corresponding measurement for that run.

| Model | Machine | Configuration | Short decode | 32K prefill | Decode after 32K |
|---|---|---|---:|---:|---:|
| [DeepSeek-V4.1-Flash-1214](Lab%20Log/2026-12-16-deepseek-1214.md) | Galactus | 4 V620s, `UD-Q8_K_XL`, DSpark, `tp2` case | 31.3 median | — | — |
| [DeepSeek-V4.1-Flash-1017](Test%20Results/Models/deepseek-v4.1-flash.md) | Galactus | 2 V620s, `UD-Q8_K_XL`, DSpark, FP16-output prefill for 32K | 29.0 mean | 589.70 median | 28.60 median |
| [GLM-5.3-Flash](Test%20Results/Models/glm-5.3-flash.md) | Galactus | 2 V620s, `UD-Q4_K_XL`, MTP, FP16 KV for short decode and INT8 streaming KV for 32K | 21.5 mean | 292.0 mean | 22.1 mean |
| [GLM-5.3](Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md) | Galactus | 4 V620s, `UD-Q4_K_XL`, MTP, tuned layer split and expert placement | 8.9 median | 100.01 | 6.10 |
| [Qwen4-35B-A3B](Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) | MacBook M2 Max | `oQ8e-mtp`, Code (Python), engine set to `Auto` | 73.0 at 1K | 652.5 | 52.6 |

The Galactus results come from Project Maya. The short decode tests were separate from the long requests. [DeepSeek 1017](Lab%20Log/2026-11-09-deepseek-fp16-prefill.md) and [GLM-Flash](Lab%20Log/2026-11-09-glm-flash-kv-cache.md) used 32K prompt targets. Full GLM processed exactly 32,768 tokens. The machines, prompts and software differ, and I did not score the answers. For a comparison under common conditions, see the [August baseline](Test%20Results/Models/README.md#august-comparison-on-galactus).

On my MacBook M2 Max, the [64K Qwen4 request](Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) took 114.3 seconds, of which 111.7 elapsed before the first token appeared. Although Qwen4 generated 48.5 tokens/s, improving generation alone could have reduced the total time by at most 2.6 seconds.

## Sharing Galactus

I keep my [hosting configuration](Model%20Hosting/README.md#galactus) with the machine and service notes. After the [November deployment](Lab%20Log/2026-11-10-maya-dual-model-production.md), I used all four cards for separate December tests of full GLM-5.3 and DeepSeek 1214. Full GLM completed a fresh 131,072-token prompt at 85.90 tokens/s. With DeepSeek 1214, the `tp2` case processed the 8K prompt at 353 tokens/s, compared with 169 in both baseline runs.

I plan to split the cards between **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. I have yet to measure [how the two models perform together](Model%20Hosting/Machines/galactus/GPU%20Sharing.md#the-next-pair). [NemoChonk Nano](Lab%20Log/2026-12-21-gufo-nano.md) is the smaller model I loaded on SilverSurfer.

## Methods and evidence

The [unsuccessful approaches](Model%20Hosting/Unsuccessful%20Approaches.md) include settings that slowed the model and those that prevented it from loading. The [measurement guide](Test%20Results/methodology.md) explains the controls. The [reproduction guide](Test%20Results/REPRODUCE.md) links the [experiment scripts](Test%20Results/experiments/README.md), [patches](Test%20Results/patches/README.md) and the procedures for particular builds. The [data tables](Test%20Results/Data%20Tables/), [original captures](Test%20Results/Raw%20Data/) and [reference notes](Reference/README.md) supply the supporting material.

Code in `Test Results/patches/` and `Test Results/experiments/` is MIT-licensed. Authored text and data are CC BY 4.0. Third-party snapshots retain their own licenses. See [Licensing](LICENSING.md). This project is independent of AMD, llama.cpp and the model vendors.
