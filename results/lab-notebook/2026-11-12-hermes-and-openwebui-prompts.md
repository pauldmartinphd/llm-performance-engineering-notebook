# Open WebUI and Hermes: prompt revision candidates and applied research guidance

[All lab records](README.md) · [Related experiment: 7](../../investigations/07-other-local-machines.md)

**Record type:** Prompt design discussion, generated candidates, and limited profile edits; no controlled prompt-quality benchmark.

**Work:** November 12–13, 2026. [Evidence ledger](../raw-logs/2026-11-12-hermes/README.md).

I considered combining my existing instructions with published Claude system prompts for Open WebUI and Hermes. The discussion converged on keeping my evidence and writing requirements as the foundation, adapting tool instructions to each runtime, and borrowing useful behaviors rather than copying another product's full prompt. Claims about training or distillation did not establish that a published Claude chat prompt would improve these local models.

Private supplied prompt files, archives, writing samples, and personal background are not reproduced here. This record preserves the design decisions and test status without their attachment names or contents.

## Earlier questions about prompt transfer

The November 5 discussion distinguished a model's learned behavior, its message encoder or chat template, and the product's behavioral system prompt. A published template describes representation; it does not necessarily reveal the instructions of the consumer chat application. Reusing another model's writing guidance is a plausible experiment, but copying tool names, unavailable capabilities, and product-specific behavior can create misleading instructions. The [harness learning ledger](../raw-logs/2026-11-15-harness-learning/README.md) records this earlier source.

I also asked whether differences in prose between model releases came from prompts or training. The discussion did not establish a prose-specific training change. It proposed matched API writing tasks, repeated samples, and a two-model by two-prompt comparison to separate model effects, prompt effects, and their interaction. Closest-comparable effort settings may still leave a confound. Style preference, factual precision, instruction compliance, and token cost would need separate scores. No such evaluation was completed; a missing variant graphic in the export is not enough to reconstruct the full proposed prompt matrix.

## Baseline and candidate design

The prior assistant reported that the existing Hermes `SOUL.md` was about **27 KB** and contained **two identical copies** of the instructions. That is a reported local inspection; the full file and duplicate comparison were not supplied in this export. It explains the motivation for a shorter replacement but does not prove that the duplicate material was subsequently removed.

Two initial drafts and a later merged candidate were reported generated. The merged design retained explicit treatment of unknowns, unsupported specifics, evidence versus inference, and preservation of material qualifications. It used connected prose for the ordinary style guidance and separated extended writing/format conventions into three on-demand skills covering authorial voice and two recurring output formats. Mutable machine specifications were kept out of the always-loaded baseline.

The candidate Open WebUI prompt included `{{CURRENT_DATE}}`. The deployment discussion favored a private workspace-model preset for direct DeepSeek or GLM chats. For a model routed through Hermes, it identified a possible account-prompt fallback even when the model prompt was empty, and the prior assistant reported that Hermes appended incoming system messages to its own instructions. The resulting plan was to check both account and model prompts to avoid duplication. No captured request established the final composition in the user's installed frontend.

For Hermes, the proposed separation was identity and general conduct in `SOUL.md`, durable user facts in memory, project rules in repository instruction files, and long specialized procedures in skills. The assistant reported that default delegated workers skipped the parent's `SOUL.md`, so the parent needed to pass relevant evidence requirements explicitly in each handoff. The suggested requirements included source references, observed outputs, and uncertainty. These were design decisions based on reported inspection, not a controlled worker-compliance test.

## Candidates were not the same as the later profile edits

The final response about the merged package explicitly said that the replacement prompts had **not been installed or tested against the models**. The export contains no later confirmation of installing that complete package. It would therefore be inaccurate to call the merged prompts the production baseline.

Later on November 13, a narrower change was reportedly applied to the existing default `SOUL.md`: a web-research and document section directing autonomous search, browser fallback, local PDF/OCR handling, and substantial analysis delegated to Qwen. Further edits favored direct primary-source retrieval and accepting a sufficient worker result without redundant shell checks. Those saved guidance changes were exercised in the [search/delegation tests](2026-11-13-hermes-search-and-delegation.md), with mixed results. They do not establish adoption of the earlier full replacement prompts or skills package.

## Negative examples and evaluation plan

The discussion raised whether quoting unwanted phrases could prime their reuse. The cited research was summarized as a reason to test lexical and structural repetition, not evidence of a measured regression in this DeepSeek deployment. The merged candidate omitted the quoted blacklist and kept positive examples. Neither benefit nor harm was measured locally.

The proposed comparison held the model, endpoint, sampling, thinking settings, and tool availability fixed while testing the current prompt, the initial draft, and the merged version in fresh sessions. Suggested checks separated fabricated specifics, false verification claims, lost qualifications, source fidelity, and prose preference. Skill selection was to be evaluated separately from prompt wording. A narrower blacklist test would change only the quoted material, repeat questions, count phrase reuse, and judge prose without revealing the variant.

No scored set, repeated-sample table, blind assessment, or before/after token count was supplied. External prompt-transfer and instruction-count claims remain background to the proposed experiment, not proof that these candidates improve accuracy, style, or latency. The functional research tests show partial compliance with applied guidance; they do not isolate the effect of wording from dependency changes, search failures, and runtime differences.
