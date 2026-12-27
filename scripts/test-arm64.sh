#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"
sdk="${SDK_DIR:-$root/.deps/openwrt-sdk-25.12.7-armsr-armv8_gcc-14.3.0_musl.Linux-x86_64}"
tc="$sdk/staging_dir/toolchain-aarch64_generic_gcc-14.3.0_musl"
qemu="${QEMU_BIN:-qemu-aarch64}"
export STAGING_DIR="$sdk/staging_dir"
export PATH="$tc/bin:$PATH"
mkdir -p build/logs
set -x
{
  aarch64-openwrt-linux-musl-gcc --version
  aarch64-openwrt-linux-musl-gcc -dumpmachine
  aarch64-openwrt-linux-musl-gcc -std=c11 -O2 -g -march=armv8-a -Wall -Wextra -Werror -pedantic -static -v src/gpon_sim.c -o build/gpon-sim-arm64
  file build/gpon-sim-arm64
  readelf -h build/gpon-sim-arm64
  aarch64-openwrt-linux-musl-size build/gpon-sim-arm64
} 2>&1 | tee build/logs/arm64-build.log
"$qemu" --version
for cpu in cortex-a53 cortex-a55; do
  "$qemu" -cpu "$cpu" build/gpon-sim-arm64 | tee "build/logs/$cpu.log"
  grep -Fx 'RESULT checks=21 pass=21 fail=0' "build/logs/$cpu.log"
done
