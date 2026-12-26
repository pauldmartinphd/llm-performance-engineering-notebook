# 6. Sharing Galactus between two models

[Previous: long prompts](05-tuning-long-prompts.md) · [Investigations](README.md) · [Next: other machines](07-other-local-machines.md)

I wanted to determine whether I could obtain comparable assistance in less time by routing requests among several smaller models. Switching between models on Galactus required loading hundreds of gigabytes of weights. Keeping two models resident eliminated the need to reload either model between requests.

By late October I could run GLM-5.3-Flash and DeepSeek 1017 individually on all four V620s. I measured each model with fewer cards before configuring the two services. Both services still shared the CPU cores and memory channels, so the individual benchmarks could not establish how the models would perform under concurrent load.

## Single-GPU Performance

The [November 2 matrix](../results/lab-notebook/2026-11-02-maya-gpu-cache-matrix.md) tested one and four GPUs, with several requested cache budgets. I kept the dense computation on the GPU and changed how much memory could hold routed experts.

I first compared one and four cards with the full cache allocation.

| Model | GPUs | Built-in mean generation | Fresh prefill at the 64K target |
|---|---:|---:|---:|
| DeepSeek-V4.1-Flash | 4 | 32.1 | 483.4 |
| DeepSeek-V4.1-Flash | 1 | 22.2 | 316.2 |
| GLM-5.3-Flash | 4 | 31.8 | 351.2 |
| GLM-5.3-Flash | 1 | 12.1 | 169.6 |

All rates are in tokens/s. I measured generation with a short benchmark. For prefill I sent a fresh request with a 64K prompt target. The full matrix includes the repetitions with the prompt in the cache.

In several cases I saw little change in fresh prefill when I reduced the cache budget. I had increased the amount of memory reserved for other uses, so I could not assume that I had halved the cache. Even with the expert cache set to zero, the model still used GPU memory. On a single GPU, GLM failed to load with the reduced budget and the run ended before I could try zero.

The next useful compromise was two GPUs per model.

## DeepSeek on Two GPUs

The November 9 built-in benchmark on GPUs 0 and 1 measured **29.0 tokens/s mean generation**, with 327 tokens/s at 8K prefill. That made the split promising. It preserved useful generation speed while freeing the other pair for GLM.

When I later requested TP4, the log showed that the engine had used TP2. The benchmark script excluded those rows from the TP4 results.

