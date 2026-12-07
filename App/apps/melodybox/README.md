# Melody Box

[Melody](../melody/README.md), [Melody 2](../melody2/README.md),
Moonlight 3, Med Cezir and Neyim Var Ki in one app, chosen from a list. Receive only: no TX.

| # | Song | |
|---|---|---|
| 1 | MELODY 1 | Melody's tune, 32 bars, 100 BPM |
| 2 | MELODY 2 | the guitar solo with bends and vibrato, 120 BPM |
| 3 | MOONLIGHT 3 | Beethoven, "Moonlight" Sonata, 3rd movement: the exposition (bars 1-64, the loop makes its repeat), 144 BPM; the highest note of both hands, G1-E6 (`moonlight.py`) |
| 4 | MED CEZIR | Ceza's "Med Cezir": its chords (G#m) as our own string-like line: long legato notes with vibrato, 84 BPM (the song's 167, a bar here is two of its bars); intro, the first verse, the chorus twice (`medcezir.py`) |
| 5 | NEYIM VAR KI | from a piano sheet, 90 BPM: the right hand's four-bar melody over C#m F#m B A, all 48 bars as on the sheet; C#5-E6 (`neyimvarki.py`) |

## Keys

| Where | Key | Action |
|---|---|---|
| list | `UP` / `DOWN` (UV-K1: `LEFT` / `RIGHT`) | choose a song |
| list | `MENU` | play it |
| list | `1`-`9` | play that song |
| list | `EXIT` | quit |
| song | `MENU` | play / pause (at the end: play again) |
| song | `*` | from the start |
| song | `UP` / `DOWN` | tempo -/+ 5 BPM (40-240) |
| song | `1` | loop on/off (`LOOP` in the status bar) |
| song | `EXIT` | back to the list |

Saved: loop, the last song (the list opens on it) and each song's tempo.

## Adding a song

Songs 1-2 are imported from the single-song apps' `gen_assets.py` (each
defines `SONG`); Songs 3-5 live here (`moonlight.py`, `medcezir.py`, `neyimvarki.py`). Add a song in
one of those places and list it in `gen_assets.py`. Up to 13 songs, as long
as they fit the 3840 B asset area (two bytes a note; now 2969 B are used).
Notation: `../lib/melody_assets.py`.
