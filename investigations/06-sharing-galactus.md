# 6. Dual-Model Deployment

[Previous: long prompts](05-tuning-long-prompts.md) · [Experiments](README.md) · [Next: other machines](07-other-local-machines.md)

## Objective

By late October, both GLM-Flash and DeepSeek worked well when they could use all four V620s. We wanted to keep both available without loading a different model each time we switched tasks. How much speed would we lose by giving each model fewer GPUs?

There are two different goals here. Keeping both services resident avoids some switching work. Generating from both at the same time also requires them to share CPU cores and memory bandwidth. Our immediate goal was the first. The notebook does not contain a controlled test of overlapping requests to the final two-model setup.

## Single-GPU Performance

The [November 2 matrix](../results/lab-notebook/2026-11-02-maya-gpu-cache-matrix.md) tested one and four GPUs, with several requested cache budgets. We kept the dense computation on the GPU and changed how much memory could hold routed experts.

The full-allocation comparisons showed a substantial tradeoff:

| Model | GPUs | Built-in mean generation | Fresh prefill at the 64K target |
|---|---:|---:|---:|
| DeepSeek-V4.1-Flash | 4 | 32.1 | 483.4 |
| DeepSeek-V4.1-Flash | 1 | 22.2 | 316.2 |
| GLM-5.3-Flash | 4 | 31.8 | 351.2 |
| GLM-5.3-Flash | 1 | 12.1 | 169.6 |

Rates are tokens/s. The short generation benchmark and long-prefill requests are separate workloads. The full matrix retains all variants and cached repetitions, rather than only these four rows.

A reduced cache budget barely changed fresh prefill in several cases. That did not prove cache size was irrelevant: “reduced” increased the reserved memory rather than enforcing exactly half the cache, and “zero” did not mean zero total GPU memory. The single-GPU reduced GLM case failed while loading, ending the run before its zero-cache case.

The next useful compromise was two GPUs per model.

## DeepSeek on Two GPUs

The November 9 built-in benchmark on GPUs 0 and 1 measured **29.0 tokens/s mean generation**, with 327 tokens/s at 8K prefill. That made the split promising. It preserved useful generation speed while freeing the other pair for GLM.

Requested TP4 did not activate in the later sweep. The engine used TP2 and the runner excluded the rows from TP4 results. We retained the measured two-GPU layout rather than claiming four-way parallelism from a requested flag.

