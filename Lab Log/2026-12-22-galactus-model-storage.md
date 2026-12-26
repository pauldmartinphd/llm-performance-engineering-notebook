# Moving the models out of the Open WebUI container

[Lab log](README.md) · [Galactus](../Model%20Hosting/Machines/galactus/README.md) · [Transfer and filesystem output](../Test%20Results/Raw%20Data/2026-12-local-inference/README.md#galactus-model-storage)

**December 21–22, 2026.** The models on Galactus occupied 3.7T in the root filesystem of the Proxmox container that ran Open WebUI and Maya. The Kimi K3 directory alone accounted for 2.3T. I wanted to be able to manage the models separately without changing the paths in each of the inference configurations.

I moved the files to a separate ZFS dataset on the same pool and mounted its `files` directory at `/models` in the container. Consequently, the path that Maya used for [DeepSeek 1214](2026-12-16-deepseek-1214.md) stayed the same.

## Verifying the copy

CT 100 was unprivileged. The original directory belonged to user and group 0 inside the container and to 100000 on the host. I copied the files from the host so that the numeric ownership of the source and destination could be compared from the same environment.

| View | Path |
|---|---|
| Original directory on the host | `/galactus-datastore/subvol-100-disk-0/models` |
| New directory on the host | `/galactus-datastore/models/files` |
| Directory in CT 100 before and after the move | `/models` |

The initial copy ran while Open WebUI was online. It transferred 271 regular files totaling 4,058,473,495,525 bytes in 2 hours, 36 minutes and 27 seconds. The script then read both trees to compare checksums. The transfer time excludes that comparison.

After the comparison passed, the switch stopped CT 100 and brought it back with the new mount. Inside the container, `findmnt -T /models` identified `galactus-datastore/models[/files]` as the source. The directory and the DeepSeek and Kimi subdirectories still appeared to belong to user and group 0. At this point the original copy was still on the root dataset, hidden beneath the mount. Deleting files through `/models` in the running container would have deleted the new copy.

## Reducing the root quota

After cleanup, ZFS reported 24.4G used by the container's root dataset and 3.69T by the model dataset. I reduced the root dataset's `refquota` from 8T to 64G and rescanned the volume in Proxmox. The configuration and the container agreed on the new size.

| Mount | Filesystem reported by `df` | Size | Used | Available |
|---|---|---:|---:|---:|
| `/` | `galactus-datastore/subvol-100-disk-0` | 64G | 25G | 40G |
| `/models` | `galactus-datastore/models` | 40T | 3.7T | 36T |

The model files continued to occupy space in the same pool. Reducing the quota changed how much space the container root could consume. It did not reclaim 8T of allocated storage. I verified the copy, mount, ownership and quota. The *Proxmox Model Storage Migration* record ends without an inference request or a comparison of load times across the move.
