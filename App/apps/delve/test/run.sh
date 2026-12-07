#!/usr/bin/env bash
# Host tests of Deep Delve's game logic, with the gcc of the uvk1-uvk5v3 image.
# From the repository root: App/apps/delve/test/run.sh
# app_api.h asserts the 32-bit table layout: the 64-bit host build skips it.
set -euo pipefail
cd "$(dirname "$0")"
export MSYS_NO_PATHCONV=1
docker run --rm -v "$(cd ../../../.. && pwd -W 2>/dev/null || pwd)":/w -w /w/App/apps/delve/test uvk1-uvk5v3 sh -c '
  set -e
  python3 ../gen_assets.py /tmp/delve_assets.bin /tmp/delve_assets.h >/dev/null
  gcc -O1 -fno-builtin -w -fsanitize=address,undefined "-D_Static_assert(a,b)=" -I/tmp -o /tmp/play play.c
  timeout 120 /tmp/play'