The [later FP16-output prefill test](05-tuning-long-prompts.md#deepseeks-fp16-output-route-was-a-larger-later-improvement) increased the observed prompt-reading rates. It did not change the named Q8 model weights.

## Full GLM-5.3 Placement

Before settling on Flash, we tested the much larger full GLM-5.3 UD-Q4_K_XL export on all four cards. The first configuration failed to load. Automatic placement later put almost all of the costly layers on the final two cards, leaving the first pair nearly empty. That run generated at only 3.6–4.3 tokens/s and stalled before completing prefill.

A manual split first failed because it began a part at a layer that shared the previous layer's attention indexer. After moving the boundaries to legal layers, the benchmark completed at **6.7 tokens/s mean generation**, with **47 tokens/s at 8K prefill**.

The [full-model record](../results/lab-notebook/2026-11-09-full-glm53-placement.md) preserves the loading diagnostics and every result. We judged that setup too slow for the intended interactive use and stopped its remaining tuning. This was a decision about the tested implementation and configuration, not a claim that the full model could never run better.

## GLM-Flash Reserve Memory

Flash on GPUs 2 and 3 began at 18.7 tokens/s mean generation. It used native MTP and a 3072 MB reserve on each card. Reducing the reserve to 1024 MB produced **21.5 tokens/s** in the next built-in run. The 8K prefill rate stayed at 234 tokens/s.

More memory could now hold experts, which is a plausible reason for the gain. With one run per setting, placement and warm-up could also contribute. We kept the smaller reserve because it loaded successfully and gave a favorable result. A speculative-cancellation test was slower, so we did not carry that option forward.

The [reserve and MTP entry](../results/lab-notebook/2026-11-09-glm-flash-reserve-and-speculation.md) gives the three individual answer rates and the log confirming that MTP was active. The [long-prompt tests](05-tuning-long-prompts.md#glm-flash-needed-a-different-chunk-size) then selected 8K effective chunks.

## INT8 KV Cache

The KV cache stores attention state from earlier tokens. Reducing its precision can save memory. It does not change the precision of the model's stored weights.

We compared FP16 and INT8 KV with the same Q4 model, two GPUs, native MTP, and 8K effective chunks. Across the two repetitions at each prompt length, INT8 showed about **11–13% higher average generation throughput**. Fresh long-prefill rates stayed near **292 tokens/s** at 32K and 64K targets, slightly below the paired FP16 control.

The [KV comparison](../results/lab-notebook/2026-11-09-glm-flash-kv-cache.md) also shows large variation between short decode samples. We treated the result as support for the operating choice, not a precise universal speedup. We kept an FP16 fallback. No local quality-equivalence test or full-capacity context test was supplied.

## Deployment

By November 10 we reported both services hosted on Galactus:

| Service | Physical GPUs | Port | Selected settings |
|---|---|---:|---|
| DeepSeek-V4.1-Flash-1017 UD-Q8_K_XL | 0, 1 | 8081 | TP2, DSpark, FP16-output prefill, 32K chunks, 800 MiB ring |
| GLM-5.3-Flash UD-Q4_K_XL | 2, 3 | 8082 | Native MTP, INT8 streaming KV, 8K effective chunks |

Both configs request a 1,048,576-token ceiling and roughly 1 GB of reserve per GPU. That ceiling was not measured end to end. The [deployment record](../results/lab-notebook/2026-11-10-maya-dual-model-production.md) distinguishes the reported operating state, retained experimental configs, and production filenames requested in the conversation.

With two GPUs per service, both models stay loaded. In separate two-GPU tuning runs, DeepSeek averaged 29.0 generated tokens/s and GLM averaged 21.5. Throughput while both generate, performance at the configured context limit, and the effect of these settings on answer quality remain unmeasured.

## Terminal and Document Services

On November 11, I added an [Open Terminal environment in CT 104](../results/lab-notebook/2026-11-11-openwebui-terminal.md) and [Docling in CT 105](../results/lab-notebook/2026-11-11-to-15-docling-and-retrieval.md), leaving Open WebUI and both Maya models together in CT 100. The terminal returned shell output as its own non-root user, and the Docling log captured one CPU conversion in 31.04 seconds. Separate container limits did not establish that these services could run without affecting Maya's throughput; that contention remains unmeasured.

The [service and access tests](../results/lab-notebook/2026-11-11-openwebui-services-and-access.md) found that firewall rules were initially inactive because network-interface flags were missing. After correcting the flags and the missing Docling rules file, permitted service requests worked and the tested denied paths stopped responding. Maya startup moved to the selected systemd arrangement, while direct model access remained on ports 8081 and 8082. Open WebUI HTTPS through Caddy was reported working.

The selected retrieval setup combined Qwen3-Embedding-0.6B, BGE reranking, hybrid search, and token-based chunks. I reported useful document answers, but no component-level quality comparison or reindex readback was supplied. Two later problems were resolved by user follow-up: the file converted after the Docling timeout-setting change, and selecting Open Terminal beneath the chat prompt exposed the working context needed to download the generated presentation. Private document names and contents are omitted.

The separate [Hermes setup](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md) prepared direct Maya provider connections for the Mac agent and assigned smaller auxiliary tasks to local Qwen. Endpoint discovery advertised 1,048,576 tokens for both Maya models; it did not test full-context inference or measure the overhead of routing through Open WebUI.

## Per-Question Reasoning Effort

The [November 14–15 Open WebUI discussion](../results/lab-notebook/2026-11-15-openwebui-reasoning-effort.md) compared research usage and added a Thinking menu to each model through Model Controls. DeepSeek's menu used Off, Low, Medium, High, and Max; GLM's used Off, Low, High, and Max, sending `reasoning_effort` through the intended Chat Completions connection. I confirmed completion of the setup, though no settings export or server request trace was retained.

DeepSeek generated individual tokens faster in the reported comparison but used more tokens while researching roughly 40–50 websites. The tasks therefore differed in research scope. This observation does not change the controlled serving measurements above, and the interface change does not establish a new thinking-token budget or a quality-equivalent efficiency gain.

## December Full-Model Retest

We returned to full GLM-5.3 on all four V620s after updating Maya to v1.1.93. A valid layer split allowed the first run to complete, but it took about three minutes to read 8K tokens. We pipelined prefill across the cards and tuned the shared CPU pool and the GPU expert cache. With the retained settings, 8K prefill rose from 44 to 96 tokens/s and median decode rose from 7.2 to 8.9. The fit leaves about 1 GiB of VRAM free on each GPU and uses RAM for the remaining experts. The standalone run validated fresh prompts through 128K with 1M configured context. [December full-model record](../results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md)
