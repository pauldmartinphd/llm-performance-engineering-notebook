# 7. Unified-Memory Systems

[Previous: sharing Galactus](06-sharing-galactus.md) · [Experiments](README.md) · [Findings](../takeaways/general-principles.md)

## Objective

Galactus separates system RAM from GPU memory. We also wanted to understand machines where the CPU and GPU share a larger memory pool. Would that make large local models easier to host, and which limits would remain?

The notebook contains two separate investigations: oMLX on an M2 Max MacBook Pro called Magneto, and Gufo on a Ryzen AI Max+ laptop called SilverSurfer. They use different models and software. Their results describe each machine; they do not form a controlled hardware ranking.

## Magneto Execution Paths

Magneto is a 14-inch MacBook Pro with an M2 Max, 38 GPU cores, and 64 GB of unified memory. We tested Qwen3.8-27B with oMLX, including Lightning MTP and Apple's Neural Engine, or ANE.

The initial single-request baseline had MTP enabled and ANE prefill disabled. At 4K context it measured **156.1 tokens/s prompt processing and 16.4 tokens/s generation**. At 16K it measured 152.9 and 19.1. These are different prompt depths, not repetitions of one test.

After ANE tuning, the measured prompt rates rose to **170.1 at 4K and 165.6 at 16K**. That was about 8–9% above the initial rows. Generation was slower in those runs, although the reported full-request time still fell. The tuner had predicted a larger improvement, so its estimate could not substitute for the benchmark.

The [model record](../results/qwen-3.8-27b.md) preserves the full context sweep, a later screenshot, draft statistics, and timing details. Some early rows survive as conversation transcriptions rather than original benchmark exports. Thermal state was not matched across all runs, so we cannot assign the whole difference to ANE.

## DFlash Compatibility

We then requested DFlash with tuned ANE and Lightning MTP off. The measured generation rate was lower: 15.5 tokens/s at 4K and 11.2 at 16K. The corresponding initial MTP rows were 16.4 and 19.1.

The logs showed ANE enabled in the settings but doing no MLP or GDN operations. They also reported a slower attention path. This means the intended combination was not the combination actually tested. The trial was a useful failure, but it could not establish the performance of a correctly running ANE-plus-DFlash configuration.

We also investigated the difference from a higher M2 Max leaderboard result. A chip name and RAM size do not identify the laptop chassis. The record contains thermal observations, but no matched comparison proving that chassis or cooling caused the gap. The [dated discussion](../results/lab-notebook/undated-magneto-omlx-qwen38.md) preserves that uncertainty.

## SilverSurfer Memory Allocation

SilverSurfer is an HP ZBook Ultra G1a with a Ryzen AI Max+ PRO 395 and 128 GB of shared memory. We used openSUSE Aeon and a Podman container to run Gufo 0.28.1 with Qwen3.8-Flash-Next UD-Q4_K_XL and an MTP predictor.

The first attempts failed for different reasons. One could not open the model file because of access restrictions. After that was addressed, the model failed with an allocation error. Memory diagnostics and later configuration changes were therefore separate parts of the investigation.

The initial system reported about 94 GiB of host memory with a 32 GiB firmware reservation for the GPU. Later, a successful load had about 119,129 MiB available beforehand. Kernel memory limits had changed, and a smaller firmware reservation had been recommended. The final BIOS value was not captured, so we cannot credit one setting alone with the fix.

The successful runtime reported about 97.65 GiB of GPU-device memory in use. On a shared-memory machine, that is not a separate physical pool to add to the host-memory counters. It does show that the GPU could use more than the initial firmware-reserved slice.

## Battery-Powered Performance

The direct API timing event records **318 generated tokens at 29.85 tokens/s on battery**, after a 63-token prompt. The model loaded in about 25 seconds. The server requested a 262,144-token context ceiling, but the short completion did not test that capacity.

A later Jan discussion reports 539–740 tokens/s for newly processed prompt tokens as the conversation grew to 54,781 total tokens. The original attachment behind those figures is missing, so those values have weaker support than the retained timing JSON. They also include conversation history and cache reuse, which differ from a fresh long-prompt sweep.

The [full SilverSurfer entry](../results/lab-notebook/2026-11-02-silversurfer-gufo.md) keeps the container launch, memory readbacks, failures, model-ID correction, and timing event.

