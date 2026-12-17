# Architecture

installer-os prepares everything kernel-xnu needs, then hands over a
`boot_info_t` (`SWIP` magic, version 1, memory map, framebuffer).

| Part | Language | Why |
| --- | --- | --- |
| Boot contract, disk plan, steps | C | Strong, close to the kernel |
| Plan validation policy | Rust (`no_std`) | Same rules, memory-safe mirror |
| Future UI | Any, incl. frontend | Only talks to the plan API |

Safety rule: destructive steps exist in the plan model only. Execution
backends must be dry-run by default and require explicit target confirmation.
