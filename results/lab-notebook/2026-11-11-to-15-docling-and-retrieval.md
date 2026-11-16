# Open WebUI: Docling extraction, retrieval settings, and a resolved conversion timeout

[All lab records](README.md) · [Related experiment: 6](../../investigations/06-sharing-galactus.md)

**Record type:** Document-pipeline deployment, one timed conversion, and qualitative retrieval checks.

**Work:** November 11–15, 2026. **System:** Open WebUI in Galactus CT 100; CPU Docling Serve in CT 105. [Evidence and source-turn ledger](../raw-logs/2026-11-11-openwebui-tools/README.md).

I added Docling in a separate container and changed Open WebUI's retrieval configuration after an answer exposed the limits of the excerpts it had received. The conversion logs establish that Open WebUI reached Docling and received extracted content. I later reported that the document answers were good, but did not supply a scored question set or a before/after retrieval benchmark. A larger conversion subsequently timed out and succeeded after I applied the proposed timeout-setting change.

Uploaded documents are private. Their names, contents, identifying excerpts, and presentation title are omitted throughout this record and its retained evidence.

## Service placement and configuration

I chose a separate LXC so document parsing had its own dependencies and resource limits, rather than adding it to the model-execution terminal or Maya's container. The requested allocation was 16 CPU cores, 16,384 MiB RAM, and a 32 GB disk, with no GPU devices. This limits the service but does not eliminate competition for Galactus's CPU and memory bandwidth.

| Setting | Recorded configuration |
|---|---|
| Container and address | CT 105, `docling`, `10.0.0.53:5001` |
| Runtime | Debian 13, Python virtual environment under `/home/docling/venv` |
| Service and user | `docling.service`, non-root `docling` |
| Executable | `/home/docling/venv/bin/docling-serve run` |
| Environment file | `/etc/docling.env`, with `DOCLING_SERVE_API_KEY` |
| Listener and workers in supplied unit | `UVICORN_HOST=0.0.0.0`, `UVICORN_PORT=5001`, `UVICORN_WORKERS=1` |
| Open WebUI extraction engine | Docling |
| Open WebUI connection | `http://10.0.0.53:5001`, API key, parameters `{}` |
| Acceleration observed | `cpu` in the conversion log |
| Model artifact observed | `docling-project/docling-models`, revision `v2.3.0`, snapshot `fc0f2d45e2218ea24bce5045f58a389aed16dc23` |

The installation command used the CPU PyTorch package index as an extra index. The direct evidence for this run's execution device is the log's `cpu` line, rather than an assumption about which packages that index guaranteed. A complete installed-package manifest was not captured.

## Conversion tests

The first `/v1/convert/source` test printed nothing while using `curl -s`, which suppressed errors. A subsequent service inspection showed completed startup and HTTP 200 from `/docs`. Retrying with `curl -sS` returned JSON with extracted Markdown from the public Docling paper. The output was intentionally cut to 600 characters, so this establishes a functioning conversion response rather than a complete document-quality check. Startup timing was a plausible explanation for the first empty result, not a confirmed diagnosis.

The private uploaded-document test provides the timed observation:

| Observation | Recorded value |
|---|---|
| Conversion start | November 11, 11:45:24 |
| Converter completion | 11:45:55; **31.04 seconds** |
| Job completion | **31.06 seconds**, one document |
| Open WebUI request | `POST /v1/convert/file` from CT 100 at `10.0.0.51` |
| HTTP result | **200** at 11:45:56 |
| Device | CPU |

The same log was pasted again later in the conversation. It is one conversion, not a second run. Page count, OCR workload, total upload/indexing time, and a repeated sample were not recorded, so it cannot support a pages-per-second rate or an embedding-throughput result. The later deletion-of-result messages identify different task IDs in different lines; they should not all be attributed to this conversion.

## Extraction, retrieval, and filesystem access were different paths

The model initially reported that it could see retrieved excerpts but could not open the original PDF in its execution filesystem. The Docling log showed successful conversion, so the symptom did not establish an extraction failure. It instead raised two separate questions: how much extracted text Open WebUI supplied to the model, and whether the original upload was copied into Open Terminal.

The discussion distinguished these modes:

- **Focused Retrieval:** use selected chunks for a question, which can omit material needed for a whole-document summary.
- **Using Entire Document:** select the per-file full-context option when the complete extracted text fits and the task needs it. The configured 1M context ceiling is not a demonstrated reliable recall capacity.
- **Chat Uploads → Default versus Filesystem:** the former was described as using Open WebUI's extraction path, while the latter makes the original file available to the terminal. A terminal file path and retrieved text are not interchangeable evidence of access.

