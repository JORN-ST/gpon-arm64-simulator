# GPON ARM64 Simulator

[![CI](https://github.com/JORN-ST/gpon-arm64-simulator/actions/workflows/ci.yml/badge.svg)](https://github.com/JORN-ST/gpon-arm64-simulator/actions/workflows/ci.yml)

An offline, lightweight C11 model of the GPON ONU control plane, designed to exercise embedded Linux cross-compilation, memory layout and functional behavior on AArch64. This is **not** Realtek RSDK, a GPON PHY/MAC emulator, a complete OMCI implementation or a hardware performance measurement. No physical network is accessed.

## Quick start

Native test (Linux):
```bash
bash scripts/test-native.sh
```

ARM64 with the official OpenWrt 25.12.7 SDK (GCC 14.3.0, musl):
```bash
# Prerequisites: curl, zstd, tar, sha256sum, qemu-aarch64
bash scripts/fetch-sdk.sh
bash scripts/test-arm64.sh
```

For an existing SDK/QEMU, set `SDK_DIR` and `QEMU_BIN` to their paths. No system packages are installed by these scripts. Build outputs and logs stay under `build/`.

## Coverage

- Ordered logical activation, ranging, operational state and reset.
- T-CONT/GEM provisioning, invalid identifiers, duplicate and exhausted table checks.
- VLAN and frame-size validation, per-port and aggregate counters.
- One million deterministic synthetic updates.
- CI: GCC and Clang native tests, plus OpenWrt SDK AArch64 ELF build and QEMU Cortex-A53/A55 tests. No APK or deployment.

## Verified baseline

The initial ARM64 model passed 21/21 checks on each CPU model. The logical ONU model uses 424 bytes on AArch64. The first debug/static binary's text/data/bss sizes were 30,156/392/1,672 bytes, respectively. Timing is emulator-dependent and not physical GPON speed.

- [Architecture and limitations](docs/ARCHITECTURE.md)
- [Build and CI](docs/BUILD.md)
- [Test results](docs/VALIDATION.md)
- [Roadmap](ROADMAP.md)
- [Changelog](CHANGELOG.md)

## License

Original project source and documentation are available under the [PolyForm Noncommercial License 1.0.0](LICENSE). Commercial use requires separate authorization from the licensor. This is source-available software, not an OSI-approved open-source license. External SDKs, compilers and dependencies are not redistributed here and remain governed by their own licenses. See [NOTICE](NOTICE).
