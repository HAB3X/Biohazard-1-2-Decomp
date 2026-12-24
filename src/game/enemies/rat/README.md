# Rat

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **rat**

**This folder:** Rat (type 4).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [rat.c](rat.c)

| Function | What it does |
|---|---|
| `Rat_SetUp` | Action 0: the rat appears |
| `Rat_IdleStep` | Action 1, step 0: the rat stands still for two to five seconds, playing its two idle animations (0x64 and 0x65) at random, each for one to two seconds; then it ... |
| `Rat_Wander` | Action 1, step 1: the rat runs about for two to five seconds, now and then changing how fast it turns, and turning hard while it touches a wall; then it stands ... |

### [rat_update.c](rat_update.c)

| Function | What it does |
|---|---|
| `Rat_Update` | Runs one frame of a rat: it cannot be hit, then its current action runs and it moves as its animation says |

Made by `tools/signs.py`.
