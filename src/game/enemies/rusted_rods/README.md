# Rusted rods

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **rusted rods**

**This folder:** The rusted steel rods of the Queen Leech fight (enemy type 56): some follow the Queen Leech, others fall and can hit a player.

## How it works

- **In the game:** the rusted steel rods of the Queen Leech fight. Sort 0 is drawn all the time and copies the Queen Leech's movements; the other sorts wait out of sight, then fall in ahead of the Queen Leech and can hit a player.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. In action 4 the rods hold one animation while the Queen Leech is in its own action 4; the console that drops a cluster tells the other players.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [rusted_rods.c](rusted_rods.c)

| Function | What it does |
|---|---|
| `RustedRods_Update` | Runs one cluster of rods for one frame |
| `RustedRods_SetUp` | Action 0: sets a new cluster of rods up, by its sort |
| `RustedRods_FollowQueenLeech` | Action 1: the standing rods (sort 0) move in time with the Queen Leech |
| `RustedRods_SyncMotion` | The rods play the animation that goes with the Queen Leech's |
| `RustedRods_Hide` | Action 5: the rods are not drawn: you no longer see them |
| `RustedRods_RunFallAction` | Action 2: a cluster falls and strikes |
| `RustedRods_FallAndStrike` | A cluster of rods waits, falls, hits and is put away again |

### [rusted_rods_f1.c](rusted_rods_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RustedRods_SpawnLandingEffect` | Starts the effect on the floor where falling rods land |

### [rusted_rods_f2.c](rusted_rods_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RustedRods_FollowQueenLeech` | Action 1: the standing rods (sort 0) move in time with the Queen Leech |
| `RustedRods_Hide` | Action 5: the rods are not drawn: you no longer see them |
| `RustedRods_RunFallAction` | Action 2: a cluster falls and strikes (RustedRods_FallAndStrike in rusted_rods.c) |

### [rusted_rods_hold_motion.c](rusted_rods_hold_motion.c)

| Function | What it does |
|---|---|
| `RustedRods_HoldMotion` | Action 4: the rods play animation 2 for as long as the Queen Leech is drawn |

### [rusted_rods_send_action.c](rusted_rods_send_action.c)

| Function | What it does |
|---|---|
| `RustedRods_StartDropAhead` | Action 3: a hidden cluster waits for the Queen Leech to call for rods, then takes its place ahead of it |
| `RustedRods_SendActionOnline` | (Online) tells the other players' machines what the rods are doing, when an action asked for that |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
