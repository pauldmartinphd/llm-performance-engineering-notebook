# Investigations

[Notebook](../README.md) · [Results by model](../results/README.md) · [Results by machine](../hardware/README.md) · [Lab notebook](../results/lab-notebook/README.md) · [Findings](../takeaways/general-principles.md)

I wanted to run a model at home that I could use for the same work I was doing with ChatGPT. At first I spent most of my time waiting for an answer. Once I could run two models at interactive speeds I had a different problem. I could get an answer quickly enough, but I still had to determine whether the agent had found the right document, read the relevant portion of it and understood what it said.

The chapters follow those questions. Several of the experiments overlapped. The [lab notebook](../results/lab-notebook/README.md) gives their order by date.

## Getting the models to run fast enough

1. [How fast should Galactus have been?](01-establishing-a-baseline.md) I used the size of the active weights and the measured memory bandwidth to estimate how long it should take to generate a token. When I doubled the memory on [Galactus](../hardware/galactus/README.md), the bandwidth stayed close to 150 GB/s.
2. [Why did GLM-5.2 read a prompt faster on the CPU?](02-following-the-prefill-bottleneck.md) I had inadvertently limited the amount of work the GPUs could do at a time. Fixing the test led me to a second delay inside the llama.cpp scheduler. My patch improved prompt processing by 13.7%.
3. [Could I generate several tokens at a time?](03-making-speculation-useful.md) My scheduler patch helped with the prompt. A draft model gave me a way to work on the answer.

## From a fork of llama.cpp to two services

4. [Was my fork any faster?](04-from-the-fork-to-maya.md) I needed support for new models and a way to run them at useful speeds. I withdrew my performance announcement for llamda and switched to Maya.
5. [How long would I have to wait for the first token?](05-tuning-long-prompts.md) The settings that helped DeepSeek read a long document made GLM-Flash slower.
6. [Could I keep two models loaded?](06-sharing-galactus.md) I measured what I would give up by dividing the four GPUs between DeepSeek and GLM-Flash. I also tried full GLM on all four GPUs. My next pair is DeepSeek 1214 and NemoChonk Flash.

## Dividing a task among models and machines

7. [What could I run on the other machines?](07-other-local-machines.md) I tested Qwen on Magneto and SilverSurfer and tried to determine what happened when Hermes delegated a task.
8. [How much of the work does the agent framework do?](08-research-agents.md) I examined the instructions and tools Hermes gave the model and looked at what survived web extraction. A perfectly accurate quotation can still be the wrong evidence.
9. [Which model should do which job?](09-routing-work.md) I am building a system with several levels of capability. I describe how I would test whether the additional models save time, what a browser needs to know and what I would keep on my own machines.

For the procedures and controls, see [How I measure inference](../results/methodology.md). The [unsuccessful approaches](../takeaways/refuted-hypotheses.md) include settings that prevented a model from loading and settings that ran successfully but made it slower.
