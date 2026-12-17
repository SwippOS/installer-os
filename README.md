# SwippOS installer-os

![SwippOS wave](assets/icon.png)

The installer and boot handoff for [SwippOS](https://github.com/SwippOS), the
custom operating system built around the XNU-inspired
[kernel-xnu](https://github.com/SwippOS/kernel-xnu).

Strong parts are C (boot contract, disk planning, install plan) with a Rust
policy crate for plan validation. The UI layer may use any language later.

## Safety first

This skeleton **never writes to a real disk**. It builds and validates an
install plan in dry-run mode only: partition layout, payload checksum and the
`boot_info_t` handoff the kernel expects (`SWIP` magic, version 1). A real
backend must require an explicit target confirmation before any write.

## Build and test

```sh
make test
./build/installer-os --dry-run
```

## Layout

- `include/swipp/` — public headers, including the shared boot contract
- `src/` — C core: boot info, disk plan, install steps, checksum, wave UI
- `rust/swipp-install-plan/` — `no_std` Rust validation policy
- `tests/` — smoke tests
- `config/` — example installer configuration
