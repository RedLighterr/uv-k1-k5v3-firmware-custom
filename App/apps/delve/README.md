# Deep Delve: a turn-based dungeon crawler

Deep Delve is an overlay app for the F4HWN Labs firmware (v6.3.0, API level 3)
on the Quansheng UV-K1 / UV-K5 v3. Go down a dungeon floor by floor: fight
monsters, gain levels, find potions, weapons and armor, and see how deep you
get. Every floor is new, generated at random.

It is turn-based: nothing moves until you do, which suits the slow LCD.
It has music and sound effects, off until you switch them on.

## Use

1. Launch **Deep Delve**. On the title screen: `MENU` continues the saved
   game (its depth is shown), `*` starts a new one.
2. Move with `2` `4` `6` `8`. Walk into a monster to attack it.
3. Find the stairs and press `MENU` on them to go down.
4. `1` switches the sound on or off.
5. `EXIT` quits. The game is saved at every stairs: next time you continue
   at the start of that floor.

## Screen

```
HP12/20 L3 D4 P2 $45        [bat]   status bar
################                    16 x 6 tiles of the floor
#......g.......#
#..@.....!.....#
#.........>....#
################
Goblin -4 You -2                    the last message
```

- **Status bar:** `HP` now / max, `L` level, `D` depth, `P` potions, `$` gold.
- Only what you have seen is drawn. Monsters show within 5 tiles.
- **Camera:** the view stays still while you walk in its middle (columns
  4-11, rows 2-3) and moves one tile when you leave it. Shifting the whole
  screen on every step smears on the slow LCD.

## Keys

| Key | Action |
|---|---|
| `2` `4` `6` `8` | Move up / left / right / down (as on the keypad); into a monster: attack |
| `5` | Wait a turn |
| `0` | Drink a potion (heals 6 + 2 x level) |
| `1` | Sound on / off (saved; off the first time) |
| `MENU` | Take the stairs (title: continue, or a new game without a save; after death: back to the save) |
| `*` | Title screen: new game |
| `EXIT` | Quit |

## Rules

- **You:** max HP 12 + 4 per level; attack 2 + level + 2 x weapon; defence
  armor + level / 2. One HP back every 8 turns.
- **Damage:** attack - defence, -1 to +1 at random, at least 1.
- **Level:** the next one at 6 x level² XP. Each level adds 4 HP.
- **Items:** gold, potions, weapon and armor upgrades (up to +15), picked up
  by walking on them.
- **Monsters:** Rat, Bat, Goblin, Skeleton, Orc, Wraith, Troll, Dragon. The
  deeper the floor, the more of them and the stronger. A monster within 5
  tiles chases you; an adjacent one attacks.

## Sound

Original tunes for the title screen, the dungeon (looping) and death, and
short effects: hit, hurt, kill, item found, potion, level up, stairs. They
play on the radio's tone generator without stopping the game
([lib/music.h](../lib/music.h)). While the game runs with sound on, the
receiver is off; it is given back on exit.

## Save and death

- The save is the app config, 16 bytes: the character, the game seed and the
  sound setting, not the map. Each floor is generated again from the seed
  and the depth, identical every time.
- It is a **checkpoint taken on the stairs** (and at a new game): your
  character as it arrived on the floor.
- **Death:** `MENU` takes you back to that checkpoint: the start of the
  floor, as you arrived there. The best depth is kept.
- The firmware writes the save to flash when the app exits with `EXIT`.
  Switching the radio off inside the game loses the floors since the last
  exit.

## Technical

- 32 x 18 floor: 8 rooms joined by L-shaped corridors, items and monsters at
  random, all from `seed x depth`, so a save needs no map.
- The map (576 B) and the asset data block (sprites, monster table, notes,
  effects, songs) live on `app_main`'s stack, off the 4 KiB overlay
  (`gen_assets.py`).
- Host tests (`test/run.sh`): 66 000 floors (borders, reachable stairs,
  monster placement, determinism), the three songs and the effects (register
  writes, end and loop), and 900 000 turns of random play with the sound
  switched on and off, under ASan/UBSan.
