# llama.cpp prefill patch

[Test results](../README.md) · [Experiment scripts](../experiments/README.md) · [Reproduction guide](../REPRODUCE.md) · [Findings](../../Model%20Hosting/Findings.md)

The [scheduler traces](../../Lab%20Log/2026-07-14-1813-multi-card-placement.md#scheduler-split-counts) showed that one GPU received most of the offloaded work. I changed the scheduler to distribute expert matrix multiplications by layer. That made the distribution more even, but GLM-5.2 prefill changed only from 104.97 to 105.71 tokens/s.

I then removed a wait for expert routing indices during prefill. With both changes in place, the same 8,192-token test reached **119.36 tokens/s**, a 13.7% improvement over the original scheduler. Generation held at 5.51 tokens/s. I tested distribution alone and the two changes together. I did not measure the effect of removing the wait by itself.

The [patch and application procedure](prefill/README.md) identify the source edits. The [July 21 experiment](../../Lab%20Log/2026-07-21-prefill-patch.md) records the controls and the changes I reverted. Upstream submission remained open in the August record. The code is covered by the [MIT license](../../LICENSING.md).

I subsequently included these changes in [llAMDa.cpp](../../Lab%20Log/2026-10-21-llamda-amd-fork.md), my fork of llama.cpp. In [October](../../Lab%20Log/2026-10-22-glm53-build-comparison.md) I measured the entire fork against upstream on GLM-5.3-Flash. The two builds were about equally fast. That comparison answers a different question from the July test of the scheduler on GLM-5.2.
