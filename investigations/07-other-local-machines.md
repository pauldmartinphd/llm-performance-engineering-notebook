# 7. Inference on machines with unified memory

[Previous: sharing Galactus](06-sharing-galactus.md) · [Investigations](README.md) · [Next: research agents](08-research-agents.md)

If I could run a model on a laptop while Galactus was busy with another request, I could give it a piece of the work without taking any of the memory channels or GPUs away from the first model. Before I could decide which jobs to give it, I wanted to find out how quickly it could do them on its own.

When I ran out of memory on a V620, I could often move some of the weights to system RAM. On a machine where the CPU and GPU share memory, moving an allocation does not give me another pool of physical RAM. I wanted to understand which limits I would encounter on two such machines, Magneto and SilverSurfer.

I used oMLX on Magneto and Gufo on SilverSurfer. Since the models and software differed as well as the hardware, I compare the changes I made on each machine separately.

## Magneto Execution Paths

Magneto is a 14-inch MacBook Pro with an M2 Max, 38 GPU cores, and 64 GB of unified memory. I tested Qwen3.8-27B with oMLX, including Lightning MTP and Apple's Neural Engine, or ANE.

The initial single-request baseline had MTP enabled and ANE prefill disabled. At 4K context it measured **156.1 tokens/s prompt processing and 16.4 tokens/s generation**. At 16K it measured 152.9 and 19.1. These are different prompt depths, not repetitions of one test.

After ANE tuning, the measured prompt rates rose to **170.1 at 4K and 165.6 at 16K**. That was about 8–9% above the initial rows. Generation was slower in those runs, although the reported full-request time still fell. The tuner had predicted a larger improvement, so its estimate could not substitute for the benchmark.

The [model record](../results/qwen-3.8-27b.md) preserves the full context sweep, a later screenshot, draft statistics, and timing details. Some early rows survive as conversation transcriptions rather than original benchmark exports. Thermal state was not matched across all runs, so I cannot assign the whole difference to ANE.

## DFlash Compatibility

I then requested DFlash with tuned ANE and Lightning MTP off. The measured generation rate was lower: 15.5 tokens/s at 4K and 11.2 at 16K. The corresponding initial MTP rows were 16.4 and 19.1.

The logs showed ANE enabled in the settings but doing no MLP or GDN operations. They also reported a slower attention path. This means the intended combination was not the combination actually tested. The trial was a useful failure, but it could not establish the performance of a correctly running ANE-plus-DFlash configuration.

I also investigated the difference from a higher M2 Max leaderboard result. A chip name and RAM size do not identify the laptop chassis. The record contains thermal observations, but no matched comparison proving that chassis or cooling caused the gap. The [oMLX discussion](../results/lab-notebook/undated-magneto-omlx-qwen38.md) preserves that uncertainty.

## SilverSurfer Memory Allocation

SilverSurfer is an HP ZBook Ultra G1a with a Ryzen AI Max+ PRO 395 and 128 GB of shared memory. I used openSUSE Aeon and a Podman container to run Gufo 0.28.1 with Qwen3.8-Flash-Next UD-Q4_K_XL and an MTP predictor.

The first attempts failed for different reasons. One could not open the model file because of access restrictions. After that was addressed, the model failed with an allocation error. Memory diagnostics and later configuration changes were therefore separate parts of the investigation.

The initial system reported about 94 GiB of host memory with a 32 GiB firmware reservation for the GPU. Later, a successful load had about 119,129 MiB available beforehand. Kernel memory limits had changed, and a smaller firmware reservation had been recommended. The final BIOS value was not captured, so I cannot credit one setting alone with the fix.

The successful runtime reported about 97.65 GiB of GPU-device memory in use. On a shared-memory machine, that is not a separate physical pool to add to the host-memory counters. It does show that the GPU could use more than the initial firmware-reserved slice.

## Battery-Powered Performance

The direct API timing event records **318 generated tokens at 29.85 tokens/s on battery**, after a 63-token prompt. The model loaded in about 25 seconds. The server requested a 262,144-token context ceiling, but the short completion did not test that capacity.

A later Jan discussion reports 539–740 tokens/s for newly processed prompt tokens as the conversation grew to 54,781 total tokens. The original attachment behind those figures is missing, so those values have weaker support than the retained timing JSON. They also include conversation history and cache reuse, which differ from a fresh long-prompt sweep.

The [full SilverSurfer entry](../results/lab-notebook/2026-11-02-silversurfer-gufo.md) keeps the container launch, memory readbacks, failures, model-ID correction, and timing event.

## Two December tests

