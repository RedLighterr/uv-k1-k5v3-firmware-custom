#!/usr/bin/env python3
# Melody Box read-only assets: Melody and Melody 2, imported from their
# gen_assets.py (the one copy of each song's notes), Moonlight 3
# (moonlight.py), Med Cezir (medcezir.py) and Neyim Var Ki (neyimvarki.py).
# Up to 13 songs (lib/melody_assets.py); a 32-bar tune is ~390 B (Moonlight
# 3: 1366 B) of the 3840 B asset area.
#
#   ./gen_assets.py melodybox_assets.bin melodybox_assets.h
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import build
import melody.gen_assets as m1
import melody2.gen_assets as m2
import moonlight
import medcezir
import neyimvarki

if __name__ == "__main__":
    build("MELODYBOX", [m1.SONG, m2.SONG, moonlight.SONG, medcezir.SONG,
                       neyimvarki.SONG]).main()
