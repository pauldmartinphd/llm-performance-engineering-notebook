# Open WebUI reasoning effort: evidence ledger

**Discussion:** November 14–15, 2026. **Recorded:** November 15, 2026 (America/New_York).

- Supplied source: the privately retained conversation export, exported November 15 at 22:18:29 according to its header. [Retained conversation](conversation.md); [original chat](https://chatgpt.com/c/6af8cf10-2648-83e9-8710-6c28bda48c2b).
- Source SHA-256 before redaction: `aa1047bc4c567aedbed7ddf42f9787873b6308d7c14097b04a6688b442dd1a48`.
- Trailing whitespace is normalized. The retained text otherwise preserves the export except that two signed attachment-retrieval URLs were replaced with anonymous image placeholders. The screenshot binaries and their filenames are not included. Their numerical contents are known here only through the earlier assistant's transcription. Other external links remain historical source references.
- November 14 user clarification: only `MAYA_DS4_PROMPT_F16=1` was enabled among the two optimizations discussed. No new environment-variable change is recorded.
- November 14 user clarification: DeepSeek searched much more thoroughly, looking at roughly 40–50 websites. No complete tool trace or comparable GLM count was attached.
- November 14–15 configuration discussion: add model-specific Thinking menus in Open WebUI Model Controls, using `reasoning_effort`. The final recommended menus were Off/Low/Medium/High/Max for DeepSeek and Off/Low/High/Max for GLM. The user replied “Done.” on November 15 at 22:17:07.
- The assistant's compatibility check cited documentation, not a local server trace. No installed build identity, settings export, request log, direct API test result, or low/high behavioral comparison is retained. The completion confirmation is recorded as reported setup, without upgrading it to an end-to-end verification.
- Published benchmark numbers, patch descriptions, and API mappings in the conversation remain attributed assistant summaries of external sources. They were not independently revalidated for this documentation update.
- Arithmetic corrections in the notebook: 6,950 / 22.3 is approximately 311.7 seconds, and (899,308 − 116,579) / (950,644 − 137,841) is approximately 96.3%. The original assistant's 311.2-second and 84% claims remain unchanged in the retained conversation.

[Notebook entry](../../lab-notebook/2026-11-15-openwebui-reasoning-effort.md). No inference run or serving-configuration change was performed while recording this material.
