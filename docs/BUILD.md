# Build and CI

## Prerequisites
For native builds: a C11 compiler (GCC/Clang), Bash, standard Linux tools.
For ARM64: curl, tar, zstd, sha256sum, file, readelf and QEMU user-mode (qemu-aarch64). The SDK download is about 246 MiB and expands to roughly 1.3 GiB; allow at least 3 GiB free. The fetch script validates SHA-256 against a pinned official release digest.

The scripts are unprivileged. On a development host with an existing SDK and QEMU use:
```bash
SDK_DIR=/path/to/openwrt-sdk QEMU_BIN=/path/to/qemu-aarch64 bash scripts/test-arm64.sh
```

## Artifact
The cross script builds a static ELF64 AArch64 binary using strict C11 warnings and emits the full compiler, ELF and QEMU logs. It runs the identical binary under Cortex-A53 and Cortex-A55, checking the exit code and exact PASS summary.

## Workflow
Native jobs build independently with GCC and Clang. ARM64 job fetches the pinned SDK, validates digest, builds the ELF and executes QEMU test cases. GitHub Actions stores binary and logs as build artifacts for inspection. No package APK, firmware flashing, deployment, or release publication. The runner's development dependencies are installed on the disposable hosted VM, never on a user's computer.
