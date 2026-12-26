# Agents and tools

[Model hosting](../README.md) · [Research tasks](Research%20Tasks.md) · [Model routing](Model%20Routing.md) · [Test results](../../Test%20Results/README.md#agents-and-tools)

I use Open WebUI to work with documents and run code on Galactus. I use Hermes to examine how one model can assign part of a task to another. For these experiments I need to know which model received each request, what information it received and which tools it used.

## Document retrieval and execution

I configured [Docling and Open WebUI](../../Lab%20Log/2026-11-11-to-15-docling-and-retrieval.md) with Qwen3-Embedding-0.6B, BGE reranking, hybrid search and token-based chunks. I found the answers useful. I have yet to measure the contribution of each component or verify the rebuilt index independently.

I selected [Open Terminal](../../Lab%20Log/2026-11-11-openwebui-terminal.md) in the chat to run Python and retrieve the files it produced. I keep the [service access tests](../../Lab%20Log/2026-11-11-openwebui-services-and-access.md) with the configuration I tested. I also need to account for [information sent to external services](Model%20Routing.md#data-disclosed-to-external-services) when an agent uses a browser or search engine.

## Delegation and verification

| Task | Observed behavior | Next comparison |
|---|---|---|
| [Research](Research%20Tasks.md) | The [local extractor](../../Lab%20Log/2026-12-21-hermes-extraction.md) retained links and lost the superscript citation markers. | Check that I can follow a claim to a specific passage in the cited source. Inspect what actually reached the model. |
| [Tool use](../../Lab%20Log/2026-12-10-hermes-delegation.md) | One tool inventory delegated to Qwen4 took 19.58 seconds. I have no timing for DeepSeek doing the work alone. | Give both configurations the same task and check the inventory against the same machine. |
| [Software development](Model%20Routing.md#proposed-software-development-test) | I know from the installation record why Agama displayed UTC and GNOME later selected Eastern time. | Compare the complete record with passages retrieved by a smaller model. Check the explanation and the citations, including the time I spend reviewing them. |

I have yet to establish whether a group of specialized models can [match a larger model](Model%20Routing.md#comparison-with-a-single-larger-model) on my projects. I want to measure the accuracy of the completed work and the total elapsed time, including corrections I make myself.
