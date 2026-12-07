# FPS Test: how many frames the LCD can really show

FPS Test is an overlay app for the F4HWN Labs firmware (v6.3.0, API level 3)
on the Quansheng UV-K1 / UV-K5 v3. A block moves on every frame, bouncing
between the screen edges, at a frame period you set in milliseconds. The app
measures the real frame rate, so you can see where the frames stop looking
distinct: the limit of the LCD itself, not of the code.

It only draws: no TX, no radio or register access.

## Use

1. Launch **FPS Test**. The block moves 1 px per frame.
2. Change the frame period: `UP` +1 ms, `DOWN` -1 ms (UV-K1: `RIGHT` / `LEFT`),
   repeating while held. Or press `MENU` and type it.
3. Watch the block: sharp, or smeared and ghosting? Compare, for example,
   44 ms (about 23 fps), 22 ms (about 45 fps) and `max`.

The period and the step are saved on exit.

## Screen

```
[FPS TEST]                  battery
Set 22 ms  1 px             the setting
45.4 fps  22.0 ms           measured, once a second
blit 11.6 ms                time to send the whole screen to the LCD
                            
   ####                     the moving block (16 x 16 px)
   ####
UP/DN MS   MENU SET   EXIT
```

- **fps / ms:** the average over the last second, from frame start to frame
  start.
- **blit:** how long one full-screen transfer to the LCD takes. A frame
  period shorter than the blit plus the drawing cannot be reached: the app
  then runs flat out, as with `max`.
- After a change, `measuring...` shows until the first second is complete.

## Keys

| Key | Run screen | Settings (`MENU`) |
|---|---|---|
| `UP` / `DOWN` (K1: `RIGHT` / `LEFT`) | Frame period +1 / -1 ms (held: repeat) | Select the row |
| `0`-`9` | — | Type the value (`Frame`: up to 3 digits, `0` = max; `Step`: 1-9 px) |
| `*` | — | Delete the last digit of `Frame` |
| `MENU` | Open the settings | Back |
| `EXIT` | Quit | Back |

## Settings

| Row | Values |
|---|---|
| `Frame` | Frame period, 0-999 ms. `0` = `max`: no wait, as fast as the drawing and the blit allow |
| `Step` | Pixels the block moves per frame, 1-9. Same speed at a different frame rate: 1 px at 11 ms or 2 px at 22 ms |

## How it works

- The frame period is timed with `cycles_48mhz` (48 MHz core cycles):
  `delay_ms` only has the 10 ms resolution of the SysTick, so 22 ms would not
  be possible.
- Each frame: keys, move, draw into the framebuffer, `blit_full`, then a busy
  wait until the period is over. The status bar is sent only once a second,
  with the battery sample.
- The firmware drives the LCD SPI at 1/64 of 48 MHz (750 kHz), about 11 ms for
  the whole screen (see `App/driver/st7565.c`). This app does not change it.
