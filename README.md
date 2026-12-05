# LLM Performance Engineering Notebook

We measure how fast large language models run when some of their weights must stay in system RAM. Most of the tests use Galactus, a four-GPU AMD server.

## Contents

| Section | Content |
|---|---|
| [Lab Notebook](results/lab-notebook/README.md) | Dated experiments and results |
| [Experiments](investigations/README.md) | Connected accounts of the tests and decisions |
| [Findings](takeaways/general-principles.md) | Measured gains and limitations |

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

## November Dual-Model Configuration

As reported on November 10, 2026, we host two Maya services:

| Service | GPUs | Selected configuration |
|---|---|---|
| DeepSeek-V4.1-Flash-1017 | 0–1 | UD-Q8_K_XL weights, DSpark, FP16-output prefill |
| GLM-5.3-Flash | 2–3 | UD-Q4_K_XL weights, native MTP, INT8 streaming KV |

The [deployment record](results/lab-notebook/2026-11-10-maya-dual-model-production.md) gives the settings for each model. We timed them separately and tested prompts shorter than the configured one-million-token limit. Answer quality at the selected precision settings remains unmeasured.

## December Full GLM-5.3 Retest

On December 3–4, we fitted full GLM-5.3 UD-Q4_K_XL across all four V620s on Maya v1.1.93, with system RAM holding the remaining experts. The selected configuration reached **8.9 tokens/s median decode** and **96 tokens/s at 8K prefill**. It retained a 1,048,576-token configured capacity and completed a fresh 131,072-token prompt at **85.90 tokens/s**. The record documents the standalone benchmark and the settings selected for serving. [December retest](results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md)

## Supporting Material

The [results index](results/README.md) collects the model measurements. The [measurement guide](results/methodology.md) explains the terms and controls; the [reproduction guide](REPRODUCE.md) links the recorded procedures. [Data tables](results/data/), [raw captures](results/raw-logs/), and [source notes](results/reference-notes/README.md) preserve the details behind the accounts.

The [unsuccessful approaches](takeaways/refuted-hypotheses.md) include settings that reduced throughput or prevented a model from loading.

Code in `patches/` and `experiments/` is MIT-licensed. Authored text and data are CC BY 4.0; third-party snapshots retain their own licenses. Licensing details are in [LICENSING.md](LICENSING.md). This project is not affiliated with AMD, llama.cpp, or a model vendor.