With [NemoChonk Nano](../results/lab-notebook/2026-12-21-gufo-nano.md), SilverSurfer had room to load the Q4 export in 14.404 seconds. Gufo reported a single session. The Q8 attempt had failed at provider selection, before the log gave me any reason to suspect a shortage of memory.

The [December MacBook benchmark](../results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) raised a different question. A batch of eight Qwen4 requests produced more tokens per second in aggregate than one request, but the average wait for the first token rose from 1.36 to 16.10 seconds. The output omits the chip and RAM, so I cannot attribute those measurements to Magneto.

## Hermes and Local Qwen Delegation

On [November 12–13](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md) I paired DeepSeek on Galactus with Qwen3.6-35B-A3B through oMLX on Magneto. I gave Qwen the job of summarizing long pages and compressing the conversation. To have Qwen perform a search for DeepSeek, I also had to change the model assigned to delegated tasks.

An obvious problem with asking a smaller model to summarize a larger model’s conversation is that the conversation may already be too large to give it. Half of DeepSeek’s 1,048,576-token window was twice Qwen’s declared capacity of 262,144 tokens. I lowered the compression threshold from 50% to 20%. I still needed to measure the complete request, including the instructions and tools, and see how much Qwen retained.

In the [search tests](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) the shell and Desktop used different environments. Installing DDGS in the one Desktop used made the tool available. DuckDuckGo still returned results intermittently. I saw a Qwen lookup complete in a reported 31 seconds and an automatic handoff produce an answer with sources. On other attempts DeepSeek either did the work itself or repeated the search. I considered SearXNG but did not deploy it.

I [revised the research instructions](../results/lab-notebook/2026-11-12-hermes-and-openwebui-prompts.md) to address some of the duplication. I kept the proposed replacement prompts separate from the narrower changes I tried. I have no comparison of answer quality before and after those changes.

## Harness Overhead and Persistent Knowledge

The [November learning notes](../results/lab-notebook/2026-11-04-to-08-harness-tools-and-isolation.md) separate model tool formats, server translation, and harness execution. They also preserve proposed isolation and compatibility checks. Open WebUI already provided much of the desired tool workflow; another harness needed to justify its additional context and orchestration cost.

On November 15, the [Hermes CLI report](../results/lab-notebook/2026-11-15-harness-overhead-and-delegation.md) listed 25,631 bytes of system instructions and 47,007 bytes of schemas for 30 tools. The 72,638-byte sum is not a token count or captured Desktop payload. It motivates a matched latency test, but no Open WebUI control establishes the cause of the perceived slowdown. Same-model and mixed-model delegation comparisons also remain open.

The [compression plan](../results/lab-notebook/2026-11-13-context-compression-test-plan.md) would test whether a fresh agent can recover exact state and make correct next decisions after Qwen summarizes a synthetic investigation. In the [shared-memory exploration](../results/lab-notebook/2026-11-15-shared-agent-memory-exploration.md), I wanted to verify shared recall through Hindsight and an independent Oh My Pi request before returning to the Hermes delegation issue. The plan separates the shared bank from the two agents' sessions and from an optional external process invocation. Deployment, recall, and compression results remain open.

## LM Studio Tool Integration on Magneto

The [November 15 REA setup](../results/lab-notebook/2026-11-15-magneto-rea-lm-studio.md) first encountered an older user-local Node executable shadowing the compatible Homebrew installation. Selecting Homebrew allowed setup to report Hopper installation, LM Studio MCP registration, and skill installation. Activation and provider checks were still outstanding. A later [context overflow report](../results/lab-notebook/2026-11-15-rea-context-and-opencode.md) motivated separating OpenCode's agent workflow from LM Studio's inference service; no successful comparative analysis was supplied.

The [November 16 teaching plan](../results/lab-notebook/2026-11-16-rea-classroom-demo.md) moved Ghidra to the end of the 75-minute workshop so teams could investigate the JavaScript Notes example as soon as REA was connected. Some students still needed to finish setup. The [follow-up](../results/teaching/2026-11-16-rea-workshop/follow-up.md) adds the Ghidra checks and uses executables already installed on Windows and macOS so students can investigate a native target without a separate download or build. The class record contains no completed native analysis or model comparison.

## Conclusions

I had set out to determine how much work I could move from Galactus to a laptop. I could now identify three ways of getting a misleading answer. The model might fail to allocate memory that appeared to be available, the accelerator I had selected might do no work, or the agent might never send the request to the laptop.

The [research agent investigation](08-research-agents.md) takes up the question left open by the single-session tests. How much useful work can a second agent do before I notice a delay in the first one?
