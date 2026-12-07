#!/usr/bin/env python3
# Melody read-only assets: the note table and the song, built by
# lib/melody_assets.py (format and notation there).
#
#   ./gen_assets.py melody_assets.bin melody_assets.h
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import song, build

# Transcribed from a sheet: 4/4, treble clef with an 8 below, played at
# written pitch; one string per bar (bar 1 = the eighth-note pickup,
# numbered as on the sheet). The sheet's bar 33 is bar 14 again.
BARS = [
    "D4:8",                                            # 1 (pickup)
    "A4:8 G4:8 C5:2 r:8 D4:8",                         # 2
    "A4:8 G4:8 C5:2 r:8 D4:8",                         # 3
    "A4:8 G4:8 C5:2 r:8 D4:8",                         # 4
    "A4:8 G4:8 C5:2 r:8 A4:8",                         # 5
    "D5:8 E5:8 F5:8 A4:8~4. A5:8~",                    # 6
    "A5:8 G5:8 F5:8 E5:8 F5:8 E5:8 D5:8 C5:8",         # 7
    "D5:8 E5:8 F5:8 Bb4:8~4. Bb5:8~",                  # 8
    "Bb5:8 A5:8 G5:8 F5:8 E5:8 F5:8 G5:8 E5:8",        # 9
    "D5:8 E5:8 F5:8 A4:8~4. A5:8~",                    # 10
    "A5:8 G5:8 F5:8 E5:8 F5:8 E5:8 D5:8 C5:8",         # 11
    "D5:8 E5:8 F5:8 Bb4:8~4. C6:8~",                   # 12
    "C6:8 Bb5:8 A5:8 G5:8 F5:8 E5:8 F5:8 A5:8",        # 13
    "D5:4 r:8 A5:8 G5:8. F5:8. E5:8",                  # 14
    "G5:4. F5:8~4 r:8 E5:16 F5:16",                    # 15
    "G5:4. F5:4 E5:8 C5:4",                            # 16
    "E5:4. D5:8 D5:4 A4:4",                            # 17
    "r:4 A5:4 G5:8. F5:8. E5:8",                       # 18
    "G5:4 F5:16 E5:8. F5:4 E5:8 F5:8",                 # 19
    "G5:2 F5:4 E5:8 C5:8",                             # 20
    "D5:2. r:4",                                       # 21
    "r:4. D5:8 A5:8. G5:16~16 F5:16 E5:8",             # 22
    "G5:4 F5:16 E5:8. F5:4 r:8 E5:16 F5:16",           # 23
    "G5:4. F5:16 E5:16 F5:4. C5:8",                    # 24
    "E5:4. D5:4 D5:8 A4:4",                            # 25
    "r:4. D5:8 A5:16 G5:8.~8 F5:16 E5:16",             # 26
    "G5:4. F5:4 E5:8 F5:4",                            # 27
    "G5:8 F5:8~4 r:8 E5:4 C5:8",                       # 28
    "A5:8. Bb5:8. A5:16 G5:16 A5:8. A5:16~4",          # 29 (upper voice)
    "r:8 G5:8 A5:8 Bb5:8 C6:8. C6:8. Bb5:16 A5:16",    # 30
    "G5:4. A5:t16 G5:t16 F5:t16 G5:4. A5:8",           # 31
    "A5:8 G5:8 G5:8 F5:8 F5:8 E5:8 E5:8 C5:8",         # 32
]

SONG = song("MELODY 1", bpm=100, pickup=6, bars=BARS)

if __name__ == "__main__":
    build("MELODY", [SONG]).main()
