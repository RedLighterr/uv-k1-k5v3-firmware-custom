/*
 * lib/music.h: non-blocking music and sound effects for overlay games.
 *
 * Header-only: include it in one app source. Unused functions cost nothing
 * (-ffunction-sections + --gc-sections).
 *
 * The BK4829 tone generator is set up once (mus_enable(true)); afterwards a
 * note or an effect only writes the tone 1 frequency (REG_71) and the mute
 * word (REG_50), so nothing blocks the game. The method and the register
 * values are those of Hell Maze (App/apps/hellmaze), from App/driver/bk4829.c
 * (BK4819_EnterTxMute / ExitTxMute, scale_freq).
 *
 * Songs and the note table come from the app's assets, built with
 * lib/music_assets.py and read into RAM (the stack) by the app:
 *   song   = [unit ms] [note]... [MUS_END]
 *   note   = duration code (bits 7-5) << 5 | pitch (bits 4-0)
 *   pitch  = 0 rest, 1-30 an index in the note table (REG_71 values)
 *   length = unit ms x MUS_UNITS[duration code]
 * Effects are frequency sweeps (two REG_71 values, a power-of-two length);
 * while one plays the song goes on silently and is heard again at its end.
 *
 * Call mus_update(api->ticks_ms()) at least every 10 ms. Before the app
 * returns, call mus_enable(false): it mutes, switches the amplifier off and
 * gives the receiver back (tones_off_rx).
 */
#ifndef LIB_MUSIC_H
#define LIB_MUSIC_H

#include <stdint.h>
#include <stdbool.h>
#include "../app_api.h"

#define MUS_END       0xFFu
#define MUS_GAP_MS    20u        /* silence at the end of each note */
#define MUS_REG_MUTE  0x50u      /* BK4829: 0xBB18 muted, 0x3B18 tone heard */
#define MUS_REG_TONE  0x71u      /* tone 1 frequency, Hz x 10.32           */
#define MUS_MUTED     0xBB18u
#define MUS_HEARD     0x3B18u

static struct {
    const app_api_t *api;
    const uint8_t  *pos, *loop;  /* song position, loop start (NULL: once) */
    const uint16_t *notes;       /* REG_71 value of pitches 1-30, index 0 unused */
    uint32_t next, gap, fxT;     /* ticks_ms: next note, its gap, effect start */
    uint16_t fxMs, fxF0, fxF1;
    uint16_t tone;               /* REG_71 of the note sounding, 0 = rest */
    uint8_t  unit, fxSh;
    bool     on;
} mus;

static void mus_mute(bool m)
{
    mus.api->bk_write(MUS_REG_MUTE, m ? MUS_MUTED : MUS_HEARD);
}

static void mus_tone(uint16_t reg71)
{
    mus.api->bk_write(MUS_REG_TONE, reg71);
    mus_mute(false);
}

/* Switch the sound on (tone generator ready, amplifier on) or off. */
static void mus_enable(bool on)
{
    const app_api_t *a = mus.api;
    if (on == mus.on) return;
    mus.on = on;
    mus.pos = 0;
    mus.fxMs = 0;
    if (on) {
        a->prepare_tone();          /* tone 1 on, muted, AF to the beep */
        a->audio_path(true);
    } else {
        /* amplifier off first: tones_off_rx clicks while it is on */
        mus_mute(true);
        a->audio_path(false);
        a->tones_off_rx();
    }
}

static void mus_init(const app_api_t *api, const uint16_t *notes)
{
    mus.api = api;
    mus.notes = notes;
}

/* Start a song (see the format above); loop or play it once. */
static void mus_play(const uint8_t *song, bool loop)
{
    if (!mus.on) return;
    mus.unit = song[0];
    mus.pos = song + 1;
    mus.loop = loop ? song + 1 : 0;
    mus.next = mus.api->ticks_ms();
    mus.tone = 0;
}

/* A sweep between two REG_71 values over 2^shift ms (lib/music_assets.py
 * fx() converts Hz and ms); it replaces a running effect. A power-of-two
 * length makes the sweep a shift: no division. */
static void mus_fx(uint16_t r0, uint16_t r1, uint8_t shift)
{
    if (!mus.on) return;
    mus.fxT = mus.api->ticks_ms();
    mus.fxSh = shift;
    mus.fxMs = (uint16_t)(1u << shift);
    mus.fxF0 = r0;
    mus.fxF1 = r1;
}

static void mus_update(uint32_t now)
{
    static const uint8_t UNITS[8] = { 1, 2, 3, 4, 6, 8, 12, 16 };

    if (!mus.on) return;

    if (mus.fxMs) {
        const uint32_t t = now - mus.fxT;
        if (t < mus.fxMs) {
            mus_tone((uint16_t)(mus.fxF0 +
                ((((int32_t)mus.fxF1 - mus.fxF0) * (int32_t)t) >> mus.fxSh)));
            return;
        }
        mus.fxMs = 0;
        if (mus.tone && (int32_t)(now - mus.gap) < 0) mus_tone(mus.tone);
        else mus_mute(true);
    }

    if (!mus.pos) return;
    if ((int32_t)(now - mus.next) >= 0) {
        uint8_t b = *mus.pos++;
        if (b == MUS_END) {
            if (!mus.loop) { mus.pos = 0; mus.tone = 0; mus_mute(true); return; }
            mus.pos = mus.loop;
            b = *mus.pos++;
        }
        mus.next += (uint32_t)mus.unit * UNITS[b >> 5];
        mus.gap = mus.next - MUS_GAP_MS;
        mus.tone = (b & 31u) ? mus.notes[b & 31u] : 0;
        if (mus.tone) mus_tone(mus.tone); else mus_mute(true);
    } else if (mus.tone && (int32_t)(now - mus.gap) >= 0) {
        mus.tone = 0;
        mus_mute(true);
    }
}

#endif /* LIB_MUSIC_H */
