# Model hosting

[Notebook](../README.md) · [Lab log](../Lab%20Log/README.md) · [Test results](../Test%20Results/README.md) · [Reference](../Reference/README.md)

I use Galactus as the principal inference server for my research and software development. The configuration depends on whether I need one model to process a large document or several models to remain available to an agent. I record the model revision, the engine and the allocation of the GPUs together.

[Machines](Machines/README.md) · [Inference](Inference/README.md) · [Agents and tools](Agents/README.md) · [Investigations](Investigations.md) · [Findings](Findings.md) · [Results by model](../Test%20Results/Models/README.md)

## Galactus

My next configuration pairs **DeepSeek-V4.1-Flash-1214 and Mistral 5 Flash (NemoChonk Flash)**. I have yet to establish the GPU assignments or measure concurrent requests. The last pair I ran together was DeepSeek 1017 and GLM-5.3-Flash. I tested the December models separately on all four cards.

| Workload | Configuration I tested | Result and limitation |
|---|---|---|
| [Two models resident](../Lab%20Log/2026-11-10-maya-dual-model-production.md#selected-layout) | Maya on [four V620s](Machines/galactus/README.md). DeepSeek 1017 Q8 with DSpark on cards 0–1, GLM-5.3-Flash Q4 with MTP on cards 2–3. | I could switch models without reloading the weights. I timed each model separately. |
| [DeepSeek 1214](../Test%20Results/Models/deepseek-v4.1-flash.md) | Maya v1.2.19, `UD-Q8_K_XL`, DSpark, all four cards. The two Engram tables occupied about 203 GB in system RAM. | The `tp2` case measured 353 tokens/s at 8K prefill. A [fallback during calibration](../Lab%20Log/2026-12-16-deepseek-1214.md#why-a-request-for-tp2-ran-as-tp1) makes it important to verify the effective split on the next run. |
| [Full GLM-5.3](../Test%20Results/Models/glm-5.3.md) | Maya v1.1.93, `UD-Q4_K_XL`, MTP, all four cards, tuned layer split and expert placement. | Median generation reached 8.9 tokens/s. I processed a fresh 131,072-token prompt at 85.90 tokens/s. |

### Services and storage

I run Maya and Open WebUI in Proxmox CT 100. I moved the model files to [a separate ZFS dataset](../Lab%20Log/2026-12-22-galactus-model-storage.md) and kept the mount at `/models` so the existing configurations continued to refer to the same files. I run [Open Terminal](../Lab%20Log/2026-11-11-openwebui-terminal.md) in CT 104 and [Docling](../Lab%20Log/2026-11-11-to-15-docling-and-retrieval.md) in CT 105.

The [November layout](Machines/galactus/GPU%20Sharing.md#deployment) used ports 8081 and 8082. The [four-card DeepSeek service](../Lab%20Log/2026-12-16-deepseek-1214.md#the-missing-pack) used 8081 and conflicted with both services from that layout.

### Next measurement

I want to know how much longer I wait for the next token when a second model starts reading a document. I will time each model on its assigned cards, then repeat the requests with overlapping prefill and generation. Both pairs of cards share the EPYC’s memory channels. The [GPU sharing notes](Machines/galactus/GPU%20Sharing.md#the-next-pair) describe the comparison with a second host.

## Other machines

| Machine | What I have established | What remains open |
|---|---|---|
| [Magneto](Machines/magneto/README.md) | I ran [Qwen3.8-27B in oMLX](../Test%20Results/Models/qwen-3.8-27b.md) and used local Qwen for tasks assigned by Hermes. | On my MacBook M2 Max the [Qwen4 batch test](../Lab%20Log/2026-12-08-macbook-qwen4-35b-benchmark.md) increased throughput and the wait for the first token. I need to measure that delay with an interactive request. |
| [SilverSurfer](Machines/silversurfer/README.md) | Gufo generated a [Qwen response on battery](../Test%20Results/Models/qwen-3.8-flash-next.md). In December I loaded [NemoChonk Nano](../Lab%20Log/2026-12-21-gufo-nano.md) and selected it in Hermes. | The Nano result measures loading. I still need a timed completion and a test of one interactive request while a worker is busy. |
| [Borg and Vision](Machines/README.md) | I recorded the hardware available for additional tests. | I have no inference measurements for either machine. |

## Applications of the system

I use the assistant to run code and locate material in my documents. For [Benchtop Linux development](../Lab%20Log/2026-12-26-personal-assistant.md) I want to compare a single model reading the complete record with a model working from passages selected by a smaller one. I keep that comparison, web browsing and citation verification with [agents and tools](Agents/README.md).
