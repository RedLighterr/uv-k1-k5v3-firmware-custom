#!/usr/bin/env python3
# Deep Delve read-only assets: the 8x8 tile sprites, the monster table and
# the texts. The sprites are read onto app_main's stack at launch (off the
# 4 KiB overlay); the monster rows and the texts are read when needed.
#
#   ./gen_assets.py delve_assets.bin delve_assets.h
import os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from app_assets import Assets

# 8x8 sprites, drawn row by row ('#' = black). Converted to the LCD page
# format: 8 column bytes, bit 0 = top row. Order = the app's SPR_* enum.
SPRITES = {
    "wall": [
        "########",
        "#..#...#",
        "########",
        "...#..#.",
        "########",
        "#..#...#",
        "########",
        "...#..#.",
    ],
    "floor": [
        "........",
        "........",
        "........",
        "...#....",
        "........",
        "........",
        "........",
        "........",
    ],
    "stairs": [
        "........",
        "......##",
        "......#.",
        "....###.",
        "....#...",
        "..###...",
        "..#.....",
        "###.....",
    ],
    "potion": [
        "...##...",
        "...##...",
        "..#..#..",
        ".#....#.",
        ".######.",
        ".######.",
        "..####..",
        "........",
    ],
    "gold": [
        "........",
        "..####..",
        ".##..##.",
        ".#.##.#.",
        ".#.##.#.",
        ".##..##.",
        "..####..",
        "........",
    ],
    "weapon": [
        "......##",
        ".....###",
        "....###.",
        "#..###..",
        ".####...",
        "..##....",
        ".#.##...",
        "#.......",
    ],
    "armor": [
        "........",
        ".######.",
        ".#.##.#.",
        ".######.",
        ".######.",
        "..####..",
        "...##...",
        "........",
    ],
    "player": [
        "...##...",
        "...##...",
        ".######.",
        "#..##..#",
        "...##...",
        "..#..#..",
        ".#....#.",
        ".#....#.",
    ],
    # monsters, in the MONSTERS order below
    "rat": [
        "........",
        "........",
        "........",
        ".##.....",
        "#####...",
        ".######.",
        "..#..#.#",
        "........",
    ],
    "bat": [
        "........",
        "#..##..#",
        "##.##.##",
        "########",
        ".#.##.#.",
        "........",
        "........",
        "........",
    ],
    "goblin": [
        "........",
        "#.###..#",
        ".#####.#",
        "..#.#..#",
        ".#####.#",
        "..###.##",
        "..#.#...",
        ".##.##..",
    ],
    "skeleton": [
        "..###...",
        "..#.#...",
        "..###...",
        ".#####..",
        "#.###.#.",
        "..###...",
        "..#.#...",
        ".##.##..",
    ],
    "orc": [
        ".#####..",
        "##.#.##.",
        "#######.",
        "#.#.#.#.",
        "#######.",
        ".#####..",
        ".#...#..",
        "##...##.",
    ],
    "wraith": [
        "..###...",
        ".#####..",
        ".#.#.#..",
        ".#####..",
        "#######.",
        "#######.",
        "#.#.#.#.",
        "........",
    ],
    "troll": [
        "########",
        "#.####.#",
        "########",
        "##....##",
        "########",
        ".######.",
        ".##..##.",
        "###..###",
    ],
    "dragon": [
        "#.....#.",
        "##...##.",
        ".#####..",
        "##.#.###",
        "#######.",
        ".#####.#",
        "..#.#.#.",
        ".##.###.",
    ],
}

def page_bytes(rows):
    assert len(rows) == 8 and all(len(r) == 8 for r in rows)
    return [sum(1 << y for y in range(8) if rows[y][x] == "#") for x in range(8)]

ORDER = ["wall", "floor", "stairs", "potion", "gold", "weapon", "armor",
         "player", "rat", "bat", "goblin", "skeleton", "orc", "wraith",
         "troll", "dragon"]
