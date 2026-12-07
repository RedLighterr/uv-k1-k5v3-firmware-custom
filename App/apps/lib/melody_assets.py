#!/usr/bin/env python3
# lib/melody_assets.py: build the assets of lib/melody_player.h from a song
# written bar by bar.
#
#   from lib.melody_assets import song, build
#   SONG = song("MELODY 1", bpm=100, pickup=6, bars=[...])
#   build("MELODY", [SONG]).main()          # one song or several
#
# In the assets: the titles (T_TITLE), then SONGS, a directory of song_t
# (melody_player.h) and one data block a song: its note table (REG_71
# values), then pairs {note, ticks}. note bits 0-4:
# 0 a rest, 1.. an index in the table, by semitone from the song's lowest note;
# bit 5 legato; bits 6-7 the effect (melody_player.h). A song spanning more
# than 31 semitones is wide (song_t.flags SONG_WIDE): it may have no effect;
# its note bits 0-5 are the pitch (63 semitones at most), bit 6 legato. A
# tick is 1/48 of a whole note, so triplets and dotted values fit; tied
# notes are merged into one pair (up to 255 ticks).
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
import struct, sys
from app_assets import Assets
from lib.music_assets import midi, hz, reg71

WHOLE = 48                     # ticks in a whole note
DUR = {"1": 48, "2": 24, "4": 12, "8": 6, "16": 3, "t4": 8, "t8": 4, "t16": 2}
FX = {"b": 1, "B": 2, "v": 3}  # effect code, note bits 6-7
FX_UP = {0: 0, 1: 1, 2: 2, 3: 1}   # semitones the effect reaches above
LEGATO = 0x20
WIDE_LEGATO = 0x40
SONG_WIDE = 0x01               # song_t.flags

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

TITLE_MAX = 14                 # list row: "> 1 " + title, 7 px a character
SONG_T = 16                    # sizeof(song_t) in melody_player.h
CFG_SONGS = 13                 # songs whose tempo the config keeps
ROLL_H = 33                    # piano roll height in px (ROLL_BOT - ROLL_TOP - 2)

def song(title, bpm, pickup, bars):
    """One song for build(): title (shown in the list and the status bar,
    capitals, 14 characters at most), default tempo, ticks of the first
    bar (48 without a pickup), the bars."""
    return dict(title=title, bpm=bpm, pickup=pickup, bars=bars)

def block(s):
    """(song_t fields, data block) of one song."""
    notes = parse(s["bars"], s["pickup"])
    low = min(m for m, *_ in notes if m)
    p_max = max(m - low + 1 for m, *_ in notes if m)
    wide = p_max > 0x1F
    if wide and any(fx for _, _, fx, _ in notes):
        sys.exit(f"{s['title']}: spans {p_max} semitones; over 31, no effects")
    if p_max > 0x3F:
        sys.exit(f"{s['title']}: the song spans {p_max} semitones, 63 at most")
    data = []
    top = 0                    # the highest table index an effect reaches
    for m, t, fx, leg in notes:
        p = m - low + 1 if m else 0
        if p: top = max(top, p + FX_UP[fx])
        if wide: data += [p | (WIDE_LEGATO if leg else 0), t]
        else:    data += [p | (LEGATO if leg else 0) | fx << 6, t]
    table = [0] + [reg71(hz(low + i)) for i in range(top)]
    blob = struct.pack(f"<{len(table)}H", *table) + bytes(data)
    bars = len(s["bars"])
    if bars > 255 or not 40 <= s["bpm"] <= 240:
        sys.exit(f"{s['title']}: too many bars or a tempo out of 40-240")
    rollk = min(24, ROLL_H * 16 // max(1, p_max - 1))   # 1.5 px at most
    hd = dict(n=len(notes), total=s["pickup"] + WHOLE * (bars - 1),
              tab=len(table), low=low, bars=bars, pick=s["pickup"],
              bpm=s["bpm"], rollk=rollk, flags=SONG_WIDE if wide else 0)
    return hd, blob

def build(guard, songs):
    """The Assets of an app playing these songs (call .main() on it)."""
    if not 1 <= len(songs) <= CFG_SONGS:
        sys.exit(f"1 to {CFG_SONGS} songs")
    for s in songs:
        if len(s["title"]) > TITLE_MAX or s["title"] != s["title"].upper():
            sys.exit(f"title {s['title']!r}: capitals, {TITLE_MAX} characters at most")
    parts = [block(s) for s in songs]

    # SONGS: the directory (song_t each), then the data blocks; song_t.off
    # counts from SONGS.
    off = SONG_T * len(songs)
    dirs, blobs = b"", b""
    for hd, blob in parts:
        dirs += struct.pack("<HHHHBBBBBBBx", off, len(blob), hd["n"], hd["total"],
                            hd["tab"], hd["low"], hd["bars"], hd["pick"],
                            hd["bpm"], hd["rollk"], hd["flags"])
        blobs += blob
        off += len(blob)

    a = Assets(guard)
    a.table("T_TITLE", [s["title"] for s in songs], stride=TITLE_MAX + 1)
    a.raw("SONGS", dirs + blobs)
    a.const("SONG_COUNT", len(songs))
    a.const("TAB_MAX", max(hd["tab"] for hd, _ in parts))
    a.const("TPB", WHOLE // 4)
    a.const("BAR_T", WHOLE)
    return a
