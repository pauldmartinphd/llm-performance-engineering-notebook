# Which models are worth running locally?

[Reference notes](README.md) · [Results by model](../Test%20Results/Models/README.md) · [Galactus](../Model%20Hosting/Machines/galactus/README.md)

**November 26–December 25, 2026.** I started by looking for open models to handle tasks that I would otherwise give to a general purpose language model. A list sorted by download count presented an immediate problem. A model available throughout the reporting period had considerably more opportunity to accumulate downloads than one released two days earlier. A count for a newly published quantization could also make an old model appear new.

For each candidate I would record when the underlying model was released, when the particular files were published, the interval covered by the download count and the revision I tested. Downloads per day over that interval give some indication of adoption. I would still need to measure the work the model could do on the machine where I intended to use it.

## Specialized models

These were candidates from the November discussion. The last column describes how I would compare them.

| Task | Candidates | Comparison |
|---|---|---|
| Translation | Hy-MT3, PLaMo 3 Translate | Check terminology and omissions on the same technical passages in each language pair. |
| Reading scanned documents | PP-OCRv6, PaddleOCR-VL-1.6, GLM-OCR, Chandra | Count errors in names, numbers, table cells and page references. Include handwriting. |
| Transcription | Qwen3-ASR, Nemotron 3.5 Transcribe, VibeVoice-ASR | Compare transcription errors and elapsed time for short dictation and long recordings. |
| Identifying speakers | Nemotron 3 Diarization, pyannote Community-1, WeSpeaker, ECAPA-TDNN | Score speaker changes separately from matching a segment to a known speaker. |
| Speech synthesis | VoxCPM2, Qwen3-TTS, Phonon, Kokoro | Measure delay before speech starts and errors reading technical terms. |
| Document retrieval | Qwen3-Embedding, EmbeddingGemma, Qwen3-Reranker, GLiNER2 | Measure how often the correct page survives retrieval and reranking. Evaluate entity extraction separately. |
| Medical text and images | LingSante 3.1 Flash and Air VL, MedGemma 2 26B-A4B, MedASR | Keep text, image and transcription tasks separate. No clinical evaluation was performed. |
| Authorship detection and editing | Mesmer detector, Smaug and other rewriting models | Check false positives on known human writing and factual changes introduced by editing. |

The December 15 selection was MedGemma 2 `UD-Q8_K_XL` with a separate projector, along with Qwen4-35B-A3B `UD-Q8_K_XL`. The [storage inventory](../Test%20Results/Raw%20Data/2026-12-local-inference/README.md#galactus-model-storage) later showed 28G and 59G in the respective directories. A directory listing cannot identify the precision of every file or establish that either model ran. The [MacBook Qwen4 benchmark](../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) used a different export.

The selection problem looks rather different when I [divide up a research task](../Model%20Hosting/Agents/Model%20Routing.md#citation-retrieval). The fastest useful browser might be a very small model that reliably locates a source and returns the correct link. I could then give a scanned page to a model that handles tables and footnotes well. I would want to measure how often the right evidence survived those steps before deciding which model should interpret it.

## Selecting the checkpoint

The December survey included Muse Spark Open, Muse Glimmer 1.5, Inkling, Amazon Ergo and Perplexity Hydra 1 Flash. I would distinguish the weights I could obtain from a hosted model with a related name. In particular, the discussions gave conflicting accounts of the relationship between Muse Spark Open and the hosted Spark releases. I would identify the checkpoint, license, post-training information and available engine before using a published score in a comparison. A difference in scores would tell me little about why the models differed.

For the proposed downloads on Galactus I had limited the selection to Unsloth GGUF files. A proposed command or another publisher's conversion is insufficient evidence that I obtained that model. The same distinction applies to the Kimi K3 directory and the proposed K3.1 Pro experiments.

## DeepSeek 1214 and NemoChonk Flash

I plan to divide the four V620s between **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. The smaller [NemoChonk Nano](../Lab%20Log/2026-12-21-gufo-nano.md) ran on SilverSurfer. The [November arrangement](../Lab%20Log/2026-11-10-maya-dual-model-production.md) paired DeepSeek 1017 with GLM-5.3-Flash. I have yet to measure the new pair.

The [DeepSeek pack inspection](../Lab%20Log/2026-12-16-deepseek-1214.md) makes it possible to check the order of magnitude of the memory requirement. Of the 508.4 GB of files, about 202.76 GB consisted of two Engram tables. Even with both tables in system RAM, the remaining 305.64 GB amounts to about 284.7 GiB. The December discussion estimated another 223.2 GiB for a Flash `Q8_0-MXFP4` export. Using that estimate, the two sets of weights alone would require about 508 GiB if all of them were to reside on the GPUs, which together provide about 120 GiB.

The question is how much traffic the two models generate when their experts share the same memory channels. I would measure each model on its assigned cards, repeat the requests concurrently and record the change in time to first token and generation rate for each. The estimate omits caches, temporary buffers and any additional host copies. It establishes neither a working split nor a preferred assignment of card numbers.

## Kimi as a reviewer

I also considered dedicating Galactus to Kimi and moving DeepSeek elsewhere. I was interested in Q4 or higher precision, with frequently used experts cached across the four cards, concurrent CPU and GPU execution, grouped expert work during prefill and a separate test of DSpark. The December discussion identified several places to investigate.

| Lead in the December notes | What I would need to verify on Galactus |
|---|---|
| [FastLLM ROCm branch](https://github.com/ztxz16/fastllm/tree/rocm) | Can it load the selected export on gfx1030, and do CPU and GPU experts overlap during generation as well as prefill? |
| [Colibri](https://github.com/JustVugg/colibri) | Can the expert placement scheme use four devices, and what does it transfer for each batch? |
| [Maya K3.1 proposal](https://github.com/mw00/project-maya/pull/962) | Does the implementation have a usable HIP path? A CUDA result would leave this open. |
| [Moonshine](https://github.com/outerreaches/moonshine) | How many distinct experts does a prompt activate, and how does that change with batch size? Moonshot AI is the model developer. |

The estimate of 40–80 prefill tokens/s used routing observations for another checkpoint as a proxy. At those assumed rates it would take **6.8 to 13.7 minutes** just to read 32,768 tokens. This calculation illustrates why I would send a reviewer a specific question, the relevant passages and the competing explanations. I have no K3 timing on Galactus. I excluded the speculative 6–10 tokens/s generation estimate that the discussion subsequently withdrew.

The December 25 comparison added Mistral 5 Flash to the discussion of DeepSeek, GLM-5.4 and Kimi K3.1 Pro. Their relative order changed with the task. For my purposes I would compare the models on the same documents, first with the evidence supplied and then with search enabled. This would separate the ability to interpret a passage from the ability to locate it. Neither an aggregate index nor a closed-book recall score answers both questions.

## Sources

I combined *Model Recommendations* (November 26), *Download Qwen4 Model* (December 15), *Open Models Summary* (December 18–22) and the selection discussion in *Proxmox Model Storage Migration*. The two exports of *Kimi Engine for Galactus* cover one conversation. The later export includes the December 25 Mistral comparison. The model lists, external comparisons and engine leads are dated research notes. The linked lab entries identify the local observations.
