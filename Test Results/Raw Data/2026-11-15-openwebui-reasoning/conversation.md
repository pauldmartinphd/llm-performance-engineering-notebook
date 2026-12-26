# Compare Model Speed Tokens

**User:** Anonymous
**Created:** 11/14/2026 16:13:52
**Updated:** 11/15/2026 22:17:54
**Exported:** 11/15/2026 22:18:29
**Link:** [https://chatgpt.com/c/6af8cf10-2648-83e9-8710-6c28bda48c2b](https://chatgpt.com/c/6af8cf10-2648-83e9-8710-6c28bda48c2b)

## Prompt:
11/14/2026, 4:14:09 PM

[Attachment: image 1 — image not included; signed retrieval URL omitted]

[Attachment: image 2 — image not included; signed retrieval URL omitted]

Which answer was faster/used fewer tokens

## Response:
11/14/2026, 4:14:11 PM · gpt-6-thinking

**GLM-5.3-Flash was faster and used substantially fewer tokens** than DeepSeek-V4.1-Flash.

## Comparison

| Metric | GLM-5.3-Flash | DeepSeek-V4.1-Flash |
|--------|--------|--------|
| Prompt tokens | **25,600** | 65,196 |
| Completion tokens | **3,311** | 6,950 |
| Total tokens (reported) | **137,841** | 950,644 |
| Input tokens (cumulative) | **116,579** | 899,308 |
| Output tokens (cumulative) | **21,262** | 51,336 |
| Prompt processing speed | **240.4 tok/s** | 194.8 tok/s |
| Generation speed (reported) | 19.2 tok/s | **22.3 tok/s** |
| Predicted generation time | **172.4 seconds** | 311.2 seconds |
| Prompt processing time | 70.9 seconds | **9.1 seconds** |

## Key findings

- **Generation time\:** GLM was approximately 1.81× faster (172 vs. 311 seconds).
- **Completion tokens\:** GLM generated 52.4% fewer tokens.
- **Total reported tokens\:** GLM used 85.5% fewer tokens, although the large difference in cumulative input tokens suggests the two requests had different context or accounting behavior.
- **Generation throughput\:** DeepSeek was actually 16% faster per generated token (22.3 vs. 19.2 tok/s).
- **Prompt processing\:** DeepSeek reported much less time despite processing more prompt tokens, likely reflecting cache effects.

### Important distinction

The `total_tokens` and `input_tokens` values do not represent just the visible final answers. They appear to include additional processing, potentially multiple internal requests or tool interactions.

**Conclusion\:** GLM completed the generation phase considerably faster and generated fewer tokens. DeepSeek had slightly higher generation throughput but produced over twice as many completion tokens. The screenshots do not establish that both models performed an identical amount of work.

## Prompt:
11/14/2026, 4:14:44 PM

Is that commmon?

## Response:
11/14/2026, 4:14:54 PM · gpt-6-thinking

> **Searched 2 websites**
>
>
>
> Worked for 12s

Yes. **It is common for two LLMs to have substantially different token usage and response times on the same task**, particularly when comparing reasoning models.

However, your results show three distinct effects.

1\. **GLM-5.3-Flash was more concise.** It generated 3,311 completion tokens versus DeepSeek-V4.1-Flash's 6,950. A 2.1× difference is plausible even for models answering the same question.

2\. **DeepSeek generated tokens faster.** Its reported generation throughput was 22.3 tokens/s versus GLM's 19.2 tokens/s. GLM finished generating sooner because it generated fewer tokens, not because its decoding was faster.

3\. **The total token disparity is unusually large.** DeepSeek reports 950,644 total tokens versus GLM's 137,841, nearly a 7× difference. That is much more significant than the difference in their visible answers.

## One important finding about OpenWebUI

I checked OpenWebUI's documentation and found an explanation for the unusually large totals.

OpenWebUI intentionally reports\:

- `prompt_tokens` and `completion_tokens`\: the **final model call**\.
- `input_tokens`, `output_tokens`, and `total_tokens`\: **cumulative usage across model calls**, including tool-use rounds. \[[issue: llama.cpp timings merged into usage inflates input\_tokens total\_tokens and cached\_tokens · Issue \#28528](https://github.com/open-webui/open-webui/issues/28528?utm_source=chatgpt.com); [API Endpoints / Open WebUI](https://docs.openwebui.com/reference/api-endpoints/?utm_source=chatgpt.com)\]

Consequently, the 950,644 tokens reported for DeepSeek do not necessarily indicate a 950K-token context window. The model may have processed overlapping conversation history repeatedly during tool calls.

Your screenshots also show that both models were using web resources, so differences in tool-use behavior could explain much of the discrepancy.

**My interpretation\:** The 2× output-token difference is plausible and unsurprising. The 7× cumulative-token difference is worth investigating, but it is not evidence by itself that DeepSeek is inherently seven times less efficient.

For a meaningful comparison, I would run both models with the same prompt, identical context, and web/tools disabled, then compare generation speed, output tokens, and answer quality.

## Prompt:
11/14/2026, 4:15:26 PM

I mean compare the two models in published reports specificity

## Response:
11/14/2026, 4:15:29 PM · gpt-6-thinking

I’ll look for published benchmarks and technical reports comparing GLM-5.3-Flash and DeepSeek-V4.1-Flash, particularly output length, latency, and tool-use efficiency. I’ll distinguish direct comparisons from results that use different test conditions.

> **Searched 13 websites**
>
>
>
> Worked for 18s

Published comparisons of **DeepSeek-V4.1-Flash and GLM-5.3-Flash** broadly support your observation that DeepSeek is faster at generating individual tokens. They do **not yet establish** that DeepSeek routinely consumes twice as many output tokens or seven times as many cumulative tokens.

## 1\. Published performance comparisons

Sources: Artificial Analysis and an independent same-hardware test published on NVIDIA's developer forum.

| Metric | DeepSeek-V4.1-Flash | GLM-5.3-Flash |
|--------|--------|--------|
| Artificial Analysis output speed | **212 tok/s** | 46 tok/s |
| Artificial Analysis time to first token | **0.93 s** | 3.91 s |
| Same-hardware decode, six-language median | **66 tok/s** | 53 tok/s |
| Your measured output speed | **22.3 tok/s** | 19.2 tok/s |

\[[DeepSeek V4.1 Flash (Max) vs GLM-5.3-Flash: Model Comparison](https://artificialanalysis.ai/models/comparisons/deepseek-v4-1-flash-vs-glm-5-3-flash?utm_source=chatgpt.com); [GLM-5.3-Flash: 320B total parameters / 18B active - Page 46 - DGX Spark / GB10](https://forums.developer.nvidia.com/t/glm-5-3-flash-320b-total-parameters-18b-active/381350?page=46&utm_source=chatgpt.com)\]

The particularly relevant result is the independent test using two DGX Spark systems, identical prompts, and the same measurement methodology. DeepSeek generated approximately 25% more tokens per second than GLM, which is reasonably consistent with your approximately 16% advantage.

The Artificial Analysis API results show a much larger difference, but those reflect hosted inference systems rather than equal hardware.

## 2\. What published benchmarks say about token efficiency

Artificial Analysis reports **134,000 output tokens per benchmark task for GLM-5.3-Flash**, including approximately 103,000 reasoning tokens. However, its comparison page does not currently provide the corresponding DeepSeek-V4.1-Flash figure, so a direct ratio cannot be established. \[[DeepSeek V4.1 Flash (Max) vs GLM-5.3-Flash: Model Comparison](https://artificialanalysis.ai/models/comparisons/deepseek-v4-1-flash-vs-glm-5-3-flash?utm_source=chatgpt.com); [GLM-5.3-Flash - Intelligence, Performance &amp; Price Analysis](https://artificialanalysis.ai/models/glm-5-3-flash?utm_source=chatgpt.com)\]

A separate study of coding agents reports the following cumulative token consumption\:

| Test | DeepSeek-V4.1-Flash | GLM-5.3\* |
|--------|--------|--------|
| Full requirements | **8.76M** | 11.30M |
| Evolving requirements | **13.13M** | 20.11M |
| Evolving + completion | **20.49M** | 27.73M |

\*The study evaluated GLM-5.3, not GLM-5.3-Flash. These figures therefore cannot establish the relative efficiency of your exact two models. \[[Benchmarking Coding Agents under Evolving Requirements](https://borowiecki.dev/pdf/2610.35488?utm_source=chatgpt.com)\]

Interestingly, DeepSeek consumed fewer tokens in those tests. That runs counter to your observation, although the different GLM model prevents a direct conclusion.

## 3\. Model quality

Independent model comparisons also show that the models trade places across tasks rather than one consistently outperforming the other.

| Benchmark | DeepSeek | GLM-5.3-Flash |
|--------|--------|--------|
| Terminal-Bench 4.0 | 26.8% | **32.8%** |
| GDP.pdf | 12.8% | **15.4%** |
| HLE-Diamond | **19.1%** | 18.2% |
| AutomationBench-AA | **68.9%** | 60.4% |

\[[DeepSeek V4.1 Flash (Max) vs GLM-5.3-Flash: Model Comparison](https://artificialanalysis.ai/models/comparisons/deepseek-v4-1-flash-vs-glm-5-3-flash?utm_source=chatgpt.com)\]

Respan's aggregate comparison favors DeepSeek, particularly in reasoning and knowledge tasks, while giving GLM-5.3-Flash a slight advantage in agents. \[[DeepSeek V4.1 Flash vs GLM-5.3-Flash: benchmarks, price and context](https://www.respan.ai/models/compare/deepseek-v4-1-flash-vs-glm-5-3-flash?utm_source=chatgpt.com)\]

## Conclusion for your experiment

Published evidence suggests\:

- **DeepSeek generally decodes faster**, consistent with your measurements.
- **There is insufficient direct evidence that DeepSeek consistently uses more tokens** than GLM-5.3-Flash.
- Your nearly 7× difference in cumulative usage is not something I would currently attribute to inherent model efficiency.
- The difference could arise from more tool calls, repeated context processing, reasoning settings, or different model behavior during the task.

The most useful next measurement would be the **number of underlying LLM requests and tool calls** made by each model. With 899,308 cumulative input tokens for DeepSeek versus 116,579 for GLM, I suspect the substantial difference lies in repeated context processing, not simply longer answers.

That is a testable hypothesis, rather than a conclusion supported by the published benchmarks.

## Prompt:
11/14/2026, 4:16:49 PM

Look much harder for token efficiency comparisons

## Response:
11/14/2026, 4:16:54 PM · gpt-6-thinking

I’ll prioritize measurements of tokens consumed per completed task, including hidden reasoning and repeated tool-call context. I’ll also check whether comparisons use the exact Flash variants, since results for the larger GLM and DeepSeek models may not transfer.

> **Searched 10 websites**
>
>
>
> Worked for 57s

I found substantially better evidence, including **two direct comparisons of the exact models you are running**\. Both support your observation: DeepSeek-V4.1-Flash can consume considerably more tokens than GLM-5.3-Flash on comparable tasks.

More importantly, one independently published benchmark reports both cumulative input-token consumption and hidden reasoning tokens, making it particularly relevant to your OpenWebUI screenshots.

## 1\. TreasuryQA Bench - strongest independent evidence

The October 28, 2026 paper *TreasuryQA Bench: Can AI Agents Work an Archive of Scanned Financial Records?* evaluated 10 models on 70 document-retrieval questions, with three attempts per question.

Crucially, **DeepSeek-V4.1-Flash and GLM-5.3-Flash both used the Pi agent harness**, high reasoning effort, and the same task set. The models were served through different inference providers. \[[TreasuryQA Bench: Can AI Agents Work an Archive of Scanned Financial Records?](https://arxiv.cnoctave.top/pdf/2610.38924?utm_source=chatgpt.com); [TreasuryQA Bench: Can AI Agents Work an Archive of Scanned Financial Records?](https://arxiv.cnoctave.top/pdf/2610.38924?utm_source=chatgpt.com)\]

Mean usage per attempt, 210 attempts per model

| Metric | DeepSeek | GLM | DeepSeek / GLM |
|--------|--------|--------|--------|
| Total input + output | 13.84M | 6.56M | **2.11×** |
| Uncached input | 124,900 | 233,200 | 0.54× |
| Cached input | 13.61M | 6.30M | **2.16×** |
| Output tokens | 100,800 | 26,100 | **3.86×** |
| Reasoning tokens | 88,700 | 19,700 | **4.50×** |
| Non-reasoning output | 12,100 | 6,400 | **1.89×** |

Figures from Appendix G, Table 6. Totals are approximate because published values are rounded. \[[TreasuryQA Bench: Can AI Agents Work an Archive of Scanned Financial Records?](https://arxiv.cnoctave.top/pdf/2610.38924?utm_source=chatgpt.com)\]

Cumulative tokens per attempt

Generated tokens per attempt

The benchmark also measured quality\:

| Result | DeepSeek | GLM |
|--------|--------|--------|
| Questions solved per attempt | **37.1%** | 27.1% |
| Median tool calls | 67 | **60** |
| Median completion time | **8.8 min** | 12.8 min |

DeepSeek consumed more tokens but achieved greater accuracy and finished sooner. The paper does not establish whether DeepSeek's additional reasoning caused the quality improvement.

**This is strong evidence that the models can differ substantially in reasoning-token consumption even under the same harness and task conditions.**

Source: [TreasuryQA Bench, October 2026](https://arxiv.org/abs/2610.38924), particularly Figures 4 and Appendix G.

## 2\. FastMetal - identical prompts and similar visible answers

FastMetal published a direct comparison on September 10, 2026, using 43 prompts. Both models completed 39 of them, and the report compared those common completions under their default reasoning settings. \[[DeepSeek V4.1 Flash vs GLM 5.3 Flash: same answer, 12x the tokens](https://fastmetal.ai/blog/deepseek-v4-1-flash-vs-glm-5-3-flash?utm_source=chatgpt.com)\]

| Metric | DeepSeek | GLM |
|--------|--------|--------|
| Mean generated tokens | 3,524 | **2,084** |
| Mean visible answer length | 314 words | 297 words |
| Mean response time | 47.8 seconds | **47.0 seconds** |

DeepSeek generated **69% more tokens**, even though the visible answers were only about 6% longer.

The effect was not universal: DeepSeek used more output tokens on 25 of 39 prompts and fewer on 14.

The most extreme example was SQL optimization\:

SQL optimization: same prompt, output tokens

DeepSeek used **12.3× as many output tokens**, while generating a 451-word visible answer compared with GLM's 443 words.

The researchers subsequently disabled DeepSeek's reasoning on this task. DeepSeek still generated 1,673 tokens compared with GLM's 720 tokens at its low-effort setting, although the responses were not demonstrated to be equally good.

This is a smaller, provider-run evaluation rather than an independent academic study, and it did not grade answer quality.

Source: [FastMetal: DeepSeek V4.1 Flash vs GLM 5.3 Flash - Same Answer, 12× the Tokens](https://fastmetal.ai/blog/deepseek-v4-1-flash-vs-glm-5-3-flash)

## 3\. The DeepSeek checkpoint matters: October 17 update

I also found an important complication for your setup.

DeepSeek released **DeepSeek-V4.1-Flash-1017** on October 17, 2026, explicitly claiming shorter outputs and faster task completion than the original September release. \[[deepseek-ai/DeepSeek-V4.1-Flash-1017](https://huggingface.co/deepseek-ai/DeepSeek-V4.1-Flash-1017?local-app=vllm&utm_source=chatgpt.com); [Change Log](https://api-docs.deepseek.com/updates/?utm_source=chatgpt.com)\]

An independent provider, Lyceum, compared both checkpoints using the same coding prompt, with three trials per setting\:

| Configuration | Median output tokens |
|--------|--------|
| Original DeepSeek, default | 2,102 |
| Original DeepSeek, high reasoning | 1,231 |
| DeepSeek-1017, high reasoning | **616** |
| DeepSeek-1017, default | **354** |

At explicitly matched high reasoning effort, the new checkpoint used approximately **50% fewer output tokens**\.

This was a small experiment, not a comprehensive benchmark, but it supports DeepSeek's announcement. \[[DeepSeek V4.1 Flash 1017: what changed and how to switch](https://lyceum.technology/magazine/deepseek-v4-1-flash-1017-what-changed-and-how-to-switch/?utm_source=chatgpt.com); [Change Log](https://api-docs.deepseek.com/updates/?utm_source=chatgpt.com)\]

If your local DeepSeek-V4.1-Flash is the original September checkpoint, upgrading to the October 17 release may be worthwhile. The model identifier in OpenWebUI does not establish which weights you have loaded.

## 4\. Tokenization differences do not explain the discrepancy

Another independent local-inference comparison measured the tokenizers on identical input material.

It reported\:

- A conversational text: 61,149 DeepSeek tokens versus 83,571 GLM tokens.
- A synthetic prompt: approximately 3% more GLM tokens.
- DeepSeek's tokenizer was therefore more compact on the conversational sample. \[[GitHub - commdata2338/deepseek-v4.1-flash-1017-4x-rtx-pro-6000-benchmark: DeepSeek-V4.1-Flash-1017 on four RTX PRO 6000 Blackwell GPUs: the tests of the GLM-5.3-Flash paper on Karmic Kraken, the vLLM fork by local-inference-lab, with data, probes, and raw output.](https://github.com/commdata2338/deepseek-v4.1-flash-1017-4x-rtx-pro-6000-benchmark?utm_source=chatgpt.com)\]

This matters because raw token counts are not universally comparable across model families.

However, it also suggests your observed difference cannot simply be dismissed as DeepSeek having a less efficient tokenizer. The much larger output and reasoning totals in the other studies point toward differences in generation behavior.

## 5\. How closely do the studies match your OpenWebUI results?

DeepSeek token consumption relative to GLM

| Comparison | DeepSeek / GLM |
|--------|--------|
| Your output tokens | **2.10×** |
| FastMetal, average output | 1.69× |
| TreasuryQA, total output | 3.86× |
| TreasuryQA, reasoning output | 4.50× |
| TreasuryQA, cumulative tokens | 2.11× |
| Your cumulative tokens | 6.90× |

The published findings are consistent with DeepSeek using more tokens, especially for reasoning-intensive tasks. Your 2.10× completion-token difference is within the range suggested by these studies.

Your 6.90× cumulative-token difference is larger than TreasuryQA's average, but it is not implausible for an agent-like interaction involving repeated context.

One limitation: TreasuryQA found that DeepSeek was more accurate, while FastMetal did not measure quality. Neither establishes that GLM delivers equivalent answers for fewer tokens across all workloads.

## What I would change in your local configuration

Given these findings, I would test three configurations\:

1. **GLM-5.3-Flash**, current settings, as your efficiency baseline.
2. **DeepSeek-V4.1-Flash**, current settings, to establish whether its reasoning behavior is responsible for the excess.
3. **DeepSeek-V4.1-Flash-1017**, with the same explicit reasoning effort, to measure the checkpoint improvement.

For the third configuration, check that you are actually using the updated weights and that the reasoning controls reach the inference engine. DeepSeek's open-weight recipe indicates that reasoning effort values and defaults can differ from its hosted API. \[[recipes/models/deepseek-ai/DeepSeek-V4.1-Flash.yaml at main · vllm-project/recipes](https://github.com/vllm-project/recipes/blob/main/models/deepseek-ai/DeepSeek-V4.1-Flash.yaml?utm_source=chatgpt.com)\]

I would also capture per-request token usage, not just OpenWebUI's final cumulative statistics. That separates three potentially independent effects: reasoning length, number of model calls, and repeated input-context processing.

**Bottom line\:** The published evidence now supports the central observation. DeepSeek-V4.1-Flash often uses substantially more output tokens than GLM-5.3-Flash, with one controlled agent benchmark showing approximately **4.5× as many reasoning tokens**\. The October 17 DeepSeek update is especially relevant because its explicit objective included reducing output length.

The strongest sources are the [TreasuryQA paper](https://arxiv.org/abs/2610.38924) and [FastMetal's same-prompt comparison](https://fastmetal.ai/blog/deepseek-v4-1-flash-vs-glm-5-3-flash)\.

## Prompt:
11/14/2026, 4:34:36 PM

DeepSeek on RDNA 2 (RX 6000) and on AMD with Maya-XS: two prompt settings, +18-33% prompt speed on the contributor's two RX 6900 XT (MAYA_DS4_PROMPT_F16=1, MAYA_DS4_EXPERT_MMQ=1; they change the answers slightly; #869, #870, thanks @danexpo).

From project maya explain these patches and how they change the answer

## Response:
11/14/2026, 4:34:38 PM · gpt-6-thinking

I’ll inspect Project Maya’s PRs \#869 and \#870 and trace the two environment variables into the relevant kernels. The key distinction is whether they change numerical precision, the quantized matrix multiplication algorithm, or model-level behavior.

> **Searched 3 websites**
>
>
>
> Worked for 10s

I examined Project Maya's actual pull requests, [\\\#869](https://github.com/mw00/project-maya/pull/869) and [\\\#870](https://github.com/mw00/project-maya/pull/870)\. Both accelerate DeepSeek-V4.1-Flash prompt processing by changing numerical computation. **Neither skips experts or deliberately omits model operations, but neither is mathematically equivalent to the original inference path.**

The distinction matters because you want to preserve inference quality, not merely generate plausible answers faster.

## Summary

|  | `MAYA_DS4_PROMPT_F16=1` | `MAYA_DS4_EXPERT_MMQ=1` |
|--------|--------|--------|
| PR | \#869 | \#870 |
| Optimization | FP16 output for dense matrix multiplication | INT8 activation quantization for expert matrix multiplication |
| Model components affected | Dense projections | Routed MoE experts |
| Precision change | FP32 outputs → FP16 → FP32 | FP16 activations → Q8\_1 |
| Same experts evaluated? | Yes | Yes |
| Changes numerical results? | Yes | Yes |
| Reported top-1 agreement | 91.2% | 91.9% |
| Reported prompt speedup | 18-29% | 23-33% |
| Decode speed | Unchanged | Unchanged |
| Default | Off | Off |

The agreement figures represent comparisons of predicted top tokens at evaluated positions, **not accuracy scores**\.

## 1\. `MAYA_DS4_PROMPT_F16=1` - PR \#869

The original path performs dense matrix multiplications with FP16 inputs and FP32 outputs.

On RDNA 2, rocBLAS is apparently poorly optimized for this particular combination. The contributor reports that FP16-output multiplication can achieve 37.7 TFLOPS, compared with 5.6 TFLOPS for FP32-output multiplication on an RX 6900 XT in an earlier microbenchmark.

The patch changes the arithmetic path\:

Original

FP16 inputs × FP16 weights

FP32 output

Optimized

FP16 inputs × FP16 weights

FP16 output

Convert back to FP32

Converting the result back to FP32 does not recover the precision lost when it was first rounded to FP16.

For example, suppose the matrix multiplication produces 1.0004. Rounding to FP16 may produce 1.0000. Converting that back to FP32 still produces 1.0000.

These small errors propagate through later layers and can occasionally change which token has the highest probability.

### What the contributor measured

Across 2,048 prompt positions\:

- Mean KL divergence: 0.0257.
- Identical top-1 token: 91.2%.
- Perplexity: 16.773 with the patch, versus 16.874 without.
- No nonfinite FP16 outputs were observed during the reported tests.

The perplexity actually improved slightly in that small test, but that does not mean the optimization improves model quality. Numerical perturbations can move a particular evaluation metric in either direction.

The most important additional risk is **FP16 overflow**\. FP16 cannot represent finite magnitudes larger than 65,504. The author therefore added\:

```bash
MAYA_DS4_PROMPT_F16_CHECK=1
```

This checks for nonfinite results after the optimized operations. The tests reported zero, but that does not establish that every possible input is safe. \[[DeepSeek prompts on RDNA 2: the dense GEMMs FP16 in and out (\`MAYA\_DS4\_PROMPT\_F16\`, off by default, changes the output slightly) by danexpo · Pull Request \#869 · mw00/project-maya](https://github.com/mw00/project-maya/pull/869?utm_source=chatgpt.com)\]

## 2\. `MAYA_DS4_EXPERT_MMQ=1` - PR \#870

This is the more interesting optimization because it changes the arithmetic inside DeepSeek's routed experts.

The patch reuses GLM's quantized matrix multiplication (MMQ) kernels.

Instead of multiplying the original floating-point activations directly against quantized weights, it first quantizes those activations to an INT8 representation called Q8\_1.

Conceptually\:

Original expert computation

FP16 activation

Quantized expert weights

Original multiplication kernel

Optimized expert computation

FP16 activation

Q8\_1 quantization

INT8 matrix multiplication kernel

The expert weights themselves do not need to be replaced with an independently trained or newly quantized model. The approximation comes from quantizing the runtime activations and changing the multiplication path.

### Why this matters for Maya-XS

Maya-XS uses IQ1\_S expert weights. The previous MMQ optimization did not support those experts, so Maya-XS could not benefit.

PR \#870 extends that implementation to IQ1\_S.

It also applies a threshold: only experts receiving at least 32 prompt rows use the optimized MMQ kernel by default. Experts with fewer rows continue using the existing kernels.

That avoids invoking an expensive matrix multiplication kernel when there is insufficient work to amortize its overhead.

### What the contributor measured

Across 2,048 prompt positions\:

- Mean KL divergence: 0.0265.
- Identical top-1 token: 91.9%.
- Perplexity: 16.945 with MMQ, versus 16.874 without.
- Windowed prompt processing with fewer than 32 rows: bit-for-bit identical.
- Single-token decoding: unchanged.

The change in perplexity is very small, roughly 0.4% relative.

The project maintainer subsequently tested this on Gorgon Halo and reported approximately 8% faster prompt processing for Maya-XS, with perplexity moving from 4.276 to 4.259. However, the same optimization was slower on Maya-S for one tested prompt length. \[[DeepSeek prompts on AMD: the expert MMQ takes IQ1\_S too (\`MAYA\_DS4\_EXPERT\_MMQ\`, still off by default, Maya-XS's output changes slightly) by danexpo · Pull Request \#870 · mw00/project-maya](https://github.com/mw00/project-maya/pull/870?utm_source=chatgpt.com)\]

## 3\. How much do the actual answers change?

The measurements indicate that both patches perturb the model's probability distribution but generally preserve its broad behavior.

However, the approximately 91-92% top-1 agreement requires interpretation.

Imagine a model predicts the following next-token probabilities\:

| Token | Original | Optimized |
|--------|--------|--------|
| A | 40.1% | 39.8% |
| B | 39.9% | 40.2% |
| C | 20.0% | 20.0% |

The distribution changed very little, but greedy decoding now chooses B instead of A.

Once the selected token differs, the model receives a different sequence on the next iteration. The two generations can subsequently diverge substantially.

Consequently\:

- A single answer can be entirely different even when the underlying numerical error is small.
- Different answers do not necessarily imply worse quality.
- Similar perplexity does not guarantee similar performance on reasoning, coding, or tool use.
- The KL-divergence and perplexity measurements are reassuring but insufficient to establish quality equivalence.

Importantly, **these are numerical approximations, not expert skipping**\. Every routed expert is still evaluated. That makes them fundamentally different from an optimization that replaces part of the model's computation with zero or omits selected experts.

## 4\. Are the two optimizations additive?

Not necessarily.

They accelerate different operations, so some benefits might combine. But prompt processing time also includes attention, memory transfers, and other computations.

The individual speedups of 18-33% cannot simply be added together.

The author also reported a memory-related issue when combining these optimizations with DMA copying: long prompts could stall with insufficient reserved VRAM. Increasing `--reserve-mib` from 1024 to 1536 resolved the tested stalls but reduced expert residency in VRAM.

That is a separate operational consideration, particularly on 16 GB GPUs. \[[DeepSeek prompts on RDNA 2: the dense GEMMs FP16 in and out (\`MAYA\_DS4\_PROMPT\_F16\`, off by default, changes the output slightly) by danexpo · Pull Request \#869 · mw00/project-maya](https://github.com/mw00/project-maya/pull/869?utm_source=chatgpt.com); [DeepSeek prompts on AMD: the expert MMQ takes IQ1\_S too (\`MAYA\_DS4\_EXPERT\_MMQ\`, still off by default, Maya-XS's output changes slightly) by danexpo · Pull Request \#870 · mw00/project-maya](https://github.com/mw00/project-maya/pull/870?utm_source=chatgpt.com)\]

## 5\. What I recommend for your Radeon Pro V620 GPUs

Your V620s are RDNA 2 (`gfx1030`\), so the hardware-specific FP16 optimization is relevant.

Given your preference for faithful inference, I would distinguish the two\:

**Worth testing: `MAYA_DS4_PROMPT_F16=1`**

This targets a specific rocBLAS performance weakness on RDNA 2. It is still approximate, but the mechanism is comparatively straightforward. Enable its nonfinite-output check during testing.

---

**Keep disabled initially: `MAYA_DS4_EXPERT_MMQ=1`**

This changes expert activation precision. It is promising for Maya-XS, but I would validate its impact on reasoning and coding quality before enabling it for general inference.

For each patch, the best experiment is to compare output logits on an identical fixed token sequence, rather than merely comparing generated answers. That prevents autoregressive divergence from obscuring the underlying numerical differences.

I would measure KL divergence, top-1 agreement, perplexity on a larger corpus, and performance on a fixed set of reasoning/coding tasks. I would also test the two patches independently before combining them.

**My conclusion\:** Neither patch is an obviously unacceptable approximation. Both retain the model's structure and expert routing. However, the published tests are too small to establish that quality is unchanged, and the 8-9% top-1 disagreement is sufficient reason not to treat their outputs as numerically equivalent to the baseline.

Sources: [Project Maya PR \#869](https://github.com/mw00/project-maya/pull/869) and [Project Maya PR \#870](https://github.com/mw00/project-maya/pull/870)\.

## Prompt:
11/14/2026, 4:37:37 PM

Do you think this made my model overthink

## Response:
11/14/2026, 4:37:38 PM · gpt-6-thinking

**Probably not.** I think it is unlikely that either Maya optimization caused DeepSeek-V4.1-Flash to overthink, although I cannot rule it out.

Your earlier results showed DeepSeek generating **6,950 completion tokens versus GLM-5.3-Flash's 3,311**\. That roughly 2.1× difference is consistent with published comparisons showing that DeepSeek often generates substantially more reasoning tokens than GLM.

The two Maya patches could affect this, but their mechanisms do not specifically encourage longer reasoning\:

- **`MAYA_DS4_PROMPT_F16=1`** introduces FP16 rounding during prompt processing. That can change the model's initial token probabilities and potentially the reasoning path it selects.
- **`MAYA_DS4_EXPERT_MMQ=1`** introduces activation quantization during expert computation. It can similarly perturb token probabilities and alter the resulting generation.

Neither patch explicitly changes the thinking budget, stopping conditions, sampling parameters, or reasoning instructions.

### What I suspect instead

I would rank the explanations as follows\:

| Possible cause | My assessment |
|--------|--------|
| DeepSeek's normal reasoning behavior | Most likely |
| Different reasoning-effort settings | Plausible |
| More tool calls or repeated context | Likely contributor to cumulative token usage |
| FP16 prompt optimization | Possible, but less likely |
| Expert MMQ optimization | Possible, but less likely |
| Both optimizations interacting | Unknown |

One particularly important distinction: **Both patches primarily target prompt processing, not single-token decoding.** If your DeepSeek generated thousands of unnecessary reasoning tokens, most of those tokens were produced during decoding, where these particular optimizations are generally not active.

The patches could still change the initial reasoning trajectory, but there is no evidence that they systematically increase reasoning length.

### How I would verify it

Run the same prompt with identical sampling, reasoning settings, and seed, using\:

1. Both optimizations disabled.
2. Only `MAYA_DS4_PROMPT_F16=1`\.
3. Only `MAYA_DS4_EXPERT_MMQ=1`\.
4. Both enabled.

Compare completion tokens, reasoning tokens, and number of tool calls across several prompts. Individual runs may vary, so repeated trials matter.

**One question that would materially change my assessment\:** Did you actually enable both environment variables, or are you running Maya with its defaults?

Both patches were described as disabled by default. If you never enabled them, they cannot explain your excessive token consumption.

## Prompt:
11/14/2026, 4:38:39 PM

only Only MAYA_DS4_PROMPT_F16=1.

## Response:
11/14/2026, 4:38:42 PM · gpt-6-thinking

Then I consider it **unlikely that Maya's FP16 optimization caused DeepSeek-V4.1-Flash to overthink**\.

With `MAYA_DS4_PROMPT_F16=1` enabled and `MAYA_DS4_EXPERT_MMQ` disabled\:

- **Prompt processing\:** Dense matrix multiplication results are rounded to FP16 rather than retained at FP32 precision.
- **Token generation\:** The optimization does not directly change the single-token decoding kernels.
- **Expert computations\:** The MMQ approximation is disabled, so expert activations are not subjected to that additional quantization.

There is one caveat: FP16 rounding during prompt processing can alter the initial KV cache and the model's subsequent token probabilities. Even small numerical differences can cause an autoregressive model to take a different reasoning path, potentially generating hundreds or thousands of additional tokens.

However, **there is no evidence that this optimization systematically increases reasoning length**\.

Given your earlier measurements, I suspect DeepSeek's native reasoning behavior is a much more likely explanation for the 6,950 completion tokens.

### What I would do

I would keep `MAYA_DS4_PROMPT_F16=1` enabled for now, given the reported 18–29% prompt-processing speedup on RDNA 2.

To verify that it is not affecting reasoning efficiency, run the same prompt several times with the optimization enabled and disabled, controlling the sampling parameters and reasoning settings.

Compare not only output-token counts but also whether the model repeats reasoning, revisits conclusions, or makes unnecessary tool calls.

**My assessment\:** The optimization is a plausible source of different answers, but not a compelling explanation for systematically excessive reasoning. I would investigate DeepSeek's reasoning configuration before sacrificing that prompt-processing performance.

## Prompt:
11/14/2026, 4:39:29 PM

Deepseek searched the web much more thoroughly is why it had more tokens.  Looke at like 40-50 websites

## Response:
11/14/2026, 4:39:31 PM · gpt-6-thinking

That explains the discrepancy much better than excessive reasoning or the FP16 optimization.

If DeepSeek visited 40–50 websites while GLM performed a much narrower search, **the models were doing substantially different amounts of work**\.

Your earlier measurements were\:

| Metric | DeepSeek | GLM |
|--------|--------|--------|
| Cumulative input tokens | 899,308 | 116,579 |
| Cumulative output tokens | 51,336 | 21,262 |
| Total tokens | 950,644 | 137,841 |
| Final-call completion tokens | 6,950 | 3,311 |

The important observation is that **approximately 84% of the difference in total token consumption came from input tokens**, not output tokens.

In a tool-using agent, every additional search or webpage retrieval can introduce thousands of tokens. Previous search results, reasoning, and conversation history may also be included in subsequent model calls.

That makes the 899,308 input tokens quite plausible for an extensive research session.

It also changes my assessment of DeepSeek's behavior\:

- **Not necessarily overthinking\:** Searching 40–50 websites may represent thorough research rather than wasteful reasoning.
- **Potentially better research quality\:** DeepSeek may have gathered substantially more evidence, although more sources do not automatically mean a better answer.
- **Higher tool-use cost\:** Its research strategy required considerably more context processing.
- **FP16 optimization unlikely to be responsible\:** Nothing about `MAYA_DS4_PROMPT_F16=1` specifically encourages extensive web searching.

I would now distinguish *reasoning efficiency* from *research thoroughness*\. DeepSeek may have used more tokens because it pursued a more comprehensive investigation rather than because it was less efficient at answering the question.

**The decisive comparison is answer quality.** Did DeepSeek find important information that GLM missed, or did it examine dozens of additional websites only to reach essentially the same conclusions? That would tell us much more about which model was using its tokens effectively.

## Prompt:
11/14/2026, 4:54:26 PM

How do I change thinking budget in OpenWebUI

## Response:
11/14/2026, 4:54:30 PM · gpt-6-thinking

> **Searched 7 websites**
>
>
>
> Worked for 14s

For your **DeepSeek-V4.1-Flash running through Project Maya and OpenWebUI**, there are two separate controls\:

| Setting | Purpose |
|--------|--------|
| `reasoning_effort` | Tells DeepSeek how extensively to reason. Accepts levels or numbers from 1-100. |
| `thinking_budget` | Sets a hard ceiling on reasoning tokens. Enforced by Maya. |

**I recommend setting both**, because lowering reasoning effort does not guarantee that DeepSeek will stop thinking after a particular number of tokens.

## 1\. Change reasoning effort in OpenWebUI

For a single conversation\:

1. Open your DeepSeek chat.
2. Open **Chat Controls → Advanced Parameters** \(sometimes labeled Model Controls).
3. Find **Reasoning Effort**\.
4. Select `low`, `high`, or another supported value.

To make it persistent for the model, go to **Workspace → Models → Edit Model → Advanced Parameters** and configure Reasoning Effort there. \[[docs/docs/features/chat-conversations/chat-features/reasoning-models.mdx at main · open-webui/docs](https://github.com/open-webui/docs/blob/main/docs/features/chat-conversations/chat-features/reasoning-models.mdx?utm_source=chatgpt.com)\]

Maya supports the following DeepSeek effort levels\:

| Value | Behavior |
|--------|--------|
| `none` | Disable thinking |
| `low` | Reduced reasoning |
| `medium` | Intermediate reasoning |
| `high` | More extensive reasoning |
| `xhigh` | Very extensive reasoning |
| `max` | Maximum reasoning |
| `1`-`100` | Numeric control for finer tuning |

These levels are reasoning hints, not token limits. \[[project-maya/docs/SETTINGS.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/docs/SETTINGS.md?utm_source=chatgpt.com)\]

## 2\. Set a hard thinking budget in Project Maya

This is the more reliable way to prevent unnecessarily long reasoning.

Maya has its own dashboard\:

**Settings → Chat defaults → Thinking budget**

You can change this without restarting the server. Maya defaults to 32,768 reasoning tokens for DeepSeek. \[[project-maya/docs/SETTINGS.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/docs/SETTINGS.md?utm_source=chatgpt.com)\]

Alternatively, edit your Maya configuration\:

```json
{
  "reasoning_effort": "high",
  "thinking_budget": 8192
}
```

Add these keys to your existing configuration rather than replacing the entire file.

Unlike `reasoning_effort`, `thinking_budget` is an actual limit. When the budget is exhausted, Maya closes the reasoning section at the next sentence or line ending and begins the answer.

## 3\. My suggested settings

DeepSeek-V4.1-Flash configuration

Reasoning effort

Low - routine requests

High - general reasoning and research

Max - difficult reasoning tasks

---

Thinking budget

4,096 tokens - concise

8,192 tokens - balanced

16,384 tokens - extended

32,768 tokens - Maya default

Configuration preview [Copy]

These controls generate a configuration snippet; they do not change your server settings.

For your research workload, I would start with **High effort and an 8,192-token budget**, then compare answer quality against the unrestricted configuration.

Keep in mind that Maya's thinking budget applies to each model request, not to the entire multi-step OpenWebUI research session. DeepSeek can still use many tokens across dozens of web searches.

Sources: [OpenWebUI reasoning settings](https://docs.openwebui.com/features/chat-conversations/chat-features/reasoning-models/?utm_source=chatgpt.com) and [Project Maya configuration documentation](https://github.com/mw00/project-maya/blob/main/docs/SETTINGS.md?utm_source=chatgpt.com)\.

## Prompt:
11/14/2026, 4:55:03 PM

Effort level I mean.  Isn't there a reasonable UI config for this on a per-question basis

## Response:
11/14/2026, 4:55:06 PM · gpt-6-thinking

> **Searched 2 websites**
>
>
>
> Worked for 5s

**Yes. OpenWebUI now supports exactly what you want\:** a Thinking Effort selector next to the message input. You can configure it as a dropdown or slider, rather than repeatedly opening Advanced Parameters.

It is called **Model Controls**\. \[[Models / Open WebUI](https://docs.openwebui.com/features/workspace/models/?utm_source=chatgpt.com)\]

## Set it up once

1. Go to **Workspace → Models**\.
2. Edit your DeepSeek-V4.1-Flash model.
3. Find **Model Controls**, below Advanced Params.
4. Click **\+** to create a control.
5. Name it `Thinking`\.
6. Choose **Menu** or **Slider**\.
7. Add options that set the parameter `reasoning_effort`\:

| Label | Value |
|--------|--------|
| Low | `low` |
| Medium | `medium` |
| High | `high` |
| Maximum | `max` |

8\. Set Medium as the default and save.

[![Access the Chat UI - Jetstream2 Documentation](https://images.openai.com/static-rsc-4/n9jBujQh2y-nN7BuIVCBEttNtMfMWktgIrD7LMD-H9AU48I7Vqy69SuKkr9rOi5wlCOYK2g4bfVsMIMPXHCPI7N_TWivSMqr9ngVpf-qID7whajiUIWUzDjSXQPYdK0Sg6CA-yCZKa69L9rYa63rydcOiTFGD-69f6uhYQZIrmkuac5nSwx3tBc1BcTqPYEm?purpose=fullsize)](https://docs.jetstream-cloud.org/inference-service/ui/)

Illustrative reference for OpenWebUI's model controls interface.

## Using it for individual questions

Once configured, a **Model Controls icon appears next to the message input**\. You can select Low, Medium, High, or Maximum before submitting a question, and change it again for the next question.

The setting persists until you change it; it does not automatically reset after each message.

This is documented in [OpenWebUI's Model Controls documentation](https://docs.openwebui.com/features/workspace/models/?utm_source=chatgpt.com)\.

One caveat for your Maya setup: OpenWebUI can send `reasoning_effort` through its OpenAI-compatible connection, but I have not independently verified that your particular Maya version accepts all four values through that endpoint. I would verify that the selected effort appears in Maya's request logs.

**This is the interface I recommend for your setup**, rather than changing Maya's global thinking budget.

## Prompt:
11/15/2026, 10:14:12 PM

Need to also set up glm reasoning levels

## Response:
11/15/2026, 10:14:17 PM · gpt-6-thinking

> **Searched 1 website**
>
>
>
> Worked for 7s

For **GLM-5.3-Flash running through Project Maya**, you can configure the same per-question Thinking control in OpenWebUI. However, GLM uses a slightly different set of reasoning levels from DeepSeek.

Maya explicitly supports four GLM thinking levels. \[[project-maya/CHANGELOG.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/CHANGELOG.md?utm_source=chatgpt.com); [project-maya/docs/SETTINGS.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/docs/SETTINGS.md?utm_source=chatgpt.com)\]

| UI label | `reasoning_effort` value | Behavior |
|--------|--------|--------|
| Off | `none` | Disable reasoning |
| Low | `low` | Minimal reasoning |
| High | `high` | Normal extended reasoning |
| Max | `max` | Maximum reasoning |

**High is the default for GLM-5.3-Flash in Maya.**

### Configure it in OpenWebUI

Go to **Workspace → Models → GLM-5.3-Flash → Model Controls**\.

Create a menu control\:

- **Name\:** Thinking
- **Type\:** Menu
- **Parameter\:** `reasoning_effort`
- **Options\:** Off, Low, High, Max, using the values above
- **Default\:** High

This gives you a per-question dropdown next to the chat input, just like DeepSeek.

### One important difference

Maya maps OpenAI-compatible reasoning values as follows\:

| OpenAI value | GLM interpretation |
|--------|--------|
| `none` | Off |
| `low` | Low |
| `medium` | High |
| `high` | High |
| `xhigh` | Max |
| `max` | Max |

Consequently, using `medium` and `high` as separate options for GLM would be redundant. \[[project-maya/CHANGELOG.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/CHANGELOG.md?utm_source=chatgpt.com)\]

### My recommended menus

**DeepSeek-V4.1-Flash**

Thinking menu

Off

Low

Medium

High

Max

[Copy value]

**GLM-5.3-Flash**

Thinking menu

Off

Low

High

Max

[Copy value]

The controls above are references for the values to enter; they do not change OpenWebUI.

**One caveat\:** For GLM-5.3-Flash, Maya's reasoning effort controls the model's reasoning mode, while the separate `thinking_budget` limits reasoning tokens. Raising effort to Max does not necessarily raise the budget.

Source: [Project Maya reasoning-level implementation](https://github.com/mw00/project-maya/blob/main/CHANGELOG.md?utm_source=chatgpt.com)\.

## Prompt:
11/15/2026, 10:14:48 PM

One caveat for your Maya setup: OpenWebUI can send `reasoning_effort` through its OpenAI-compatible connection, but I have not independently verified that your particular Maya version accepts all four values through that endpoint. I would verify that the selected effort appears in Maya's request logs.

Please verify that

## Response:
11/15/2026, 10:14:51 PM · gpt-6-thinking

I’ll check Maya’s OpenAI-compatible request parser and reasoning-effort mapping, then verify how OpenWebUI sends the parameter. That should establish whether the control works and whether any values are silently remapped.

> **Searched 2 websites**
>
>
>
> Worked for 19s

**Verified: Yes. Project Maya accepts `reasoning_effort` through its OpenAI-compatible Chat Completions API, and OpenWebUI's Model Controls can send that parameter on individual requests.** This applies to both DeepSeek-V4.1-Flash and GLM-5.3-Flash.

I checked the current documentation for both projects.

| Component | Verified behavior |
|--------|--------|
| OpenWebUI Model Controls | Sends the configured parameter to the provider, using the selected value |
| OpenWebUI OpenAI-compatible connection | Preserves `reasoning_effort` in Chat Completions requests |
| Project Maya Chat Completions | Supports per-request reasoning effort |
| DeepSeek-V4.1-Flash | Accepts named effort levels and numeric levels from 1-100 |
| GLM-5.3-Flash | Accepts named effort levels |

Sources: \[[Models / Open WebUI](https://docs.openwebui.com/features/workspace/models/?utm_source=chatgpt.com); [API Endpoints / Open WebUI](https://docs.openwebui.com/reference/api-endpoints/?utm_source=chatgpt.com); [project-maya/docs/SETTINGS.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/docs/SETTINGS.md?utm_source=chatgpt.com)\]

### One important caveat: Chat Completions versus Responses

The parameter format depends on which API OpenWebUI uses.

| Connection type | Correct payload |
|--------|--------|
| Chat Completions (`/v1/chat/completions`\) | `"reasoning_effort": "high"` |
| Responses (`/v1/responses`\) | `"reasoning": {"effort": "high"}` |

Maya supports both formats. However, OpenWebUI has a documented issue in which it may fail to translate `reasoning_effort` into the nested Responses format. \[[project-maya/docs/RESPONSES.md at main · mw00/project-maya](https://github.com/mw00/project-maya/blob/main/docs/RESPONSES.md?utm_source=chatgpt.com); [issue: Need to strip \`reasoning\_effort\` param from OpenAI params, transitioning Completions to Responses API · Issue \#28418 · open-webui/open-webui](https://github.com/open-webui/open-webui/issues/28418?utm_source=chatgpt.com)\]

**For your setup, I recommend using the Chat Completions connection** and configuring the OpenWebUI control to send `reasoning_effort` directly.

## How to verify it on your actual Maya server

Since I cannot directly access your local Maya instance, the remaining verification is an end-to-end test.

Run this against the Maya endpoint you already use in OpenWebUI, substituting the correct host and model ID\:

```bash
curl -sS http://YOUR-MAYA-HOST:8080/v1/chat/completions \
  -H "Content-Type: application/json" \
  -d '{
    "model": "deepseek-v4.1-flash",
    "messages": [
      {
        "role": "user",
        "content": "What is 17 times 23?"
      }
    ],
    "reasoning_effort": "low",
    "max_tokens": 256,
    "stream": false
  }'
```

Then change `"low"` to `"high"` and repeat. Use the model ID returned by your server's `/v1/models` endpoint if it differs.

A successful response verifies that Maya accepts the parameter. Comparing reasoning-token usage over multiple identical prompts can then help verify that the selected levels have different effects.

For OpenWebUI, configure your two model menus using `reasoning_effort` as the parameter name. No custom middleware or filter function should be necessary.

**Conclusion\:** The OpenWebUI-to-Maya integration is supported by both projects' published interfaces. What I have not verified is the actual request emitted by your installed OpenWebUI version or the behavior of your particular Maya build.

## Prompt:
11/15/2026, 10:17:07 PM

Done.

## Response:
11/15/2026, 10:17:10 PM · gpt-6-thinking

You should now be able to select the reasoning effort independently for DeepSeek-V4.1-Flash and GLM-5.3-Flash before each question in OpenWebUI.

## Prompt:
11/15/2026, 10:17:38 PM

Switch to work mode

## Response:
11/15/2026, 10:17:41 PM · gpt-6-thinking

Your conversation has been transferred to **Work mode**, with the existing Project Maya and OpenWebUI configuration context.



---
Powered by [ChatGPT Exporter](https://www.chatgptexporter.com)
