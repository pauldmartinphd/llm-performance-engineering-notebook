# Full GLM-5.3 on Galactus

[Results by model](README.md) · [GLM-5.2](glm-5.2.md) · [GLM-5.3-Flash](glm-5.3-flash.md) · [Sharing Galactus](../../Model%20Hosting/Machines/galactus/GPU%20Sharing.md)

I measured the performance of full GLM-5.3 with all four V620s allocated to a single model. Using the same `UD-Q4_K_XL` pack, I reduced the time required to process an 8K prompt from nearly three minutes in November to approximately a minute and a half in December.

## November placement tests

The initial configuration exhausted GPU memory. Automatic placement left nearly two cards unused, generated 3.6–4.3 tokens/s and stalled during prompt processing. My first manual split separated two layers that shared an attention indexer. I [completed the benchmark](../../Lab%20Log/2026-11-09-full-glm53-placement.md) after correcting the boundaries and selected Flash for interactive use because of its shorter response time.

## December configuration changes

I repeated the baseline after updating Maya. The first working configuration sent one large chunk through the cards in succession. I could keep more of the cards busy by dividing the prompt into smaller pieces and letting one card start the next piece while another worked on the preceding one. I also changed how Maya prepared the experts, allocated GPU memory and assigned CPU threads.

| Short benchmark | 8K prefill (tokens/s) | Decode (tokens/s) |
|---|---:|---:|
| November 9, manual placement | 47 | 6.7 mean |
| December 3–4, first completed configuration | 44 | 7.2 median |
| December 3–4, Batch K | 96 | 8.9 median |

The two December runs used Maya v1.1.93. They measure the combined effect of the configuration changes. I cannot determine how much of the improvement came from pipelining alone. See the [individual runs](../../Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md#short-benchmarks) and [Batch K settings](../../Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md#selected-configuration).

## Fresh document prompts

In a [separate test](../../Lab%20Log/2026-12-03-to-04-maya-full-glm53-retest.md#fresh-prompts-through-128k) I submitted fresh documentation prompts with no prompt-cache reuse. Reading 8,192 tokens took 1 minute 27 seconds. Reading 131,072 tokens took 25 minutes 26 seconds. At the latter length the model generated the 256-token answer at 6.97 tokens/s, or about 37 seconds for the answer itself.

That difference matters when I decide what to send a model for review. I might save a considerable amount of time by having a smaller model find the relevant pages first. I would also need to find out how often it missed a page that would have changed the answer. That is part of the [comparison I am planning](../../Model%20Hosting/Agents/Model%20Routing.md#comparison-with-a-single-larger-model).

[Short runs](../Data%20Tables/maya-december-full-glm53-short.csv) · [Fresh requests](../Data%20Tables/maya-december-full-glm53-long.csv) · [Terminal output](../Raw%20Data/2026-12-04-maya-full-glm53/benchmark-excerpts.md)
