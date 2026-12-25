# Rat

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **rat**

**This folder:** The rat (enemy type 4): it appears, then scurries about the room at random, now standing still, now running.

## How it works

- **In the game:** rats appear, then scurry about the room at random, now standing still, now running.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its actions: 0 appear, 1 move about, which has two steps: 0 stand still and 1 run about.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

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
