#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
name=openwrt-sdk-25.12.7-armsr-armv8_gcc-14.3.0_musl.Linux-x86_64
sha=ad105188a7a5152096a49123c679d0a2ffdb921dedb3c0d048b726568abf4d34
deps="$root/.deps"
mkdir -p "$deps"
cd "$deps"
file="$name.tar.zst"
if [[ ! -f "$file" ]]; then
  curl --fail --location --retry 3 --connect-timeout 20 --output "$file.part" "https://downloads.openwrt.org/releases/25.12.7/targets/armsr/armv8/$file"
  mv "$file.part" "$file"
fi
printf '%s  %s\n' "$sha" "$file" | sha256sum -c -
if [[ ! -d "$name/staging_dir/toolchain-aarch64_generic_gcc-14.3.0_musl" ]]; then
  tar --zstd -xf "$file"
fi
printf 'SDK_DIR=%s/%s\n' "$deps" "$name"
