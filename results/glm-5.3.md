# Full GLM-5.3 on Galactus

[Results by model](README.md) · [GLM-5.2](glm-5.2.md) · [GLM-5.3-Flash](glm-5.3-flash.md) · [Sharing Galactus](../investigations/06-sharing-galactus.md)

I gave full GLM-5.3 all four V620s to see whether it would be worth giving up the ability to leave two Flash models loaded. With the same `UD-Q4_K_XL` pack I went from waiting nearly three minutes for the model to read an 8K prompt in November to about a minute and a half in December.

## Why I went back to Flash in November

The first attempt ran out of memory. Automatic placement left almost two cards’ worth of memory unused, generated 3.6–4.3 tokens/s and stalled during prompt processing. My first attempt to specify the boundaries by hand split two layers that needed to share an attention indexer. Once I corrected that problem, I [completed the benchmark](lab-notebook/2026-11-09-full-glm53-placement.md). I could run the model, but I preferred the response time I got from Flash for interactive use.

## What improved in December

I repeated the baseline after updating Maya. The first working configuration sent one large chunk through the cards in succession. I could keep more of the cards busy by dividing the prompt into smaller pieces and letting one card start the next piece while another worked on the preceding one. I also changed how Maya prepared the experts, allocated GPU memory and assigned CPU threads.

| Short benchmark | 8K prefill (tokens/s) | Decode (tokens/s) |
|---|---:|---:|
| November 9, manual placement | 47 | 6.7 mean |
| December 3–4, first completed configuration | 44 | 7.2 median |
| December 3–4, Batch K | 96 | 8.9 median |

The two December runs used Maya v1.1.93. They measure the combined effect of the configuration changes. I cannot determine how much of the improvement came from pipelining alone. See the [individual runs](lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md#short-benchmarks) and [Batch K settings](lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md#selected-configuration).

## How long I waited for a document

In a [separate test](lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md#fresh-prompts-through-128k) I submitted fresh documentation prompts with no prompt-cache reuse. Reading 8,192 tokens took 1 minute 27 seconds. Reading 131,072 tokens took 25 minutes 26 seconds. At the latter length the model generated the 256-token answer at 6.97 tokens/s, or about 37 seconds for the answer itself.

That difference matters when I decide what to send a model for review. I might save a considerable amount of time by having a smaller model find the relevant pages first. I would also need to find out how often it missed a page that would have changed the answer. That is part of the [comparison I am planning](../investigations/09-routing-work.md#would-i-have-been-better-off-using-the-larger-model).

[Short runs](data/maya-december-full-glm53-short.csv) · [Fresh requests](data/maya-december-full-glm53-long.csv) · [Terminal output](raw-logs/2026-12-04-maya-full-glm53/benchmark-excerpts.md)