The [later FP16-output prefill test](05-tuning-long-prompts.md#deepseek-fp16-output-prefill) increased the observed prompt-reading rates. It did not change the named Q8 model weights.

## Full GLM-5.3 Placement

Before settling on Flash, I tested the much larger full GLM-5.3 UD-Q4_K_XL export on all four cards. The first configuration failed to load. Automatic placement later put almost all of the costly layers on the final two cards, leaving the first pair nearly empty. That run generated at only 3.6–4.3 tokens/s and stalled before completing prefill.

A manual split first failed because it began a part at a layer that shared the previous layer's attention indexer. After moving the boundaries to legal layers, the benchmark completed at **6.7 tokens/s mean generation**, with **47 tokens/s at 8K prefill**.

The [full-model record](../results/lab-notebook/2026-11-09-full-glm53-placement.md) preserves the loading diagnostics and every result. At 47 tokens/s I would have waited nearly three minutes for the model to read an 8K prompt. I went back to Flash for interactive use and returned to the full model in December.

## GLM-Flash Reserve Memory

Flash on GPUs 2 and 3 began at 18.7 tokens/s mean generation. It used native MTP and a 3072 MB reserve on each card. Reducing the reserve to 1024 MB produced **21.5 tokens/s** in the next built-in run. The 8K prefill rate stayed at 234 tokens/s.

More memory could now hold experts, which is a plausible reason for the gain. With one run per setting, placement and warm-up could also contribute. I kept the smaller reserve because it loaded successfully and gave a favorable result. A speculative-cancellation test was slower, so I did not carry that option forward.

The [reserve and MTP entry](../results/lab-notebook/2026-11-09-glm-flash-reserve-and-speculation.md) gives the three individual answer rates and the log confirming that MTP was active. The [long-prompt tests](05-tuning-long-prompts.md#glm-flash-chunk-size) then selected 8K effective chunks.

## INT8 KV Cache

The KV cache stores attention state from earlier tokens. Reducing its precision can save memory. It does not change the precision of the model's stored weights.

I compared FP16 and INT8 KV with the same Q4 model, two GPUs, native MTP, and 8K effective chunks. Across the two repetitions at each prompt length, INT8 showed about **11–13% higher average generation throughput**. Fresh long-prefill rates stayed near **292 tokens/s** at 32K and 64K targets, slightly below the paired FP16 control.

In the [KV comparison](../results/lab-notebook/2026-11-09-glm-flash-kv-cache.md) the generation rates varied considerably from one short answer to the next. I kept the FP16 configuration in case I needed it. I had yet to compare the answers or to fill the context window.

## Deployment

On November 10 I had both services running on Galactus.

| Service | Physical GPUs | Port | Selected settings |
|---|---|---:|---|
| DeepSeek-V4.1-Flash-1017 UD-Q8_K_XL | 0, 1 | 8081 | TP2, DSpark, FP16-output prefill, 32K chunks, 800 MiB ring |
| GLM-5.3-Flash UD-Q4_K_XL | 2, 3 | 8082 | Native MTP, INT8 streaming KV, 8K effective chunks |

I set the context limit to 1,048,576 tokens and reserved about 1 GB per GPU for each service. The [November record](../results/lab-notebook/2026-11-10-maya-dual-model-production.md) gives the settings and identifies which configuration files I retained.

In separate two-GPU tuning runs, DeepSeek averaged 29.0 generated tokens/s and GLM averaged 21.5. I could now leave both models loaded. I still had to measure how quickly they could answer simultaneous requests, how well they answered them and how much context I could actually use.

The next problem was particularly interesting to me as a privacy researcher. Once I gave either model access to a terminal, a document collection or a search engine, what it could do with my data depended in large part on [the software that executed its requests](../results/lab-notebook/2026-11-04-to-08-harness-tools-and-isolation.md).

## Terminal and Document Services

On November 11, I added an [Open Terminal environment in CT 104](../results/lab-notebook/2026-11-11-openwebui-terminal.md) and [Docling in CT 105](../results/lab-notebook/2026-11-11-to-15-docling-and-retrieval.md), leaving Open WebUI and both Maya models together in CT 100. The terminal returned shell output as its own non-root user, and the Docling log captured one CPU conversion in 31.04 seconds. I did not time Maya while either service was busy.

The [service and access tests](../results/lab-notebook/2026-11-11-openwebui-services-and-access.md) found that firewall rules were initially inactive because network-interface flags were missing. After correcting the flags and the missing Docling rules file, permitted service requests worked and the tested denied paths stopped responding. Maya startup moved to the selected systemd arrangement, while direct model access remained on ports 8081 and 8082. Open WebUI HTTPS through Caddy was reported working.

The selected retrieval setup combined Qwen3-Embedding-0.6B, BGE reranking, hybrid search, and token-based chunks. I found the answers useful, although I neither verified the rebuilt index nor tested each component separately. The file converted after the Docling timeout-setting change, and selecting Open Terminal beneath the chat prompt exposed the working context needed to download the generated presentation. Private document names and contents are omitted.

The separate [Hermes setup](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md) prepared direct Maya provider connections for the Mac agent and assigned smaller auxiliary tasks to local Qwen. Both endpoints advertised 1,048,576 tokens. I did not send a prompt of that length or measure how much time Open WebUI added to a request.

## Per-Question Reasoning Effort

On [November 14–15](../results/lab-notebook/2026-11-15-openwebui-reasoning-effort.md) I added a Thinking menu to each model in Open WebUI. For DeepSeek I selected Off, Low, Medium, High and Max. For GLM I omitted Medium. I intended Open WebUI to send `reasoning_effort` with the Chat Completions request. I did not retain the settings export or a trace of the request to the server.

DeepSeek generated tokens faster but also used more of them. On one research task it consulted roughly 40–50 websites. To compare the time required to answer a question, I would need to give both models the same sources and check the answers against the same criteria.

## December Full-Model Retest

I [returned to full GLM-5.3](../results/glm-5.3.md) on all four V620s after updating Maya to v1.1.93. I pipelined prompt processing across the cards and tuned the shared CPU pool and the GPU expert cache. With those changes, 8K prefill rose from 44 to 96 tokens/s and median decode rose from 7.2 to 8.9. I had about 1 GiB of VRAM left on each GPU and kept the remaining experts in system RAM. In the [December tests](../results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md) I processed fresh prompts through 128K with the context limit set to 1M.

## The next pair

In [December](../results/lab-notebook/2026-12-16-deepseek-1214.md) I used all four cards to test DeepSeek 1214. The `tp2` case read the 8K prompt at 353 tokens/s. The two baselines each measured 169 tokens/s. The label describes the intended degree of tensor parallelism. All six runs listed four GPUs.

I now plan to divide the cards between **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. Even with DeepSeek's two Engram tables in system RAM, its remaining weights alone exceed the combined memory of the four GPUs. The [memory estimate](../results/reference-notes/2026-12-model-selection.md#deepseek-1214-and-nemochonk-flash) explains why I expect the two services to compete for host bandwidth.

I would first time each model by itself on its assigned cards. I would then repeat the same requests together, staggering the starts so that one model is generating while the other reads a long prompt. That is the delay I am likely to notice when one agent asks the other to check a result. I have yet to measure this pairing or settle on the card assignments.

Running the second model on [another machine](07-other-local-machines.md) would give it independent memory bandwidth. The resulting comparison would also have to account for the cost of transferring the request and its context between machines.
