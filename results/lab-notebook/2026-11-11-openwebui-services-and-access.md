# Open WebUI and Maya: service startup, network isolation, and HTTPS

[All lab records](README.md) · [Related experiment: 6](../../investigations/06-sharing-galactus.md)

**Record type:** Deployment configuration and access tests; no model-throughput measurement.

**Work:** November 11–13, 2026. **System:** Galactus, Open WebUI and Maya in CT 100, Open Terminal in CT 104, Docling in CT 105. [Evidence and source-turn ledger](../raw-logs/2026-11-11-openwebui-tools/README.md).

This work made the two Maya instances start as services and restricted access to the new terminal and document-conversion containers. The main operational lesson came from a failed firewall test: writing a rules file and seeing the firewall service running did not establish that the rules applied to a container. Both the network-interface flag and the container's own enabled rules file had to be present, and the allowed and denied paths needed separate tests.

## Maya startup and debugging

I supplied the production launch commands and confirmed the installation directory as `/opt/project-maya`. The proposed units used these paths:

| Service | Production config | Listener |
|---|---|---|
| `maya-ds4.service` | `production/maya-ds4-tp2-fp16-production.json` | `0.0.0.0:8081` |
| `maya-glm.service` | `production/maya-glm-5.3-flash-int8-production.json` | `0.0.0.0:8082` |

Both units used `/opt/project-maya` as `WorkingDirectory`, invoked `/opt/project-maya/maya.sh --backend hip`, set `LimitMEMLOCK=infinity`, and selected `Restart=on-failure` with a 30-second delay. They had no `User=` override, leaving the discussed execution user as root inside the unprivileged LXC. The conversation retained that operating choice rather than undertaking a non-root migration and revalidating GPU permissions.

I clarified that I wanted to keep the services and stop one temporarily when I needed interactive debug output. The procedure was to stop the corresponding service, launch the same model manually, stop that manual process when finished, and start the service again. Stopping the service does not disable its next boot start. No captured reboot test or final `systemctl cat` readback was supplied, so this is the selected startup arrangement, not proof of both endpoints recovering from a reboot under load.

This extends the [November 10 deployment record](2026-11-10-maya-dual-model-production.md) with the production subdirectory and startup decision. It does not change the GPU-pair allocation, precision choices, or measured rates in that record. A systemd service also does not inherit arbitrary shell exports; the conversation contains no complete effective environment readback for these units.

## Firewall failure, correction, and test results

CT 104 was intended to accept Open Terminal requests only from CT 100. The initial inbound and outbound rules existed, but requests from CT 104 to Open WebUI and both Maya ports still returned HTTP 200. `proxmox-firewall` was active, indicating the nftables implementation, while the captured CT 104 `net0` line lacked **`firewall=1`**. After enabling that flag, the same probes stopped receiving HTTP responses while public HTTPS still worked.

CT 105 had two separate omissions. Its network-interface flag was initially absent. After the flag was added, `/etc/pve/firewall/105.fw` was still missing. Writing the enabled rules file completed the inbound restriction. These later findings supersede the assistant's earlier acceptance of a broad “All working” statement as proof that the firewall was enforcing the policy.

| Check | Before correction | After correction or later check |
|---|---|---|
| CT 104 → CT 100:8080 | HTTP 200 | `000` from five-second curl probe |
| CT 104 → CT 100:8081 | HTTP 200 | `000` |
| CT 104 → CT 100:8082 | HTTP 200 | `000` |
| CT 104 → public HTTPS test site | HTTP 200 | HTTP 200 |
| Open WebUI chat → Open Terminal | Working before restriction | Captured `whoami && hostname` result, exit 0, after restriction |
| Laptop → CT 104:8000 | Earlier enforcement not established | `000` |
| CT 100 → CT 105:5001 `/docs`, with key | Not independently established by the earlier general confirmation | HTTP 200 after rules file creation |
| Laptop → CT 105:5001 `/docs` | Restriction initially absent | `000` after rules file creation |
| CT 105 → Hugging Face HTTPS | — | HTTP 200 after outbound rules |
| CT 105 → CT 100:8080 | — | `000` after outbound rules |

`000` is curl's indication that it received no HTTP status, not an HTTP status code or a complete security proof. In these paired tests, the previously successful local requests stopped responding after the configuration correction while the permitted paths still worked. The early test against CT 104's own address returned 404; it was not a valid test of traffic crossing the Proxmox guest firewall.

