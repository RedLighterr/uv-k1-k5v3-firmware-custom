#!/usr/bin/env bash
# Host tests of CSS Finder's pure logic, with the gcc of the uvk1-uvk5v3 image.
# From the repository root: App/apps/cssfinder/test/run.sh
# app_api.h asserts the 32-bit table layout: the 64-bit host build skips it.
set -euo pipefail
cd "$(dirname "$0")"
export MSYS_NO_PATHCONV=1
docker run --rm -v "$(cd ../../../.. && pwd -W 2>/dev/null || pwd)":/w -w /w/App/apps/cssfinder/test uvk1-uvk5v3 sh -c '
  set -e
  python3 ../gen_assets.py /tmp/cssfinder_assets.bin /tmp/cssfinder_assets.h >/dev/null
  for t in decode alias list; do
    gcc -O1 -fno-builtin -w "-D_Static_assert(a,b)=" -I/tmp -o /tmp/$t $t.c
    echo "== $t"; /tmp/$t
  done'
