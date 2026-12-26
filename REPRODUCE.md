# Reproducing the measurements

The procedure depends on the engine, the checkpoint and the question I was trying to answer. The [measurement guide](results/methodology.md) defines the metrics and controls. For a repeat run I start with the dated entry and check which inputs, configurations and logs are available.

## Recorded configurations

| Test | What I can reconstruct |
|---|---|
| [DeepSeek 1214](results/lab-notebook/2026-12-16-deepseek-1214.md) | Maya v1.2.19 reported `f8cbd3e0+changes`. I have [six case summaries](results/data/maya-deepseek-1214.csv) and the [calibration output](results/raw-logs/2026-12-local-inference/README.md). The local changes, generated configurations and effective tensor splits for the six cases are missing. |
| [Full GLM-5.3](results/lab-notebook/2026-12-03-to-04-maya-full-glm53-retest.md) | Start with the completed baseline and Batch K on v1.1.93. The short benchmark and fresh long-prompt runs used different requests. |
| [November GPU split](results/lab-notebook/2026-11-10-maya-dual-model-production.md) | The [archive](results/raw-logs/2026-11-10-maya-collection/README.md) maps the test scripts, configurations, requests and responses. Some production filenames survive only in the discussion. |
| [October prefill tests](investigations/05-tuning-long-prompts.md) | The [scripts](experiments/README.md) include the completed chunk and ring sweep and the interrupted layout sweep. Preserve each run's cache and layout checks. |
| [August baseline](results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md) | Use the stock build, the 2 TB memory configuration and the thread count specified for each model. |
| [July scheduler](patches/README.md) | Use the original build, distribution alone and the combined patch with identical prompt and microbatch lengths. |
| [March installation](results/lab-notebook/2026-03-23-galactus-build.md) | The compiler, device and server commands describe the original container and storage layout. The [December migration](results/lab-notebook/2026-12-22-galactus-model-storage.md) changed the backing dataset while preserving `/models`. |

For [Gufo on SilverSurfer](results/lab-notebook/2026-11-02-silversurfer-gufo.md), record the image revision, model shards, predictor, firmware reservation, reported memory limits, session count and power source. The [December Nano test](results/lab-notebook/2026-12-21-gufo-nano.md) reached the listener and model picker. A throughput comparison would also require a timed completion.

I ran the [Qwen4 benchmark on my MacBook M2 Max](results/lab-notebook/2026-12-08-macbook-qwen4-35b-benchmark.md) with the engine set to `Auto`. For a repeat run, record the engine selected at runtime, the benchmark version and the amount of unified memory.

## October 23 Maya measurements

The [GLM experiment record](results/lab-notebook/2026-10-23-maya-glm53-speculation.md) preserves the actual v1.1.24 HIP arguments, environment, and configuration names used for the 31.6/19.9 tokens/s A/B test. I run the two configurations separately with other inference engines stopped:

```sh
cd /opt/project-maya
./maya.sh --backend hip --bench --config maya-ud-q4_k_xl-hip.json
./maya.sh --backend hip --bench --config maya-glm-no-spec-hip.json
```

The second file must be a copy of the first with `MAYA_GLM_NO_SPEC=1` in its environment. I preserve each benchmark output before the next run overwrites `maya-bench.txt`. These are the filenames printed during measurement; the later requested renames are recorded separately. On this HIP build, `--calibrate` did not tune the GLM engine. The [DeepSeek record](results/lab-notebook/2026-10-23-deepseek41-cache-and-maya.md) documents its different successful calibration path and the CLI command that returned without testing.

## Building llama.cpp for Galactus

I build llama.cpp for my GPU backend and record the commit, build options, and loaded backend libraries. The Galactus measurements used ROCm. CUDA, Metal, and Vulkan share scheduler code, but this repository does not establish the patch's performance on those backends.

I choose an MoE GGUF whose routed experts must live in RAM, and record the exact export, quantization, shard names, and sizes. I compile STREAM (`stream.c`) for the machine. I record the memory population, channel count, configured transfer rate, CPU topology, GPU placement, and available VRAM. These details distinguish a repeat measurement from a comparison between different configurations.

## Memory Bandwidth

I run STREAM across a thread-count sweep. For ordinary stores that incur read-for-ownership traffic, the corrections used here are Scale ×1.5 and Add/Triad ×4/3. Copy needs no correction when compiled to non-temporal stores. I check the generated store behavior before applying these factors on another system; an adjusted rate above the theoretical DRAM peak is a reason to investigate the assumption. The [diagnostic script](experiments/galactus-diag.sh) and [Galactus STREAM capture](hardware/galactus/galactus_triad.txt) provide the recorded procedure and output.

I use the result to estimate decode time:

```
time_per_token ≈ C + bytes_read_per_token / bandwidth
```

The bytes term is the active-expert footprint at the chosen quantization. `C` represents the remaining cost for the configuration; the GLM-5.2 investigation estimated about 90 ms on Galactus. I fit and check that term for my model and placement. A large gap between prediction and measurement leaves two possibilities to check: the setup and the model's assumptions.

## Prefill and Decode Baselines

I substitute the model path and one thread count per run:

```bash
llama-bench -m <model> -ngl 99 -ot "exps=CPU" -fa 1 \
  -t <threads> -b 8192 -ub 8192 -p 8192 -n 128 -r 2 -o md
```

I sweep thread counts rather than assuming that all logical CPUs will help. Galactus's GLM-5.2 decode peaked around 24–32 threads and slowed sharply when the sweep reached SMT siblings. Other models and prefill had different optima.