The retained rule design allowed inbound TCP from `10.0.0.51` to port 8000 on CT 104 and port 5001 on CT 105, with `policy_in: DROP`. Outbound exceptions allowed DNS to `10.0.0.1` on TCP/UDP 53 and traffic to CT 100 with the service's source port. The subsequent drops covered `10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16`, `169.254.0.0/16`, and `100.64.0.0/10`; other outbound destinations were left available for downloads.

The source-port exception was introduced as a reply-path workaround. A rule matching only a source port is broader than a stateful “reply only” guarantee, so the tests above should not be restated as proof that every possible new connection to CT 100 is blocked. No adversarial bypass test or exhaustive compiled-rules audit was supplied.

The post-egress-rule Docling journal check returned no matching lines. That alone neither proves a failure nor a successful fresh upload. The later successful conversion reported on November 15 establishes a subsequent functional outcome, but no full network configuration readback ties every intermediate rule to that retry.

## DNS and IPv6

CT 105 initially used `8.8.8.8`; CT 104 used `10.0.0.1`. I set both auxiliary containers to `10.0.0.1` and rebooted them. The captured readback showed that resolver in both, successful public HTTPS requests, and both Open Terminal and Docling active. CT 100 already used the same resolver and was left alone.

CT 104 had also acquired a LAN IPv6 address, which the IPv4 drop rules did not cover. The recorded change wrote `net.ipv6.conf.all.disable_ipv6=1` and `net.ipv6.conf.default.disable_ipv6=1` to `/etc/sysctl.d/99-no-ipv6.conf` in CTs 104 and 105. The subsequent `ip -6 addr show scope global` output was empty for both. `sysctl --system` printed errors for unrelated host-controlled keys; no error for the two IPv6 keys appeared. This records removal of the observed global IPv6 addresses at that point, without claiming a comprehensive post-reboot network audit.

## HTTPS for Open WebUI

I chose Caddy in CT 100 after discussing and rejecting a custom native-TLS launch workaround. The selected site block was:

```caddyfile
openwebui.pauldmartin.net {
    tls internal
    reverse_proxy 127.0.0.1:8080
}
```

I reported that it worked on November 11. The conversation proposed trusting Caddy's local CA on the Mac and later replacing it with a network-wide CA. Neither the trust-store contents nor the final Caddyfile were captured. Blocking direct access to port 8080 was an optional separate step, with no explicit completion result; HTTPS working must not be treated as proof that the HTTP listener became inaccessible.

The internal Open Terminal and Docling URLs remained HTTP. I explicitly chose to retain Maya's listeners on **`0.0.0.0`**, rather than bind them to loopback behind Open WebUI. The work did not add TLS or authentication to those Maya listeners.

## Direct Maya API versus the Open WebUI API

I asked whether using Open WebUI as an OpenAI-compatible endpoint would preserve requests unchanged. The prior assistant described `/api/chat/completions` as passing through Open WebUI's processing, including filters and configured tools, and proposed comparing the outgoing JSON at Maya with a direct request. The precise treatment of saved prompts, defaults, and injected context was left uncertain.

I declined that route and retained direct Maya access. No packet capture, payload diff, or dedicated API-only model definition was produced. The record therefore does not establish which fields the installed Open WebUI build would add to a particular external client's request.

## Remote browser access: reported plans and limits

On November 13, a user without LAN DNS needed to open Open WebUI by address over Tailscale. The discussion moved from a hostname-specific Caddy site to a proposed catch-all `https://` site using `tls internal` with `on_demand`, proxying to `127.0.0.1:8080`. I accepted that the remote user would see an untrusted-certificate warning. No final Caddy config, TLS response, or remote-browser result was retained. Earlier contradictory claims about whether an internal CA could serve an IP address are not adopted as established findings.

The access-policy objective was to permit that user to reach **Open WebUI on `10.0.0.51:443` only**, while my account retained broad access and ordinary SSH. The discussed subnet route was `10.0.0.0/24`; that was the assistant's interpretation of a screenshot, not a captured route listing. The policy proposals included allow/deny assertions, removed Tailscale SSH rules, and withheld exit-node access from the restricted user. A saved-policy readback and remote allow/deny test were not supplied.

Split DNS for the internal domain through `10.0.0.1`, including use with an exit node, was also discussed. No successful DNS query was captured. Reachability of the resolver must be considered together with the restricted user's ACL, rather than assuming a nameserver setting alone grants DNS access. The broader router, Proxmox administration, storage, and home-automation discussion is separated into topic transcripts outside this notebook.

The service and access changes made the local tool pipeline usable while preserving the tuned Maya setup. Remaining limits include complete final configuration snapshots, overlapping-load performance, and independent remote-access verification. This documentation update applied no network or service changes.
