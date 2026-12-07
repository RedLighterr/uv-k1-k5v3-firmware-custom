#!/usr/bin/env python3
# Melody Box song: the chord progression of Ceza's "Med Cezir" (G#m,
# 167 BPM: here 84, a bar of ours is two of the song's) as a sustained,
# string-like line: long legato notes with vibrato. A bar of one chord is
# two half notes: the chord tone nearest the note before (smooth voice
# leading), then the chord's next tone up or down, the direction turning
# every bar (rising and falling phrases); a bar of several chords is one
# note a chord.
# Only the chords come from the song (a chord chart over its lyrics); the
# line is our own arrangement: intro, the first verse's chords (one bar a
# lyric line), the chorus twice (higher), a closing G#m (the tonic).
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from lib.melody_assets import song
from lib.music_assets import midi

NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]

def name_of(m):
    return f"{NAMES[m % 12]}{m // 12 - 1}"

# Chord tones (pitch classes; C = 0).
CHORD = {
    "C#m": (1, 4, 8),
    "F#m": (6, 9, 1),
    "G#m": (8, 11, 3),
    "B":   (11, 3, 6),
    "E":   (4, 8, 11),
}

def nearest(chord, prev, lo, hi):
    """The tone of chord between lo and hi (MIDI) nearest prev; on a tie
    the lower one."""
    tones = [m for m in range(lo, hi + 1) if m % 12 in CHORD[chord]]
    return min(tones, key=lambda m: (abs(m - prev), m))

DUR = {4: "1", 2: "2", 1: "4"}       # beats -> note value

def step(chord, m, d, lo, hi):
    """The chord's next tone from m in direction d (+1/-1), turning back
    at the range's ends."""
    tones = [t for t in range(lo, hi + 1) if t % 12 in CHORD[chord]]
    ahead = [t for t in tones if (t - m) * d > 0]
    if not ahead:
        d = -d
        ahead = [t for t in tones if (t - m) * d > 0]
    return min(ahead, key=lambda t: abs(t - m))

def section(lines, start, lo, hi, out):
    """Bars of one section: each line 'C#m G#m' a bar, the beats split
    evenly; every note legato with vibrato. Returns the last note."""
    prev, d = start, 1
    for line in lines:
        names = line.split()
        if len(names) == 1:
            a = nearest(names[0], prev, lo, hi)
            prev = step(names[0], a, d, lo, hi)
            out.append(f"{name_of(a)}:2/vl {name_of(prev)}:2/vl")
            d = -d
            continue
        toks = []
        for n in names:
            prev = nearest(n, prev, lo, hi)
            toks.append(f"{name_of(prev)}:{DUR[4 // len(names)]}/vl")
        out.append(" ".join(toks))
    return prev

INTRO = ["C#m", "F#m", "C#m", "G#m", "C#m", "G#m"]
# the first verse, a bar a lyric line ("Şair olmak isteyen..." to
# "Taştan bozma kalplerse...")
VERSE = ["C#m G#m", "C#m", "G#m", "C#m", "C#m", "G#m C#m", "G#m",
         "C#m F#m G#m C#m", "G#m", "C#m", "G#m", "B C#m", "G#m",
         "C#m", "G#m"]
# "Kanadımı kırdılar..." four lines, twice
CHORUS = ["C#m", "G#m", "C#m", "G#m"] * 2

BARS = []
last = section(INTRO, midi("C#5"), midi("G#4"), midi("G#5"), BARS)
last = section(VERSE, last, midi("G#4"), midi("G#5"), BARS)
for _ in range(2):
    last = section(CHORUS, midi("E5"), midi("C#5"), midi("C#6"), BARS)
BARS.append("G#4:1/v")                # the tonic, held

SONG = song("MED CEZIR", bpm=84, pickup=48, bars=BARS)

if __name__ == "__main__":
    for i, b in enumerate(BARS, 1): print(i, b)
