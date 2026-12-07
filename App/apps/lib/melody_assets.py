#!/usr/bin/env python3
# lib/melody_assets.py: build the assets of lib/melody_player.h from a song
# written bar by bar.
#
#   from lib.melody_assets import melody
#   melody("MELODY", bpm=100, pickup=6, bars=[...]).main()
#
# Song format in the assets: NOTE_COUNT pairs {note, ticks}. note bits 0-4:
# 0 a rest, 1.. an index in NOTES, by semitone from the song's lowest note;
# bit 5 legato; bits 6-7 the effect (melody_player.h). A tick is 1/48 of a
# whole note, so triplets and dotted values fit; tied notes are merged into
# one pair (up to 255 ticks).
#
# A bar is a string of tokens, 4/4, written pitch:
#   NOTE:DUR      A4:8  Bb5:4.  C#5:2..  DUR = 1 2 4 8 16, t4 t8 t16
#                 (triplets), with '.' or '..'
#   r:DUR         a rest
#   A4:8~4.       one note, tied durations
#   A5:8~         tied into the first note of the next bar (same pitch)
#   E6:4./bl      flags after '/': b bend up 1/2 tone, B bend up a whole
#                 tone, v vibrato (one effect a note), l legato (no gap
#                 before the next note). Flags of tied parts add up.
# A bend glides up in 128 ms and stays up to the note's end; a bend and
# release is two notes: "G5:4/Bl G5:8". The build checks that every bar
# adds up to 4/4 (the first one to `pickup` ticks for a pickup).
import sys
from app_assets import Assets
from lib.music_assets import midi, hz, reg71

WHOLE = 48                     # ticks in a whole note
DUR = {"1": 48, "2": 24, "4": 12, "8": 6, "16": 3, "t4": 8, "t8": 4, "t16": 2}
FX = {"b": 1, "B": 2, "v": 3}  # effect code, note bits 6-7
FX_UP = {0: 0, 1: 1, 2: 2, 3: 1}   # semitones the effect reaches above
LEGATO = 0x20

def ticks(d):
    if d.endswith(".."):
        return DUR[d[:-2]] * 7 // 4
    if d.endswith("."):
        return DUR[d[:-1]] * 3 // 2
    return DUR[d]

def parse(bars, pickup):
    """[[midi or 0, ticks, fx, legato]] from the bars, ties merged."""
    notes = []
    tie = None                 # midi tied over from the previous bar
    for n, bar in enumerate(bars, 1):
        total = 0
        for tok in bar.split():
            body, _, flags = tok.partition("/")
            name, durs = body.split(":")
            parts = durs.split("~")
            fwd = parts[-1] == ""
            if fwd: parts = parts[:-1]
            t = sum(ticks(d) for d in parts)
            total += t
            m = 0 if name == "r" else midi(name)
            if set(flags) - set(FX) - {"l"}:
                sys.exit(f"bar {n}: {tok}: unknown flag")
            fx = [FX[c] for c in flags if c in FX]
            if len(fx) > 1 or (m == 0 and flags):
                sys.exit(f"bar {n}: {tok}: one effect a note, none on a rest")
            if tie is not None:
                if m != tie:
                    sys.exit(f"bar {n}: {tok} does not continue the tied note")
                last = notes[-1]
                last[1] += t
                if fx:
                    if last[2] and last[2] != fx[0]:
                        sys.exit(f"bar {n}: {tok}: two effects on one tied note")
                    last[2] = fx[0]
                last[3] |= "l" in flags
            else:
                notes.append([m, t, fx[0] if fx else 0, "l" in flags])
            tie = m if fwd else None
        want = pickup if n == 1 else WHOLE
        if total != want:
            sys.exit(f"bar {n}: {total} ticks, {want} expected")
    if tie is not None:
        sys.exit("the last note is tied to nothing")
    if any(t > 255 for _, t, _, _ in notes):
        sys.exit("a note is longer than 255 ticks")
    return notes

def melody(guard, bpm, pickup, bars):
    """The Assets of one song (call .main() on it)."""
    notes = parse(bars, pickup)
    low = min(m for m, *_ in notes if m)
    song = []
    p_max = 0
    top = 0                    # the highest table index an effect reaches
    for m, t, fx, leg in notes:
        p = m - low + 1 if m else 0
        p_max = max(p_max, p)
        if p: top = max(top, p + FX_UP[fx])
        song += [p | (LEGATO if leg else 0) | fx << 6, t]
    if p_max > 0x1F:
        sys.exit(f"the song spans {p_max} semitones, 31 at most")
    table = [0] + [reg71(hz(low + i)) for i in range(top)]

    a = Assets(guard)
    # The data block, read once onto app_main's stack (DATA_LEN bytes from NOTES).
    a.u16("NOTES", table)
    a.u8("SONG", song)
    a.const("DATA_LEN", 2 * len(table) + len(song))
    a.const("NOTE_COUNT", len(notes))
    a.const("P_MAX", p_max)
    a.const("LOW_MIDI", low)
    a.const("TPB", WHOLE // 4)
    a.const("BAR_T", WHOLE)
    a.const("PICK_T", pickup)
    a.const("BAR_COUNT", len(bars))
    a.const("TOTAL_T", pickup + WHOLE * (len(bars) - 1))
    a.const("DEF_BPM", bpm)
    return a
