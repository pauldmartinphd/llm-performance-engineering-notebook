# Borg

[Machines](../README.md) · [Models](../../../Test%20Results/Models/README.md) · [Lab log](../../../Lab%20Log/README.md)

I use Borg for two purposes. I want to run coding models on its two Radeon cards and retain native 3D audio and video support for Windows versions from 98 through 11. The latter explains the additional hardware below. I have yet to measure [memory bandwidth or inference throughput](../../../Test%20Results/methodology.md) on this machine.

## Compute

The CPU is an AMD Threadripper Pro 3995WX (Zen 2, 64C/128T, WRX80, 8-channel).

## Memory

The memory is 512 GB of DDR4 ECC RDIMM (8 channels, 2400 MT/s, Samsung).

Eight channels of DDR4-2400 have a theoretical peak of 153.6 GB/s. If Borg sustained the 81% of peak I measured on [Galactus](../galactus/README.md) with 1 TB of RAM, I would expect roughly 120–125 GB/s. A STREAM sweep on Borg would let me check that assumption before using it to estimate generation speed.

## GPUs

For inference, Borg has an AMD Radeon AI PRO R9700 (32 GB, RDNA4, gfx1201) and an AMD Radeon Pro W6800 (32 GB, RDNA2, gfx1030, the same family as Galactus's V620s, so the VMM limitations are presumed shared): 64 GB of modern VRAM in total, as a mixed-architecture ROCm pair.

For era support, it has an NVIDIA Quadro K4200 (Kepler, 2014) and an NVIDIA Quadro FX 1300 (2004).

## Audio (era support)

The audio hardware is a Sound Blaster X-Fi Titanium (PCIe) and a Sound Blaster Audigy 2 NX (USB), chosen for native hardware 3D audio (EAX-class) across the Windows 98 to 11 span.

## Storage

The storage is 6 × 8 TB HDD, 6 × 3.84 TB Micron 5100 (SATA SSD), and 2 × 3.84 TB Crucial NVMe.

## LLM duty (throughput unmeasured)

- Qwen3.8 27B, for agentic coding.
- DeepSeek-V4-Flash-0731, for agentic coding, shared with Galactus. The [Galactus results](../../../Test%20Results/Models/deepseek-v4-flash.md) do not transfer: Borg has about 20% less memory bandwidth (estimated) and 64 GB of VRAM across two mixed-architecture cards, against Galactus's 120 GB across four.

## Open items

- Measure the STREAM baseline before estimating decode.
- Run the V4-Flash baseline, then test whether DSpark (see [speculative decoding](../../Inference/Speculative%20Decoding.md)) reproduces the Galactus gain; the drafter (10.9 GB) fits the R9700, and it needs llama.cpp ≥ PR #25784.
- Record the quants in use and the placement flags.