Set `-ub` explicitly and keep `-p` large enough for the intended micro-batch: in the recorded builds, `-p` clamps the effective `n_ubatch`. Asking for `-ub 8192` with `-p 512` still tests the smaller regime. I record the effective values from the run. The [August baseline](results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md) used f16 KV; the April runs used q8_0 and smaller prompts.

## Scheduler Placement

```bash
GGML_SCHED_DEBUG=2 llama-bench -m <model> -ngl 99 -ot "exps=CPU" -fa 1 -v \
  -t 32 -b 512 -ub 512 -p 512 -n 0 -r 1 > sched.txt 2>&1
grep '## SPLIT' sched.txt | sed -E 's/.*: (GPU?[0-9]|CPU|ROCm[0-9]|CUDA[0-9]).*/\1/' | sort | uniq -c
```

I adapt the backend names and thread count for my machine. This small-batch run checks placement; it is not the large-batch throughput benchmark. `-v` is required because llama-bench otherwise suppresses the scheduler log.

Concentration on one GPU is a reason to inspect the [prefill patch](patches/prefill/README.md). On Galactus, balancing the split counts alone did not improve throughput: the routing-index synchronization also had to change. An equal histogram establishes placement, not a speedup.

## Patch Comparison

I follow the patch note's source anchors, build instructions, and two checks. I hold the model, flags, loading mode, and hardware state constant across stock and patched runs. I confirm the changed split distribution, measure large-batch prefill, and check decode for regressions. The recorded gain was 13.7% on GLM-5.2; the four-model comparison on the August build remains open.

The July commands use `-mmp 0` for pinned host loading. The [Session 10 interval notes](results/lab-notebook/undated-deepseek-v4-dspark-investigation.md) record its later replacement by `--load-mode none`; `-dio 1` maps to `--load-mode dio`. I use the flags supported by the build under test and record the buffer type actually allocated.

## Speculative Decoding

For the tested exports, GLM-5.2 used `--spec-type draft-mtp --spec-draft-n-max 2`. DeepSeek-V4-Flash used `--spec-type draft-dspark --spec-draft-n-max 3`, with the block-5 drafter in VRAM. The [model notes](results/README.md) give the files and conditions. These are starting points for a sweep, not established optima for other models or prompts.

Sweep `n-max` from 1 to 5 with the prompt, context, sampling settings, placement, and fitter state held constant. I use an explicit context size (`-c`): the tested 1M-context model otherwise attempted a KV allocation that exhausted VRAM. I record the baseline and repetitions, generated token count, acceptance rates, and timings. The Galactus tests used greedy decoding and mostly one technical-prose prompt; p-min truncation did not establish an improvement for that workload.

I use llama-server's JSON timings or capture llama-cli through a pseudo-terminal. On the Linux test host, `script -q <file> -c "<command>"` preserves terminal output; piping llama-cli or relying on its log file lost timing lines in the recorded builds. llama-bench did not support speculation in these experiments. I keep the tool difference explicit when comparing its baseline with a llama-cli result.

## Evidence

I keep raw output alongside the [CSV extracts](results/data/). I record date, experiment, configuration (including exact flags and build), metric, value, and source. I preserve individual repetitions and explain what a reported ± value represents. The speculative repeats in the August common baseline show about 9% timing variation, so a single run cannot reliably distinguish nearby settings.

I record failed runs, unsupported configurations, and null results as well as improvements. The [negative-results table](takeaways/refuted-hypotheses.md) is specific to the tested workload and machine; it helps prioritize new experiments without ruling out different behavior elsewhere.

## oMLX measurements on Apple Silicon

The workflow above describes Galactus/llama.cpp. [Magneto's oMLX record](results/qwen-3.8-27b.md) is separate. A Mac comparison depends on the model identifier and chassis as well as chip/GPU-core count, RAM, macOS and oMLX/MLX versions, model repository/revision, and recipe. The leaderboard's chip/RAM label does not identify chassis.

The recorded benchmark conditions include the corpus, context and generation lengths, full/quick warm-up, ANE-aligned prompt setting, cache state, and acceleration toggles. Single-request PP/TG and continuous-batching throughput are separate metrics. Thermal comparisons also depend on power mode, adapter, cooling conditions, and the timing of powermetrics relative to prefill and decode. A thermal snapshot does not establish the state of an entire sweep.

The initial recorded configuration used Lightning MTP on and ANE Prefill, SpecPrefill, DFlash, VLM MTP, and TurboQuant KV off. It provides a reference with MTP active; no MTP-off control was recorded. Since the model/MLX revisions, macOS build, full benchmark recipes and original logs were not retained, the evidence in [the Magneto measurements](results/lab-notebook/undated-magneto-omlx-qwen38.md) does not support exact reproduction of those runs. My settings at the end of the investigation are logged in the [model note](results/qwen-3.8-27b.md).

## Repeating the agent experiments

For [the November search](results/lab-notebook/2026-11-13-hermes-search-and-delegation.md), the first question is whether the parent actually asked Qwen to perform the lookup. For [the December inventory](results/lab-notebook/2026-12-10-hermes-delegation.md), the worker record identifies the model and elapsed time, but the task description alone cannot reproduce the tools installed on that Mac.

I would use the [public assertions from the notebook](investigations/08-research-agents.md#criteria-for-verifying-an-assertion) as a repeatable task. I would retain the source revision and record the [model, tool and timing information](results/methodology.md#measuring-a-delegated-task) for each request. To check what leaves the machines I would use synthetic text and repeat the test with a failed retrieval. This is the procedure I propose for the [multi-server comparison](investigations/09-routing-work.md). I have no completed run of that comparison to reproduce yet.
