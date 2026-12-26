# LLM Performance Engineering Notebook

I built [Galactus](hardware/galactus/README.md) to see if I could run the equivalent of ChatGPT privately at home. I started planning the machine shortly after DeepSeek came out, when OpenAI’s o3 was all the rage. I wanted to find out what it would take to get frontier-level inference without sending my questions or my documents to someone else’s servers.

Galactus has an AMD EPYC 7713 processor and four Radeon Pro V620s with about 120 GiB of GPU memory between them. Several of the models I wanted to run required hundreds of gigabytes just to store the weights. I could fit an entire model in system RAM, but how fast could I run it if most of the weights had to stay there?

Since a mixture-of-experts model uses only a subset of its experts to generate each token, I could put some of the experts on the GPUs and leave the rest in system RAM. In one of my [first experiments](results/lab-notebook/2026-03-23-galactus-build.md#memory-population-and-measured-rates), I left the experts from the same 24 layers of Qwen 3.5 397B on the GPUs and replaced the mixed set of memory modules in the server with a matched set. The generation rate increased from 8.5 to 12.4–12.7 tokens/s.

## Reading the notebook

| Start here | What you’ll find |
|---|---|
| [Results by model](results/README.md) | Measurements for each model and checkpoint, including the five-model comparison on Galactus |
| [Results by machine](hardware/README.md) | The hardware, software and experiments on Galactus, SilverSurfer, Magneto and the other machines |
| [Lab notebook](results/lab-notebook/README.md) | Dated entries with settings, measurements, failures and the decisions I made at the time |
| [Investigations](investigations/README.md) | How I worked through a problem across several experiments |
| [Findings](takeaways/general-principles.md) | What changed performance, how much it changed and which explanations I could rule out |

## Selected measurements

I measure **prefill**, the rate at which the model processes the prompt, separately from **decode**, the rate at which it generates the answer. All rates in the table are in tokens/s. A dash means I have no corresponding measurement for that run.

| Model | Machine and configuration | Short decode | 32K prefill | Decode after 32K |
|---|---|---:|---:|---:|
| [DeepSeek-V4.1-Flash-1214](results/lab-notebook/2026-12-16-deepseek-1214.md) | Galactus, 4 V620s, `UD-Q8_K_XL`, DSpark, `tp2` case | 31.3 median | — | — |
| [DeepSeek-V4.1-Flash-1017](results/deepseek-v4.1-flash.md) | Galactus, 2 V620s, `UD-Q8_K_XL`, DSpark, FP16-output prefill for 32K | 29.0 mean | 589.70 median | 28.60 median |
| [GLM-5.3-Flash](results/glm-5.3-flash.md) | Galactus, 2 V620s, `UD-Q4_K_XL`, MTP, FP16 KV for short decode and INT8 streaming KV for 32K | 21.5 mean | 292.0 mean | 22.1 mean |
| [GLM-5.3](results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md) | Galactus, 4 V620s, `UD-Q4_K_XL`, MTP, tuned layer split and expert placement | 8.9 median | 100.01 | 6.10 |
| [Qwen4-35B-A3B](results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) | MacBook, `oQ8e-mtp`, Code (Python), engine set to `Auto` | 73.0 at 1K | 652.5 | 52.6 |

The Galactus results come from Project Maya. The short decode tests were separate from the long requests. [DeepSeek 1017](results/lab-notebook/2026-11-09-deepseek-fp16-prefill.md) and [GLM-Flash](results/lab-notebook/2026-11-09-glm-flash-kv-cache.md) used 32K prompt targets. Full GLM processed exactly 32,768 tokens. The machines, prompts and software differ, and I did not score the answers. For a comparison under common conditions, see the [August baseline](results/README.md#august-comparison-on-galactus).

The distinction between prefill and decode matters when I give a model a long document. At 64K, Qwen4 on the MacBook still generated 48.5 tokens/s, yet 111.7 seconds of the 114.3-second request elapsed before the first token appeared. In this case there was considerably more time to be saved in reading the document than in writing the answer.

## Sharing Galactus

In [November](results/lab-notebook/2026-11-10-maya-dual-model-production.md) I assigned two cards to DeepSeek 1017 and two to GLM-5.3-Flash. In December I used all four cards for separate tests of full GLM-5.3 and DeepSeek 1214. Full GLM completed a fresh 131,072-token prompt at 85.90 tokens/s. With DeepSeek 1214, the `tp2` case processed the 8K prompt at 353 tokens/s, compared with 169 in both baseline runs.

I plan to split the cards between **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. I have yet to measure [how the two models perform together](investigations/06-sharing-galactus.md#the-next-pair). [NemoChonk Nano](results/lab-notebook/2026-12-21-gufo-nano.md) is the smaller model I loaded on SilverSurfer.

## Methods and evidence

The [unsuccessful approaches](takeaways/refuted-hypotheses.md) include settings that slowed the model and those that prevented it from loading. The [measurement guide](results/methodology.md) explains the controls. The [reproduction guide](REPRODUCE.md) links the [experiment scripts](experiments/README.md), [patches](patches/README.md) and the procedures for particular builds. The [data tables](results/data/), [original captures](results/raw-logs/) and [reference notes](results/reference-notes/README.md) supply the supporting material.

Code in `patches/` and `experiments/` is MIT-licensed. Authored text and data are CC BY 4.0. Third-party snapshots retain their own licenses. See [Licensing](LICENSING.md). This project is independent of AMD, llama.cpp and the model vendors.
