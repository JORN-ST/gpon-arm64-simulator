#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"
mkdir -p build/logs
cc="${CC:-cc}"
set -x
"$cc" --version
"$cc" -std=c11 -O2 -g -Wall -Wextra -Werror -pedantic src/gpon_sim.c -o build/gpon-sim-native
build/gpon-sim-native | tee build/logs/native.log
grep -Fx 'RESULT checks=21 pass=21 fail=0' build/logs/native.log
