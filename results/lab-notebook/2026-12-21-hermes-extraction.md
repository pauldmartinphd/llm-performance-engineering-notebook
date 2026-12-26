# How much of a web page reached Hermes?

[Lab notebook](README.md) · [November search tests](2026-11-13-hermes-search-and-delegation.md) · [Research agents](../../investigations/08-research-agents.md)

**December 20–21, 2026.** In one test, the local extractor returned 92,033 characters from a Wikipedia article. I still could not tell how much of the article the model had received, or whether it could locate the citation for a particular statement.

## Which installation ran the test?

On the Mac I had seen Hermes Desktop stop displaying updates to a conversation while oMLX continued processing requests. Resubmitting the request could have started the same work twice. I would need to compare the saved session, the inference log and the displayed conversation to determine where the update was lost.

The subsequent assessment concerned SilverSurfer, a Linux machine running Hermes v1.0.8 at `a6a705983d77`. Its local Gufo endpoint advertised [NemoChonk Nano](2026-12-21-gufo-nano.md). The assessment reported `smart` approvals and `approvals.timeout=300`. The earlier [Mac readback](2026-12-10-hermes-delegation.md) concerned the gateway timeout on a different host. I cannot infer a change to either installation by comparing those two settings.

The assessment described a possible Bubblewrap setup. It reported no installation or isolation test. I would test the terminal, native file tools, code execution, delegated tasks and persistent workers separately, since a restriction applied to the shell would say little about a tool that opens a file directly.

## What the extractor returned

The implementation report described a user plugin called `localmd`. DDGS handled search. The plugin fetched the selected page with `curl` and used `lxml` to select the main content and render headings, lists, links, tables and code. The earlier Pandoc conversion had retained enough HTML to obscure much of the text.

| Test in a fresh process | Reported result |
|---|---|
| Local extraction of `example.com` | 156 characters |
| Local extraction of the Wikipedia article on retrieval-augmented generation | 92,033 characters with links |
| Jina Reader tested separately | Markdown with a title |
| `web_extract_tool` dispatch | Completed without an error |
| DDGS search | Returned two results |

The Wikipedia title was outside the selected container and superscript citation markers were dropped. The extraction could therefore preserve the text of a claim while losing its connection to the source. The report also said that the existing session and gateway still had the previous code loaded. These tests leave the behavior of the running Desktop session unresolved.

## Two unresolved questions about dispatch

The implementation report attributed a failure to a hardcoded provider list and described a local change to `tools/web_tools.py`. The subsequent review identified registry lookup in the [revision cited in the assessment](https://github.com/NousResearch/hermes-agent/blob/a6a705983d77be85fa50121eb5f7768f4f6c321d/tools/web_tools.py). The notes contain neither the local diff nor the path of the module imported by each process. I would compare the plugin with and without the change on the same revision before maintaining a patch to Hermes itself.

The plugin could also send a URL to Jina Reader if local extraction failed. The review raised a second possibility, that Hermes could retry through another provider under `web.keyless_fallback` or `web.keyless_rescue`. A successful local fetch exercises neither failure path. The review mentioned a 15,000-character inline limit, but did not capture the limit in the active session. I have no evidence that the 92,033 characters were delivered in full or cut at that particular point.

I would use a synthetic page with numbered passages, a footnote and a marker near the end. Comparing the downloaded page, the saved extraction, the tool response and the request sent to the model would locate any loss. Repeating the test with a forced failure and mocked network calls would show whether another provider was contacted. The notes contain no such test, no verified 400,000-token compression trigger and no post-restart trace.

There is a privacy question here as well. I chose to host the model myself in part so I could decide what information to give another service. If a tool could send the URL elsewhere after a failure, I would need to examine that request before I could say where the information had gone. I describe the [test I would run](../../investigations/09-routing-work.md#what-leaves-the-house) separately.

The installation details come from the assessment quoted in *Local Agentic Framework Configuration*. The test results and conflicting explanations come from *Review Web Extraction Patch!*. I have the reports, without the plugin source or the underlying network captures.
