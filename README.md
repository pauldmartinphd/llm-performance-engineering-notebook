# LLM Performance Engineering Notebook

I’m a security and privacy researcher with roots in the open source movement. The idea that one large company might end up running AI for all of humanity really bothered me. The more useful I found ChatGPT, the more of my work I wanted to give it. How much of my life would I have to disclose to that company in the process? And how much control would I be giving it over the work I could do?

I started planning [Galactus](hardware/galactus/README.md) shortly after DeepSeek came out, when OpenAI’s o3 was all the rage. I wanted to find out what it would take to run the equivalent of ChatGPT privately, at home. Could I get frontier-level inference on a machine I could build and control myself?

## Reading the notebook

[Results by model](results/README.md) · [Results by machine](hardware/README.md) · [Dated lab notebook](results/lab-notebook/README.md) · [Investigations](investigations/README.md) · [Findings](takeaways/general-principles.md)

## How I got interested in inference performance

I started with [Kimi K2.5](results/kimi-k2.5.md). The performance was awful. In my [March tests](results/reference-notes/2026-03-23-galactus-build.md#kimi-k25-results) the best I could do was 4 tokens/s. At that rate I would have waited over four minutes for a 1,000-token answer, even if the model had started writing immediately.

Galactus has an AMD EPYC 7713 and four Radeon Pro V620s with about 120 GiB of usable GPU memory between them. The [April Kimi benchmark](results/raw-logs/model-benchmark-logs/kimi-k2.5-raw.md#thread-sweep) reported 579 GiB for the model alone. I could keep most of the weights in system RAM, but how quickly could I get at them?

I tried [Qwen 3.5 397B](results/qwen-3.5-397b.md) next. With the Q4 version of Qwen, I [replaced the mixed set of memory modules](results/lab-notebook/2026-03-23-galactus-build.md#memory-population-and-measured-rates) in the server and left the experts from the same 24 layers on the GPUs. The generation rate went from 8.5 to 12.4–12.7 tokens/s. I had spent a good deal of time deciding what to put on the GPUs, and one of the biggest improvements came from changing the memory on the motherboard.

I went down quite a rabbit hole using AI to help me write [benchmarks](experiments/README.md), interpret the results and change just about every setting I could find. In July I turned to [GLM-5.2](results/glm-5.2.md) and began tracing the way llama.cpp divided the work among the four GPUs. This is one of the things I like about open source software. When I ran out of settings to change, I could [change the scheduler itself](patches/README.md) and repeat the experiment. Eventually I [forked llama.cpp](investigations/04-from-the-fork-to-maya.md).

## When I could use the models every day

By then I was spending a good deal of time waiting for llama.cpp to support models I wanted to try. I began looking at other inference engines. [Project Maya](investigations/04-from-the-fork-to-maya.md#maya-results), whose engine grew out of Strata, let me run GLM-5.3-Flash and DeepSeek-V4.1-Flash at speeds I could live with. I was surprised at how capable the Flash models had become. Even the [full GLM-5.3](results/glm-5.3.md) became considerably more practical once I worked out how to divide the work among the four cards.

I had been wondering for some time whether several smaller models could do as good a job as one much larger model and finish sooner. A good deal would depend on how I divided up the work. In November I [gave two GPUs to GLM-5.3-Flash and two to DeepSeek 1017](investigations/06-sharing-galactus.md). I could finally ask either model a question without first unloading the other one.

## What I am working on now

Once I began [using the models together](results/README.md#using-more-than-one-model), I realized how much of their usefulness depended on the agent framework. I could ask a model to check a statement in an article against the paper cited in a footnote. If the [web extraction tool](results/lab-notebook/2026-12-21-hermes-extraction.md) had discarded the footnote marker, how was the model supposed to know which paper to read?

I’m now [building a system that spans several servers](investigations/09-routing-work.md). I want to use very small, fast models for jobs such as browsing the web, specialized models for tasks such as reading a scanned page and larger models to resolve questions about what the authors meant. I want to find out how long it takes to [get an answer I can verify](investigations/08-research-agents.md), how much I have to disclose to get it and whether a single larger model could have done as well or better.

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

After the [November deployment](results/lab-notebook/2026-11-10-maya-dual-model-production.md), I used all four cards for separate December tests of full GLM-5.3 and DeepSeek 1214. Full GLM completed a fresh 131,072-token prompt at 85.90 tokens/s. With DeepSeek 1214, the `tp2` case processed the 8K prompt at 353 tokens/s, compared with 169 in both baseline runs.

I plan to split the cards between **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. I have yet to measure [how the two models perform together](investigations/06-sharing-galactus.md#the-next-pair). [NemoChonk Nano](results/lab-notebook/2026-12-21-gufo-nano.md) is the smaller model I loaded on SilverSurfer.

## Methods and evidence

The [unsuccessful approaches](takeaways/refuted-hypotheses.md) include settings that slowed the model and those that prevented it from loading. The [measurement guide](results/methodology.md) explains the controls. The [reproduction guide](REPRODUCE.md) links the [experiment scripts](experiments/README.md), [patches](patches/README.md) and the procedures for particular builds. The [data tables](results/data/), [original captures](results/raw-logs/) and [reference notes](results/reference-notes/README.md) supply the supporting material.

Code in `patches/` and `experiments/` is MIT-licensed. Authored text and data are CC BY 4.0. Third-party snapshots retain their own licenses. See [Licensing](LICENSING.md). This project is independent of AMD, llama.cpp and the model vendors.
