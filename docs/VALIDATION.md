# Validation

Initial demonstration on a development host (WSL2 x86-64, 3 virtual CPUs, ~5.8 GiB RAM), 2026-12-27:

| Test target | Passed | Failed |
| --- | ---: | ---: |
| QEMU 10.2.1 / Cortex-A53 | 21 | 0 |
| QEMU 10.2.1 / Cortex-A55 | 21 | 0 |

Toolchain: OpenWrt 25.12.7, GCC 14.3.0, Binutils 2.44, musl; static ELF64 LSB AArch64. Flags: `-std=c11 -O2 -g -march=armv8-a -Wall -Wextra -Werror -pedantic -static`.

The model structure occupied 424 bytes. The first binary's text/data/bss were 30,156/392/1,672 B. A single million-operation synthetic counter update took about 50.7 ms and 50.1 ms in the two QEMU runs. These are exploratory host-dependent results, not a physical throughput test, and not a comparison of actual CPU speed.

Repeat the validation on current checkout via `scripts/test-arm64.sh`. CI must fail on nonzero program exit or an unexpected PASS summary; logs and ELF are retained.
