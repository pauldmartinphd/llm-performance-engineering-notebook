# Lab log

[Model hosting](../Model%20Hosting/README.md) · [Notebook](../README.md) · [Models](../Test%20Results/Models/README.md) · [Machines](../Model%20Hosting/Machines/README.md) · [Investigations](../Model%20Hosting/Investigations.md) · [Findings](../Model%20Hosting/Findings.md)

[December](#december-2026) · [November](#november-2026) · [October](#october-2026) · [September](#september-2026) · [August](#august-2026) · [July](#july-2026) · [March–May](#marchmay-2026) · [Undated runs](#undated-runs)

I record the work in the order I did it, including the hardware and software changes, the experiments that failed and the decisions I subsequently revised. The [test results](../Test%20Results/README.md) group the measurements and [raw data](../Test%20Results/Raw%20Data/README.md) by experiment. I keep the [configurations I use and the changes I plan to test](../Model%20Hosting/README.md) with the relevant machine, engine or agent.

I use the date of the experiment when it is available and identify report dates separately. The [reading guide](overview.md) describes the sources and the role of AI in these experiments. The [investigations](../Model%20Hosting/Investigations.md) follow individual questions across dates.

## March–May 2026

I started with Kimi K2.5 and then tried Qwen 3.5 397B. The March build notes cover both models. On April 7 I repeated the tests with a series of thread counts, first with Kimi in the morning and then with Qwen that evening. My [GLM-5.2 investigation](#july-2026) began July 13.

| Date | Entry | Observation or question |
|---|---|---|
| Mar 23 | [Building Galactus](2026-03-23-galactus-build.md) | Kimi K2.5 reached 4.0 tokens/s. I tried changing which Qwen experts I kept on the GPUs and replacing the mixed memory modules. |
| Apr 7–17 | [CPU threads and batch size](2026-04-07-to-17-thread-and-batch-tests.md) | Generation peaked at 32 threads in the short sweeps. Prefill generally peaked at 96. |
| May 6 | [Estimating MoE throughput](2026-05-06-moe-throughput-predictions.md) | I used the April measurements to predict the effect of speculation and offload for eight models. |

## July 2026

I used AI to help analyze the GLM-5.2 measurements and trace the scheduling of expert operations in llama.cpp. The original discussions accompany the results, including explanations I subsequently revised.

| Date | Entry | Observation or question |
|---|---|---|
| Jul 13 | [Expert placement in system RAM](2026-07-13-background-and-plan.md) | I estimated how much of GLM-5.2 I could keep on the GPUs by moving the expert tensors to system RAM. |
| Jul 14 | [GLM-5.2 and memory bandwidth](2026-07-14-0700-baselines-and-memory-bandwidth.md) | The short test generated 5.15 tokens/s. Corrected STREAM bandwidth was about 152 GB/s. |
| Jul 14 | [Why the diagnostics crashed](2026-07-14-1022-crash-forensics-and-relaunch.md) | Four phases failed after allocation warnings. I changed the loading options for the next run. |
| Jul 14 | [Tracing prompt processing](2026-07-14-1108-v3-diagnostic-run.md) | The third run produced 94 rows and the fourth another 50 before it stopped. |
| Jul 14 | [Interpreting the first results](2026-07-14-1213-interpreting-v3.md) | A short prompt had prevented me from testing the requested microbatch. |
| Jul 14 | [Increasing the microbatch](2026-07-14-1529-ubatch-ladder-and-economics.md) | At a fixed 8K prompt length, offload improved from 25.90 to 104.97 tokens/s. |
| Jul 14 | [Dividing work among four GPUs](2026-07-14-1813-multi-card-placement.md) | ROCm0 received 731 of 1,186 scheduler splits. |
| Jul 14–16 | [Host-to-device transfers](2026-07-14-to-16-h2d-and-patch-investigation.md) | Four simultaneous transfers reached 65.7 GB/s. I traced where the scheduler waited. |
| Jul 21 | [Testing the scheduler patch](2026-07-21-prefill-patch.md) | Distribution alone had little effect. With the routing wait removed as well, prefill rose 13.7%. |

## August 2026

I had doubled the installed memory and replaced several of the model files since April. I repeated the benchmarks on a common build to establish a new baseline.

| Date | Entry | Observation or question |
|---|---|---|
| Aug 7 | [DSpark draft length](2026-08-07-deepseek-v4-dspark-acceptance.md) | Two proposed tokens gave the fastest generation, although one gave the highest acceptance rate. |
| Aug 15 | [Measuring bandwidth after the RAM upgrade](2026-08-15-stream-rebaseline-2tb.md) | With 2 TB and a replacement DIMM, sustained bandwidth remained near 150 GB/s. |
| Aug 15–16 | [Five models on the same build](2026-08-15-to-16-common-baseline-2tb.md) | I measured prefill and generation on stock llama.cpp, then tested MTP and DSpark separately. |

## September 2026

I considered distributing requests among several smaller models. The September archive includes the initial proposal and a separate evaluation of inference on the Mac.

| Date | Entry | Observation or question |
|---|---|---|
| Sep 30 archive | [Two servers](../Reference/undated-local-ai-infrastructure-proposal.md) | I considered keeping several models loaded and reserving one machine for difficult questions. The proposal itself is undated. |
| Sep 30 report | [Qwen on Magneto](undated-magneto-omlx-qwen38.md) | I compared settings with the operations the Neural Engine actually performed. The individual runs are undated. |

## October 2026

Delays in support for new models led me to maintain a fork of llama.cpp and evaluate alternative inference engines. I compared the fork with upstream and measured speculative decoding in Project Maya.

| Date | Entry | Observation or question |
|---|---|---|
| Oct 21 | [Building the llamda fork](2026-10-21-llamda-amd-fork.md) | I combined the V620 changes with support for newer models. |
| Oct 21 | [Estimating decode from STREAM](2026-10-21-bandwidth-and-placement.md) | Reading expert weights accounts for only part of the time required to generate a token. |
| Oct 22 | [Comparing the fork with upstream](2026-10-22-glm53-build-comparison.md) | The two builds processed 8K at 284.20 and 284.36 tokens/s. The CLI banners exposed a separate build mismatch. |
| Oct 23 | [DeepSeek cache and DSpark](2026-10-23-deepseek41-cache-and-maya.md) | With Maya, drafting raised sustained generation from 21.2 to 29.3 tokens/s. |
| Oct 23 | [GLM-Flash speculation](2026-10-23-maya-glm53-speculation.md) | On four V620s, mean generation increased from 19.9 to 31.6 tokens/s. |
| Oct 28 | [Choosing Maya for Galactus](2026-10-28-maya-priority-and-upstream-status.md) | I reviewed the engine results and the remaining work on the fork. |
| Oct 28–29 | [DeepSeek chunks and transfer buffers](2026-10-28-maya-prefill-and-regression.md) | A 32K chunk and an 800 MiB ring gave about 480 tokens/s at the 64K target. |
| Oct 29 | [Checking a fresh 64K request](2026-10-29-maya-production-64k.md) | Maya v1.1.36 processed 65,568 tokens at 488.6 tokens/s with no cache hits. |
| Oct 29 | [Restoring Open WebUI responses](2026-10-29-openwebui-settings-and-next-steps.md) | I kept the working settings and deferred the remaining interface changes. |
| Oct 29 | [Sparse model designs](2026-10-29-sparse-architecture-research.md) | Four proposals for testing memory use and computation remain open. |
| Oct 29 | [What I learned from llamda](2026-10-29-llamda-experimental-fork-retrospective.md) | I withdrew the performance announcement after the build comparison. |
| Oct 30 | [Repeating the long requests](2026-10-30-maya-v1141-benchmark.md) | Maya v1.1.41 processed the two fresh 64K prompts at 469.6 and 485.6 tokens/s. |

## November 2026

After testing [the GPU allocation](2026-11-10-maya-dual-model-production.md) for two resident models, I examined how Open WebUI and Hermes selected models, supplied context and executed tools.

| Date | Entry | Observation or question |
|---|---|---|
| Nov 1–3 | [Gufo on SilverSurfer](2026-11-02-silversurfer-gufo.md) | Qwen3.8-Flash-Next generated 318 tokens at 29.85 tokens/s on battery. |
| Nov 2 | [Checking Maya v1.1.49](2026-11-02-maya-v1149-production-recheck.md) | Fresh requests ran at 461.1 and 480.9 tokens/s for the 32K and 64K targets. |
| Nov 2 | [One GPU versus four](2026-11-02-maya-gpu-cache-matrix.md) | Nine configurations completed. Of 54 long requests, 18 processed the prompt without reuse. |
| Nov 2–8 | [Dividing GPU memory](2026-11-02-maya-release-and-capacity-planning.md) | I considered how much room to leave for a second service. |
| Nov 4–8 | [Tool access and isolation](2026-11-04-to-08-harness-tools-and-isolation.md) | I examined which parts of the agent select, execute and report a tool call. |
| Nov 5 | [Testing DeepSeek writing style](2026-11-05-deepseek-style-and-heretic-plan.md) | I designed a comparison of writing, accuracy and refusal behavior. No weights changed. |
| Nov 5 | [Maya v1.1.54 on four cards](2026-11-05-maya-v1154-prefill-and-peer-ar.md) | The default reached 479.4 tokens/s at 64K. Neither requested peer transport ran. |
| Nov 9 | [Alternative Qwen deployments](2026-11-09-throughput-models-and-alternative-hardware.md) | I estimated bandwidth requirements for other hardware and placements. |
| Nov 9 | [DeepSeek on two V620s](2026-11-09-deepseek-tp2-and-tp4.md) | Mean decode was 29.0 tokens/s. The later TP4 request ran as TP2. |
| Nov 9 | [DeepSeek FP16-output prefill](2026-11-09-deepseek-fp16-prefill.md) | At 32K the median reached 589.70 tokens/s. Answer quality remains unmeasured. |
| Nov 9 | [Fitting full GLM-5.3](2026-11-09-full-glm53-placement.md) | Correcting the layer boundaries allowed the benchmark to finish at 6.7 tokens/s mean decode. |
| Nov 9 | [GLM-Flash reserve memory](2026-11-09-glm-flash-reserve-and-speculation.md) | After I reduced the reserve, mean generation rose from 18.7 to 21.5 tokens/s. |
| Nov 9 | [GLM-Flash chunk size](2026-11-09-glm-flash-prefill-chunks.md) | After increasing the workspace, 16K chunks proved about 21% slower than 8K on long prompts. |
| Nov 9 | [GLM-Flash KV precision](2026-11-09-glm-flash-kv-cache.md) | INT8 improved mean generation by 11–13% across the paired comparisons. |
| Nov 10 | [Two resident Maya services](2026-11-10-maya-dual-model-production.md) | I assigned GPUs 0–1 to DeepSeek 1017 and 2–3 to GLM-Flash. I measured each model separately. |
| Nov 11–13 | [Connecting Open WebUI to Maya](2026-11-11-openwebui-services-and-access.md) | I corrected the container firewall rules and repeated the access checks. |
| Nov 11–15 | [Returning terminal output and files](2026-11-11-openwebui-terminal.md) | Selecting the terminal in the chat exposed the generated presentation for download. |
| Nov 11–15 | [Docling and document retrieval](2026-11-11-to-15-docling-and-retrieval.md) | One CPU conversion took 31.04 seconds. Extending the timeout allowed a later conversion to finish. |
| Nov 12–13 | [Hermes routing and compaction](2026-11-12-hermes-routing-and-compaction.md) | I moved auxiliary work to Qwen and lowered the reported compaction trigger to 20%. |
| Nov 12–13 | [Research instructions](2026-11-12-hermes-and-openwebui-prompts.md) | I tested a narrower set of instructions in the existing profile. |
| Nov 13 | [Resuming an investigation after context compression](2026-11-13-context-compression-test-plan.md) | I designed a test of fact retention and recovery of unfinished work. |
| Nov 13 | [Search and delegation](2026-11-13-hermes-search-and-delegation.md) | One automatic handoff completed. Search and routing remained intermittent. |
| Nov 14–15 | [Reasoning effort in Open WebUI](2026-11-15-openwebui-reasoning-effort.md) | The models differed in how much research they did. I added controls for individual requests. |
| Nov 15 | [Hermes prompt overhead](2026-11-15-harness-overhead-and-delegation.md) | The CLI reported 72,638 bytes for instructions and 30 tool schemas combined. |
| Nov 15 | [Shared agent memory](2026-11-15-shared-agent-memory-exploration.md) | I planned a test of whether two agents could retrieve one another's findings. |
| Nov 15 | [LM Studio and REA on Magneto](2026-11-15-magneto-rea-lm-studio.md) | Correcting the Node search path allowed registration to complete. |
| Nov 15–16 | [Context limits in REA](2026-11-15-rea-context-and-opencode.md) | A context overflow prompted a review of tool schemas, result size and the OpenCode workflow. |
| Nov 16–19 | [Classroom demonstration](2026-11-16-rea-classroom-demo.md) | I revised the 75-minute workshop and added follow-up instructions for Windows and macOS. |
| Nov 26 | [Choosing specialized models](../Reference/2026-12-model-selection.md#specialized-models) | I compared selection criteria for speech, translation, OCR, retrieval and other tasks. |

## December 2026

I retested full GLM-5.3, updated DeepSeek and evaluated NemoChonk Nano on SilverSurfer. In the agent experiments I examined which model received a request and how much of the source document reached it.

| Date | Entry | Observation or question |
|---|---|---|
| Dec 3–4 | [Full GLM-5.3 on four GPUs](2026-12-03-to-04-maya-full-glm53-retest.md) | After tuning, 8K prefill rose from 44 to 96 tokens/s. I tested fresh prompts through 128K. |
| Dec 8 report | [Qwen4 on the MacBook M2 Max](2026-12-08-macbook-qwen4-35b-benchmark.md) | I compared single requests from 1K to 64K and batches of up to eight. |
| Dec 10 | [DeepSeek delegating to Qwen4](2026-12-10-hermes-delegation.md) | One tool inventory took 19.58 seconds. I examined what the citation tools could verify. |
| Dec 15–16 | [DeepSeek 1214 on Galactus](2026-12-16-deepseek-1214.md) | The `tp2` case read 8K at 353 tokens/s. Both baselines measured 169. |
| Dec 19–21 | [NemoChonk Nano on SilverSurfer](2026-12-21-gufo-nano.md) | Gufo rejected the Q8 export. Q4 loaded in 14.404 seconds and appeared in Hermes. |
| Dec 20–21 | [Web extraction and citation retention](2026-12-21-hermes-extraction.md) | The extractor returned 92,033 characters. The amount sent to the model remains unknown. |
| Dec 21–22 | [Moving 3.7T of model files](2026-12-22-galactus-model-storage.md) | I kept the `/models` path and reduced the container root quota from 8T to 64G. |
| Dec 22–25 | [Kimi and Mistral as reviewers](../Reference/2026-12-model-selection.md#kimi-as-a-reviewer) | I considered expert traffic, prompt length and the cost of a second review. |
| Dec 26 | [Local AI assistance for Technicomp Benchtop Linux](2026-12-26-personal-assistant.md) | I plan to switch from Claude to my local assistant for Benchtop Linux development by year-end. I outlined how I would measure the time required to complete a development task. |

The [multi-server investigation](../Model%20Hosting/Agents/Model%20Routing.md) describes the routing and privacy tests I plan to conduct.

## Undated runs

| Model or machine | Entry | Observation or question |
|---|---|---|
| DeepSeek V4 | [Early DSpark tests](undated-deepseek-v4-dspark-investigation.md) | Hand timings, a conflicting threshold result and the subsequent common-build comparison. |
| Magneto | [Qwen3.8-27B with oMLX](undated-magneto-omlx-qwen38.md) | Neural Engine operation counts and thermal readings help interpret the prefill tests. |
| GLM-Flash | [Expert placement](undated-glm53-flash-placement.md) | Automatic placement reached 19.1–19.4 tokens/s. I could not recover the tensor distribution. |
| DeepSeek V4.1 | [Loading the drafter](undated-deepseek41-dspark.md) | The target ran at 11.2 tokens/s. The draft model ran out of GPU memory. |
| GLM-Flash | [Requesting an 80 GiB expert cache](2026-10-29-glm53-expert-cache.md) | I have a benchmark but no matched run with the cache disabled. |

## Supporting material

[Data tables](../Test%20Results/Data%20Tables/) · [Raw captures](../Test%20Results/Raw%20Data/) · [Reference notes](../Reference/README.md) · [Earlier filenames](filename-map.md) · [Reproducing the measurements](../Test%20Results/REPRODUCE.md)
