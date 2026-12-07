# CSS Scan: scan a range and find the CTCSS / DCS of each signal

CSS Scan is an overlay app for the F4HWN Labs firmware (v6.3.0, API level 3)
on the Quansheng UV-K1 / UV-K5 v3. It scans between two frequencies in a step
you choose, stops on each signal, finds its CTCSS tone or DCS code, lists the
channels it heard, and writes the one you pick (frequency and tone) to the VFO.

It grew from [CSS Finder](../cssfinder/README.md), which listens on one
frequency only. The two can be installed side by side.

## Use

1. Set the VFO in the band you want to scan, FM, with the squelch above 0.
2. Launch **CSS Scan**: it waits on the VFO frequency (`PTT scan`). Press
   `0` for the menu to set **Start**, **End** and **Step** (first time: the
   VFO frequency +- 1 MHz, 12.5 kHz).
3. Press **`PTT`** to start the scan, `PTT` again to stop it. The app never
   transmits: PTT is only its trigger.
4. When a signal stops the scan, its tone appears in big digits and goes to
   the list with its frequency. The scan resumes 2 s after the signal ends.
5. Select a line with `UP`/`DOWN` and press `MENU` (frequency + RX/TX tone) or
   `*` (frequency + TX tone only, for a repeater): the app closes and the VFO
   is set.

## Screen

```
[CSS SCAN] YCE 🔈           battery
   446.006 25               scanning: the frequency, big
 Scanning                   (or the tone info, "PTT scan", "Carrier")
>446.00625 88.5 Hz   x3  F:KEYS   channels heard, newest first
 446.05625 D023N     x1
-87dBm          446.00625   RSSI, tuned frequency
```

On a signal the big line shows the tone (`88.5 Hz`, `D023N`), `NO TONE`
(carrier without tone) or `----`; line 2 shows the measured CTCSS frequency
(`CTCSS  meas 88.4`) or `DCS code`.

## Keys

| Key | Action |
|---|---|
| `UP` / `DOWN` | Select a line in the list (UV-K1: `LEFT` / `RIGHT`) |
| `MENU` | Write the selected frequency and tone to the VFO, RX and TX, and close |
| `*` | Write the selected frequency and the tone to TX only, and close |
| `PTT` | Start / stop the scan (the app never transmits) |
| `0` | Mini menu (below) |
| `3` | Skip this frequency now |
| `9` | Lock this frequency out for the session (up to 8; `Locks full` after) |
| `1` | Speaker on / off (saved; the squelch gates it) |
| `2` | Clear the list |
| `F` | Key map (2 pages: `UP`/`DOWN` or `F`; any other key closes it) |
| `EXIT` | Close without writing |

## Mini menu (`0`)

| Row | `MENU` does |
|---|---|
| `Scan  ON/OFF` | Start / stop the scan, as `PTT` (stopped: listen on the current frequency) |
| `Start 446.00625` | Type the digits of `XXX.XXXXX` MHz from the left, the missing ones as zeros: `446` = 446.00000, `44600625` = 446.00625 (PMR446 channel 1), 9 digits from 1 GHz. `*` deletes, `MENU` confirms, `EXIT` cancels |
| `End   146.000` | Same. Start and End may be typed in either order |
| `Step  12.5k` | Next step: 5 / 6.25 / 10 / 12.5 / 25 kHz |
| `Clear locks  2` | Forget the lockouts |

`UP`/`DOWN` move, `EXIT` closes the menu. Range, step and speaker are saved.

## Limits

- **The range must stay on the VFO's side of the 280 MHz RF switch** and out
  of the 630-840 MHz hole: the firmware chooses the receive path for the VFO
  when the app starts. A frequency on the other side is refused
  (`Not in VFO band`); to scan UHF, set the VFO on UHF first.
- Fast scan, as the firmware's and Spectrum3D's: after each retune, the
  BK4829 glitch indicator settles, the first RSSI read is dropped, and a step at
  the VFO's squelch open level is measured again 1 ms later before
  the scan stops. If the squelch then does not open within 0.4 s (noise), the
  scan goes on; on a real signal it resumes 2 s after the signal ends. Steps
  run in 50 ms batches between looks at the keys and
  the screen.
- Needs a non-zero squelch: the stop level comes from the squelch setting (SQL 0
  stops on every step).
- To fit the 4 KiB app space, CSS Scan leaves out CSS Finder's DCS inverted
  alias line and the padding in the key map.

## How it works

Detection is CSS Finder's: the BK4819 CxCSS scan, CTCSS after two equal
readings, DCS as a valid Golay word (see CSS Finder's README). Retuning writes
the frequency registers and cycles the receiver, as the firmware's Spectrum3D
app does. The CTCSS / DCS tables live in the app's assets and are copied onto
the stack at launch; the list and the lockouts live on the stack too.

Host tests (`test/run.sh`, Docker): the decoders against the firmware's
`dcs.c` logic, the list, and the scan stepping and range entry.

## Build

```bash
./compile-app.sh cssscan
```

`build/Apps/CSSScan.app`, 4096 B of 4096 B (v0.1), plus 582 B of assets.

## Credits and licence

CSS Scan by TA6YCE. The detection registers, the tuning and the CTCSS/DCS
tables follow the F4HWN firmware by Armel F4HWN
(<https://github.com/armel/uv-k1-k5v3-firmware-custom>). Apache License 2.0.
