# Melody

Plays a melody on the radio's speaker (BK4829 tone generator) and shows it
as a scrolling piano roll. Receive only: no TX.

## Keys

| Key | Action |
|---|---|
| `MENU` | play / pause (at the end: play again) |
| `*` | from the start |
| `UP` / `DOWN` (UV-K1: `LEFT` / `RIGHT`) | tempo -/+ 5 BPM (40-240) |
| `1` | loop on/off (`LOOP` in the status bar) |
| `EXIT` | quit |

Tempo and loop are saved. While the app runs the receiver is silent; it is
given back on exit.

## Screen

- Top: bar number / bar count, tempo.
- Piano roll: time runs right to left past the playhead (vertical line),
  higher notes are higher; the note playing is drawn thicker. Dotted
  vertical lines are bar lines.
- The song progress, then the state and the note playing (`PLAY  A5`).

## Changing the song

The app is only its song: `gen_assets.py` (`BARS`, one string per bar)
and three lines in `melody_app.c`. The player is `../lib/melody_player.h`,
the notation (`A4:8`, `Bb5:4.`, ties `~`, triplets `t8`, bends and
vibrato `/b /B /v`, legato `/l`) is described in
`../lib/melody_assets.py`. The build checks that every bar adds up to 4/4.
Another song = a copy of this folder (see `melody2`); several songs in one
app: `melodybox`.

The current melody is transcribed from a sheet (treble clef with an 8
below, played at written pitch), bars 1-32; the sheet's bar 33 is bar 14
again. Bar 29 plays the upper voice only (the tone generator is
monophonic).