assert set(ORDER) == set(SPRITES)
SPR = sum((page_bytes(SPRITES[n]) for n in ORDER), [])

# name, hp, atk, def, xp, first depth. Row stride: 6 bytes of stats; names
# in their own table (normal font).
MONSTERS = [
    ("Rat",      3, 2, 0,  1, 1),
    ("Bat",      4, 3, 0,  2, 1),
    ("Goblin",   7, 4, 1,  4, 2),
    ("Skeleton", 10, 5, 2,  6, 4),
    ("Orc",      14, 7, 2,  9, 6),
    ("Wraith",   16, 8, 3, 12, 8),
    ("Troll",    24, 10, 4, 18, 11),
    ("Dragon",   34, 13, 5, 30, 14),
]
MON = []
for _, hp, atk, df, xp, depth in MONSTERS:
    MON += [hp, atk, df, xp, depth, 0]

# Messages: the app's MSG_* order, normal font (18 characters a line).
MSGS = [
    "",
    "You drink a potion",
    "No potions left",
    "Better weapon!",
    "Better armor!",
    "Found gold",
    "Got a potion",
    "Stairs: MENU",
    "Level up!",
    "No stairs here",
    "Sound on",
    "Sound off",
]

from lib.music_assets import note_table, song, fx

# Original tunes for lib/music.h (durations: e eighth, q quarter, h half...).
TITLE = song(60, "A4:q C5:e E5:e A5:q G5:e E5:e F5:q D5:e F5:e E5:h r:q "
                 "A4:q C5:e E5:e A5:q B5:e C6:e B5:q G#5:e E5:e A5:h r:h")
DUNGEON = song(90, "A4:h r:q E5:q D5:h C5:q B4:q A4:h r:h "
                   "F4:h r:q C5:q B4:h G#4:q B4:q A4:h r:w")
DEATH = song(70, "G5:e E5:e C5:e A4:dq r:e E4:w")

# Effects, the app's FX_* order: (from Hz, to Hz, ms; a power of two).
FX = [
    (900, 600, 64),      # FX_HIT    you hit a monster
    (300, 150, 128),     # FX_HURT   a monster hits you
    (1000, 300, 128),    # FX_KILL
    (1200, 1800, 64),    # FX_PICK   gold, weapon, armor, potion found
    (500, 900, 128),     # FX_DRINK
    (600, 1800, 256),    # FX_LEVEL
    (1500, 400, 256),    # FX_STAIRS
]

a = Assets("DELVE")
a.text("T_TITLE", "DEEP DELVE")
a.text("T_CONT", "MENU continue")
a.text("T_NEW", "* new game")
a.text("T_DEPTH", "Depth ")
a.text("T_DIED", "You died")
a.text("T_BACK", "MENU: last save")
a.text("T_BEST", "Best ")
a.text("T_KEYS", "2468 MOVE 0 POTION 1 SOUND")
a.table("T_MON", [m[0] for m in MONSTERS], stride=10)
a.table("T_MSG", MSGS, stride=19)
# The data block, read once onto app_main's stack (DATA_LEN bytes from SPR).
# NOTES and FX are 16-bit: keep them at even offsets from SPR.
a.u8("SPR", SPR)            # 16 sprites x 8 bytes
a.u8("MON", MON)            # 8 monsters x 6 bytes
a.u16("NOTES", note_table())
a.u16("FX", [v for f in FX for v in fx(*f)])
a.u8("SONG_TITLE", TITLE)
a.u8("SONG_DUNGEON", DUNGEON)
a.u8("SONG_DEATH", DEATH)
assert (len(SPR) + len(MON)) % 2 == 0
a.const("DATA_LEN", len(SPR) + len(MON) + 2 * 31 + 2 * 3 * len(FX)
        + len(TITLE) + len(DUNGEON) + len(DEATH))
a.const("SPR_COUNT", len(ORDER))
a.const("MON_COUNT", len(MONSTERS))
if __name__ == "__main__":
    a.main()