I mentioned a roughly 1,500-page document. The conversation proposed a Knowledge base and targeted retrieval for it, with questions drawn from the middle and end and exact-identifier checks. Page-based token estimates were not measurements of that document. No completed size-based automatic routing filter was built. The discussion's comparisons with hosted ChatGPT and Claude upload behavior remain historical source claims, not independently established product limits or a reason to assume this file would fit.

## Retrieval configuration selected

The prior assistant read the initial screenshots as showing `all-MiniLM-L6-v2`, character chunks of 1000 with overlap 100, embedding batch size 1, Top K 3, and hybrid search off. The screenshot binaries were not supplied with the export. After an intermediate hybrid-search/Top K 10 proposal, I requested one complete configuration. The final table selected:

| Setting | Selected value |
|---|---|
| Extraction engine and parameters | Docling; `{}` |
| Bypass Embedding and Retrieval | Off |
| Full Context Mode | Off |
| Text Splitter | **Token (Tiktoken)** |
| Markdown Header Text Splitter | On |
| Chunk size / overlap / minimum-size target | 512 / 64 / 100 |
| Embedding engine | Default, SentenceTransformers |
| Embedding model | `Qwen/Qwen3-Embedding-0.6B` |
| Embedding batch size | 16 |
| Hybrid Search | On |
| Enrich Hybrid Search Text | On |
| Reranking engine | Default, SentenceTransformers |
| Reranking model | `BAAI/bge-reranker-v2-m3` |
| Reranking batch size | 32 |
| Top K / Top K Reranker | 20 / 8 |
| RAG template, BM25 weight, relevance threshold | Leave at defaults |
| File-extension, upload-size/count, and image-compression limits | Leave blank in the discussed form |
| Google Drive and OneDrive integrations | Off |

I replied “Done” after the setup instructions and later reported that the system was giving good answers about the document. This records the selected settings and a favorable qualitative outcome. It does not independently prove that every field saved, the chosen embedding model loaded, the reranker ran, or reindexing completed. The supplied Open WebUI journal tail mainly contained successful terminal-panel polling, not embedding or reranking events. The assistant's subsequent claim that the complete new retrieval stack was confirmed went beyond that evidence.

The stated rationale was to combine keyword matching for exact identifiers with semantic retrieval, retrieve a larger candidate set, and rerank it before answering. The settings are operating choices, not measured optima. The 0.6B embedding model was chosen for local CPU practicality, with larger GPU-served embeddings on the secondary workstation left as an upgrade path. BGE-M3 was a fallback proposal if Qwen failed to load, not a reported fallback that actually occurred. No query-instruction prefix was added in this record.

Reindexing after the embedding change was proposed. Resetting vector storage was only a conditional recovery for a dimension mismatch; no such failure or reset was reported. The proposed 8–10 known-answer questions, exact-string checks, indexing time, and CPU-contention measurement were not supplied. The observed improvement cannot be assigned to a particular retrieval component.

## November 15 timeout and successful retry

A later screenshot prompted a diagnosis of Docling's synchronous conversion timeout. The prior assistant described a 120-second default and proposed adding **`DOCLING_SERVE_MAX_SYNC_WAIT=900`** to `/etc/docling.env`, then restarting `docling.service`. The original error image is not retained, so the exact error wording and default are attributed to that diagnosis.

In the notebook-update continuation, I clarified that **the file converted after that setting change**. This resolves the reported timeout for that file. It is a user-confirmed successful retry, not a captured timing run; the final environment file and conversion duration were not supplied. It also does not establish that this was the same roughly 1,500-page document mentioned earlier.

Two details limit the historical command as a verification procedure. It only appended the variable when the key was absent, so it would not replace a pre-existing value. Also, the suggested `systemctl show ... -p Environment` alone would not reliably establish the values loaded from an `EnvironmentFile`. Neither caveat changes the reported successful outcome. They explain why the notebook records the applied setting as reported rather than claiming a read-back configuration snapshot.

The client-side Open WebUI timeout was left unknown. Increasing a server wait limit gives a synchronous request longer to finish; it does not make extraction faster. No OCR tuning or measured threading sweep was completed. An earlier `OMP_NUM_THREADS=8` suggestion remains a proposed comparison only.

## Outcome

Docling extraction worked through Open WebUI, the selected retrieval configuration produced useful answers by my report, and the later file conversion succeeded after the timeout adjustment. End-to-end web research was already working: on November 11 I explicitly said the search → page fetch → cited answer workflow had been working for weeks. It should no longer be described as awaiting its first functional confirmation, although no new citation-quality benchmark was supplied here.

Remaining measurements concern retrieval quality on known answers, very large-document coverage, indexing and conversion latency across repeated inputs, and contention with Maya. The [terminal record](2026-11-11-openwebui-terminal.md) covers file creation and the separately resolved download problem. This update documents prior tests and user follow-up; it ran no new conversions.
