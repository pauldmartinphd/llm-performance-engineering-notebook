# LLM Performance Engineering Notebook

We measure how fast large language models run when some of their weights must stay in system RAM. Most of the tests use Galactus, a four-GPU AMD server.

## Contents

| Section | Content |
|---|---|
| [Results by Model](results/README.md) | Measurements across Galactus and other machines |
| [Lab Notebook](results/lab-notebook/README.md) | Dated experiments and results |
| [Experiments](investigations/README.md) | Connected accounts of the tests and decisions |
| [Findings](takeaways/general-principles.md) | Measured gains and limitations |

## Open-Weight Model Results

The Galactus rows use Project Maya on Radeon Pro V620 GPUs. The MacBook run reports an engine selection of `Auto`. All rates are in tokens/s.

| Model | Tested setup | Short decode | Prefill at 32K | Decode after 32K |
|---|---|---:|---:|---:|
| [GLM-5.3-Flash](results/glm-5.3-flash.md) | 2 V620s, `UD-Q4_K_XL`, MTP, INT8 streaming KV for the 32K run | 21.5 mean (FP16 KV) | 292.0 mean | 22.1 mean |
| [DeepSeek-V4.1-Flash-1017](results/deepseek-v4.1-flash.md) | 2 V620s, `UD-Q8_K_XL`, DSpark, FP16-output prefill for the 32K run | 29.0 mean | 589.70 median | 28.60 median |
| [GLM-5.3 (full)](results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md) | 4 V620s, `UD-Q4_K_XL`, MTP, tuned layer split and expert profile | 8.9 median | 100.01 | 6.10 |
| [Qwen4-35B-A3B](results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) | MacBook, `oQ8e-mtp`, Code (Python) | 73.0 (1K prompt) | 652.5 | 52.6 |

The Galactus short decode figures come from separate built-in benchmarks. The two Flash runs used 32K prompt targets. Full GLM used one exact 32,768-token input. The MacBook rates come from one single-request sweep. The runs used different prompts, software, and hardware. Answer quality at these settings remains unmeasured. [GLM-Flash KV test](results/lab-notebook/2026-11-09-glm-flash-kv-cache.md) · [DeepSeek prefill test](results/lab-notebook/2026-11-09-deepseek-fp16-prefill.md)

The November 10 setup hosted DeepSeek on GPUs 0–1 and GLM-Flash on GPUs 2–3. The December retest used all four GPUs for full GLM-5.3, raising 8K prefill from 44 to 96 tokens/s on Maya v1.1.93. All three configurations requested a 1,048,576-token capacity. The full-model retest completed a fresh 131,072-token prompt at 85.90 tokens/s. [November deployment](results/lab-notebook/2026-11-10-maya-dual-model-production.md) · [December retest](results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md)

On the MacBook, Qwen4 processed a 64K prompt at 586.9 tokens/s and generated at 48.5 tokens/s, with 40.0 GB of reported peak memory. The 8× batch reported 90.8 tokens/s generation and a 16.10-second average wait to first token. [Full MacBook results](results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md)

## Purpose

Some of the models exceed the combined memory of all four GPUs. Reading weights from system RAM can limit how quickly the engine processes a prompt or generates the next token.

A mixture-of-experts model uses a subset of its expert networks for each token. Galactus can keep the full set in system RAM and cache frequently used experts on the GPUs.

We measure prompt reading and answer generation separately. A model that writes quickly may still take minutes to read a long input. We also distinguish a model's configured context limit from the prompt lengths we have actually tested.

## Experimental History

The main machine is **Galactus**, an EPYC 7713 server with eight-channel DDR4 and four Radeon Pro V620 GPUs. It had 1 TB of RAM during the July work and 2 TB from August onward. The [hardware notes](hardware/README.md) give the configurations and changes.

We measured memory bandwidth and benchmarked five models under the same settings.

The July GLM-5.2 investigation found two prefill problems: tests had used a smaller effective batch than intended, and the scheduler concentrated offloaded work while waiting on routing information. A combined patch improved the tested prefill rate by 13.7%. Spreading the work alone did not produce that gain.

We later combined AMD and model-support work in an experimental fork called llamda. Its revision-identified benchmarks were nearly the same as upstream llama.cpp. We kept the work as an experiment and withdrew the performance announcement.

On October 23, Project Maya generated 31.6 tokens/s with GLM-5.3-Flash and 29.3 tokens/s with DeepSeek-V4.1-Flash in separate four-GPU tests. The later tests focused on long prompts, expert-cache memory, precision settings, and dividing the four GPUs between two models. Separate notebook branches cover oMLX on an M2 Max laptop and Gufo on a Ryzen AI Max+ laptop.

## Supporting Material

The [results index](results/README.md) collects the model measurements. The [measurement guide](results/methodology.md) explains the terms and controls; the [reproduction guide](REPRODUCE.md) links the recorded procedures. [Data tables](results/data/), [raw captures](results/raw-logs/), and [source notes](results/reference-notes/README.md) preserve the details behind the accounts.

The [unsuccessful approaches](takeaways/refuted-hypotheses.md) include settings that reduced throughput or prevented a model from loading.

Code in `patches/` and `experiments/` is MIT-licensed. Authored text and data are CC BY 4.0; third-party snapshots retain their own licenses. Licensing details are in [LICENSING.md](LICENSING.md). This project is not affiliated with AMD, llama.cpp, or a model vendor.
