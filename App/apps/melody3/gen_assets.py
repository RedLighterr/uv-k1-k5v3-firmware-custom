#!/usr/bin/env python3
# Melody 3 read-only assets: Melody 2's bars (melody2/gen_assets.py, the one
# copy of the notes) with every flag removed: plain notes, no bends,
# vibrato or legato. A bend and release ("G5:4/Bl G5:8") becomes two
# notes of the written pitch.
#
#   ./gen_assets.py melody3_assets.bin melody3_assets.h
import os, re, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import song, build
from melody2.gen_assets import BARS as BARS2

BARS = [re.sub(r"/[a-zA-Z]+", "", bar) for bar in BARS2]

SONG = song("MELODY 3", bpm=120, pickup=48, bars=BARS)

if __name__ == "__main__":
    build("MELODY3", [SONG]).main()
