#!/usr/bin/env python3
# lib/music_assets.py: build the assets of lib/music.h from readable songs.
#
#   from lib.music_assets import note_table, song, fx
#   a.u16("NOTES", note_table())                 # 31 REG_71 values
#   a.u8("SONG_X", song(120, "A4:q C5:e E5:e r:q A5:h"))
#   a.u16("FX", fx(900, 600, 64) + fx(300, 150, 128))   # mus_fx(r0, r1, shift)
import math
#
# A note is NAME[#|b]OCTAVE:DURATION, a rest r:DURATION. Durations, in units
# of the song's unit (ms): s 1, e 2, de 3, q 4, dq 6, h 8, dh 12, w 16.
# Pitches 1-30 run by semitone from LOWEST (E4) to A6.

LOWEST = 64      # MIDI number of pitch 1: E4
DUR = {"s": 0, "e": 1, "de": 2, "q": 3, "dq": 4, "h": 5, "dh": 6, "w": 7}
NAMES = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}

def midi(name):
    n = NAMES[name[0].upper()]
    rest = name[1:]
    if rest[0] == "#": n += 1; rest = rest[1:]
    elif rest[0] == "b": n -= 1; rest = rest[1:]
    return 12 * (int(rest) + 1) + n

def hz(m):
    return 440.0 * 2 ** ((m - 69) / 12)

def reg71(f_hz):
    """The BK4829 tone 1 register value of f_hz, as scale_freq()."""
    return (round(f_hz) * 1353245 + (1 << 16)) >> 17

def note_table():
    """REG_71 values of pitches 0-30 (0 unused)."""
    return [0] + [reg71(hz(LOWEST + i)) for i in range(30)]

def fx(f0_hz, f1_hz, ms):
    """One effect for mus_fx(): (REG_71 from, REG_71 to, shift), the length
    rounded to a power of two (ms = 2^shift, 16-4096)."""
    shift = max(4, min(12, round(math.log2(ms))))
    return [reg71(f0_hz), reg71(f1_hz), shift]

def song(unit_ms, text):
    assert 1 <= unit_ms <= 255
    out = [unit_ms]
    for tok in text.split():
        name, dur = tok.split(":")
        pitch = 0 if name == "r" else midi(name) - LOWEST + 1
        if not 0 <= pitch <= 30:
            raise SystemExit(f"note {tok} is out of the E4-A6 range")
        out.append(DUR[dur] << 5 | pitch)
    return out + [0xFF]
