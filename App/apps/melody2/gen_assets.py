#!/usr/bin/env python3
# Melody 2 read-only assets: the note table and the song, built by
# lib/melody_assets.py (format and notation there).
#
#   ./gen_assets.py melody2_assets.bin melody2_assets.h
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import song, build

# A guitar solo transcribed from a tab sheet: 4/4, quarter = 120, treble
# clef with an 8 below, played at written pitch, no key signature; one
# string per bar, numbered as on the sheet. Diamond notes (tapped, semi
# and pinch harmonics) at the pitch they are written. Played: bends (b
# 1/2 tone, B whole tone; a bend and release is two notes), vibrato where
# the sheet has a wavy line (v, not on bent notes: one effect a note),
# slurs (l). Not played: slides, palm mute, accents, staccato, the 1/4
# tone bends of bar 18 (a 1/2 tone bend).
BARS = [
    "r:2 r:8 G6:8 G6:8 G6:8",                          # 1
    "G6:8/l F6:8 F6:8 F6:8 E6:8 E6:8 E6:8 E6:8",       # 2
    "E6:8/l D6:8 D6:4./v G6:8 G6:8 G6:8",              # 3
    "G6:8/l F6:8 F6:8 F6:8 E6:8 E6:8 E6:8/l D6:8",     # 4
    "D6:8/l E6:8 E6:4./b G6:8 G6:8 G6:8",              # 5
    "G6:8/l F6:8 F6:8 F6:8 E6:8 E6:8 E6:8/l D6:8",     # 6
    "D6:8/l E6:8 E6:4./b E6:4 D6:8",                   # 7
    "E6:2~2~/b",                                       # 8 (bend held)
    "E6:2~8 D4:8 A4:8/l G4:8",                         # 9
    "A4:16/l Bb4:8.~2.~/v",                            # 10
    "Bb4:4. D4:8 A4:t16/l Bb4:t4 Bb4:t4/l A4:t8.",     # 11
    "F4:1~/v",                                         # 12
    "F4:8 D4:8 F4:8 D4:8 G5:4/Bl G5:8 F4:8",           # 13
    "G4:16/l A4:4. A4:16 r:4 A4:8 Bb4:8",              # 14
    "Bb4:8/l C5:8 C5:8 C5:8 C5:8/l D5:8 E6:16 E6:8.",  # 15
    "A5:8/l Bb5:8 Bb5:8./vl C6:16 r:16 r:16 A5:8 Bb5:8/l C6:16 C6:16/v",  # 16
    "r:16 A5:16/l Bb5:8 Db6:8 D6:8 Db6:8 D6:8 E6:8 E6:16/b r:16",        # 17
    "E6:2~8/v E6:8/bl E6:4/l",                         # 18
    "D6:8 r:4 G6:4. F6:4~/v",                          # 19
    "F6:8 r:4 G5:8/B A5:8 D6:8 C6:4~/B",               # 20 (C6 bend held)
    "C6:16/l B5:16 C6:8 A5:4 G5:8 F5:4 r:8",           # 21
    "r:8 r:8 r:8 r:8 E5:4/bl E5:4",                    # 22
    "r:8 r:8 r:4 D6:8/l E6:8/l F6:8~8",                # 23
    "r:4 A5:8/l Bb5:8 C6:8~8 r:8 D5:8",                # 24
    "F5:8/l G5:8 A5:4 A5:2~/b",                        # 25 (bend held)
    "A5:2~4 r:8 A4:8",                                 # 26
    "A5:t4/b A5:t4 G5:t4 F5:2~/v",                     # 27
    "F5:8~8 r:8 A4:8 Db5:8/l D5:8 E5:t4 F5:t8",        # 28
    "F5:t16/l G5:t8/l E5:2/v r:4 D5:8",                # 29
    "Db5:2/v r:4 Bb4:4",                               # 30
    "A4:2./vl A4:4~/bl",                               # 31 (bend held)
    "A4:2. A4:4/l",                                    # 32 (release)
    "D5:2..~8/v",                                      # 33
]

SONG = song("MELODY 2", bpm=120, pickup=48, bars=BARS)

if __name__ == "__main__":
    build("MELODY2", [SONG]).main()
