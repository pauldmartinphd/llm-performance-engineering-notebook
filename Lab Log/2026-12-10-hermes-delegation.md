# Delegating a task from DeepSeek to Qwen4

[Lab log](README.md) · [Research agents](../Model%20Hosting/Agents/Research%20Tasks.md) · [Task result](../Test%20Results/Raw%20Data/2026-12-local-inference/README.md#delegation-on-the-mac)

**December 10, 2026.** I wanted to give Hermes a draft report and a directory containing tens of thousands of documents and have it locate evidence for the individual statements in the report. Before asking it to do that, I wanted to know which model would actually do the work.

In an earlier session, changing the default had left the existing conversation on Qwen4. In the new session, the header identified `deepseek-v4.1-flash` as the principal model. The configuration assigned delegated work to Qwen4 through oMLX and listed Inkling for compression and web extraction. The latter two assignments came from the configuration. I did not trace either operation.

I had DeepSeek delegate a small inventory of the installed command line tools. The task record identified `Qwen4-35B-A3B-oQ8e-mtp` and showed one successful terminal operation, two API calls, 5,699 input tokens and 753 output tokens in **19.58 seconds**. This elapsed time includes the tool call and the work required to delegate the task. Dividing 753 by 19.58 would therefore give a misleading estimate of Qwen4's generation rate. Although the configuration permitted three children, I exercised only one.

## What an inventory could establish

The existing PDF tools extracted text by page, indexed it with SQLite FTS5, recovered page identifiers and checked quotations against the index. The assessment cited an earlier collection of 5,404 files and 126,729 pages. I did not repeat that indexing run. The indexer skipped non-PDF files, so a search that returned no matches could just as easily have missed a relevant document in another format.

There was a more fundamental problem. Given a document identifier and a quotation, the verifier could tell me whether the text occurred on a particular page. It had no field identifying the assertion in my report that the quotation was supposed to support. A passage could pass the quotation check and contradict the assertion.

I would retain the report revision, paragraph and individual assertion with each candidate passage. That would allow me to distinguish evidence that supports, contradicts, qualifies or supplements the assertion and to check the original page before citing it. A separate list of documents that failed extraction would tell me which sources I had yet to search.

The Mac configuration readback also showed a 60-second gateway approval timeout with manual approval retained. The later [SilverSurfer assessment](2026-12-21-hermes-extraction.md) concerned another installation. The task output and inventory come from *Local Agentic Framework Configuration*. They establish one handoff. I have no measured retrieval accuracy or time to complete a report.

The [proposed comparison](../Model%20Hosting/Agents/Model%20Routing.md) follows the work from locating a document through deciding what it supports. I would like to know how much of that work I can give to a faster model without adding to the time I spend checking the answer.