## Hermes and Local Qwen Delegation

The [November 12–13 Hermes setup](../results/lab-notebook/2026-11-12-hermes-routing-and-compaction.md) paired DeepSeek on Galactus with Qwen3.6-35B-A3B through oMLX on Magneto. Qwen was assigned compression, page summarization, and delegated work. The reported compaction trigger fell from 50% to 20% of DeepSeek's 1,048,576-token window to leave space within Qwen's declared 262,144-token context. No near-limit compression test established the final request size or summary quality.

The [research tests](../results/lab-notebook/2026-11-13-hermes-search-and-delegation.md) exposed a mismatch between the shell and Desktop environments. Installing DDGS in the active backend restored search-tool availability, but DuckDuckGo responses remained intermittent. A Qwen lookup completed in a reported 31 seconds, and an automatic handoff produced a sourced answer. DeepSeek still bypassed the worker or repeated checks in other tests. These are functional observations, not a controlled latency comparison. SearXNG was proposed but not deployed.

The [prompt record](../results/lab-notebook/2026-11-12-hermes-and-openwebui-prompts.md) separates uninstalled replacement candidates from narrower research guidance reportedly applied to the existing profile. It preserves the evaluation plan without private reference material or a claim of measured prompt-quality gains.

## Harness Overhead and Persistent Knowledge

The [November learning notes](../results/lab-notebook/2026-11-04-to-08-harness-tools-and-isolation.md) separate model tool formats, server translation, and harness execution. They also preserve proposed isolation and compatibility checks. Open WebUI already provided much of the desired tool workflow; another harness needed to justify its additional context and orchestration cost.

On November 15, the [Hermes CLI report](../results/lab-notebook/2026-11-15-harness-overhead-and-delegation.md) listed 25,631 bytes of system instructions and 47,007 bytes of schemas for 30 tools. The 72,638-byte sum is not a token count or captured Desktop payload. It motivates a matched latency test, but no Open WebUI control establishes the cause of the perceived slowdown. Same-model and mixed-model delegation comparisons also remain open.

The [compression plan](../results/lab-notebook/2026-11-13-context-compression-test-plan.md) would test whether a fresh agent can recover exact state and make correct next decisions after Qwen summarizes a synthetic investigation. In the [shared-memory exploration](../results/lab-notebook/2026-11-15-shared-agent-memory-exploration.md), I wanted to verify shared recall through Hindsight and an independent Oh My Pi request before returning to the Hermes delegation issue. The plan separates the shared bank from the two agents' sessions and from an optional external process invocation. Deployment, recall, and compression results remain open.

## LM Studio Tool Integration on Magneto

The [November 15 REA setup](../results/lab-notebook/2026-11-15-magneto-rea-lm-studio.md) first encountered an older user-local Node executable shadowing the compatible Homebrew installation. Selecting Homebrew allowed setup to report Hopper installation, LM Studio MCP registration, and skill installation. Activation and provider checks were still outstanding. A later [context overflow report](../results/lab-notebook/2026-11-15-rea-context-and-opencode.md) motivated separating OpenCode's agent workflow from LM Studio's inference service; no successful comparative analysis was supplied.

The [November 16 teaching plan](../results/lab-notebook/2026-11-16-rea-classroom-demo.md) moved Ghidra to the end of the 75-minute workshop so teams could investigate the JavaScript Notes example as soon as REA was connected. Some students still needed to finish setup. The [follow-up](../results/teaching/2026-11-16-rea-workshop/follow-up.md) adds the Ghidra checks and uses executables already installed on Windows and macOS so students can investigate a native target without a separate download or build. The class record contains no completed native analysis or model comparison.

## Conclusions

Shared memory changes the capacity problem, but it does not remove allocation limits, execution choices, thermal effects, or measurement pitfalls. On Magneto, a saved toggle did not prove that ANE ran. On SilverSurfer, physical memory capacity did not prove that the first allocation path would work.

Both investigations reinforced the same method used on Galactus: check the effective runtime, preserve the actual counters, and compare the complete request. Neither provides a matched Gufo-versus-Maya or Apple-versus-AMD benchmark. Those comparisons remain open.
