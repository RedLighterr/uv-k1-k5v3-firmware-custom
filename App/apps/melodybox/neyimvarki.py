#!/usr/bin/env python3
# Melody Box song: "Neyim Var Ki", from a piano sheet (q = 90, 4/4, both
# staves in treble clef): a four-bar phrase repeated through all 48 bars,
# C#m - F#m - B - A. The sheet spells some notes flat (Db, Ab); written
# here as sharps.
#
# One voice: the right hand's melody, all 48 bars as on the sheet (bar
# numbers match); the left hand's arpeggio under it is left out, kept
# below for reference.
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import song

# left hand, one bar a chord (not played)
ARPEGGIO = [
    "C#3:8 G#3:8 C#4:8 G#3:8 E4:8 G#3:8 C#4:8 G#3:8",       # C#m
    "F#2:8 C#3:8 F#3:8 C#3:8 A3:8 C#3:8 F#3:8 C#3:8",       # F#m
    "B2:8 F#3:8 B3:8 F#3:8 D#4:8 F#3:8 B3:8 F#3:8",         # B
    "A2:8 E3:8 A3:8 E3:8 C#4:8 E3:8 A3:8 E3:8",             # A
]

# right hand
MELODY = [
    "C#5:4 E5:8 F#5:8 G#5:4 A5:8 G#5:8",
    "F#5:4. G#5:8 E5:4 D#5:8 C#5:8",
    "D#5:4 D#5:8 E5:8 F#5:4 A5:4",
    "C#6:2 E6:4 D#6:4",
]

BARS = MELODY * 12

SONG = song("NEYIM VAR KI", bpm=90, pickup=48, bars=BARS)
