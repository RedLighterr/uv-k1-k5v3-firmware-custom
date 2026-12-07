# lib: shared code for our overlay games

Only one overlay app is in RAM at a time (the 4 KiB overlay), so an app can
never call a function of another app. Shared code is therefore shared as
**source**: header-only files that an app includes and compiles into itself.
Unused functions cost nothing (`-ffunction-sections` + `--gc-sections`); what
is used counts against the app's 4 KiB.

| File | What |
|---|---|
| `music.h` | Non-blocking music and sound effects on the BK4829 tone generator |
| `music_assets.py` | Builds the note table, songs and effects for `music.h` in an app's `gen_assets.py` |
| `melody_player.h` | A complete melody player app (piano roll, tempo, loop, bends, vibrato); an app = its song + 3 lines |
| `melody_assets.py` | The bar-by-bar song notation of `melody_player.h`, checked bar by bar |

## music.h

Same method as upstream Hell Maze: the tone generator is set up once, then a
note only writes REG_71 (frequency) and REG_50 (mute), so the game never
waits.

```c
#include "../lib/music.h"

mus_init(api, notes);          /* notes: the NOTES asset, in RAM          */
mus_enable(true);              /* tone generator + amplifier on           */
mus_play(song, true);          /* a song from the assets, looping         */
mus_fx(r0, r1, shift);         /* an effect from the FX asset             */
mus_update(api->ticks_ms());   /* every loop, at least every 10 ms        */
mus_enable(false);             /* before returning: mute, amplifier off,
                                  receiver back (tones_off_rx)            */
```

In `gen_assets.py` (the apps folder is on `sys.path`):

```python
from lib.music_assets import note_table, song, fx
a.u16("NOTES", note_table())
a.u8("SONG_MAIN", song(90, "A4:h r:q E5:q D5:h"))
a.u16("FX", fx(900, 600, 64) + fx(300, 150, 128))
```

- Notes: `NAME[#|b]OCTAVE:DURATION`, E4 to A6; rest `r:DURATION`. Durations
  in units of the song's unit (ms): `s` 1, `e` 2, `de` 3, `q` 4, `dq` 6,
  `h` 8, `dh` 12, `w` 16.
- Effects: a sweep from one frequency to another over a power-of-two length
  (16-4096 ms; `fx()` rounds), so the sweep needs no division.
- While an effect plays, the song goes on silently and is heard again at its
  end.
- Write original tunes.

Users: `delve`; `melody_player.h` (only the tone generator: `mus_enable`, `mus_tone`, `mus_mute`).

## Large screens as separate apps (decided, not built yet)

When a game outgrows 4 KiB, a large screen (shop, inventory, boss fight)
can become its own app, reached with `handoff()`:
- The calling game exits: its RAM is gone. Only the hand-off message
  (32 B) and the app config (16 B, committed at the hand-off) survive.
- So the game must be able to rebuild itself from its save and those 32 B.
  For Deep Delve: the floor is regenerated from the seed; monsters respawn.
- Small calculations (critical hits, damage, odds) stay in the library, not
  in a separate app: a round trip costs a full app load each way.
- Each switch loads 4 KiB from flash, checks the CRC and waits for the keys
  to be released. Eight switches in a row from apps that ran under 300 ms
  each are cut back to the menu.

## melody_player.h

Users: `melody`, `melody2`. Each is a `gen_assets.py` with its bars and a
three-line `<app>_app.c`; see the top of `melody_player.h` and
`melody_assets.py`.
