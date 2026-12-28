# Type 58

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 58**

**This folder:** Enemy type 58; which thing it is, is not known yet. It is an object in the room that the right weapon destroys.

## How it works

- **In the game:** an object in the room that the right weapon destroys (File 1).
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. It comes in four variants; variant 0 comes back some time after it is destroyed, variant 1 is never drawn itself. Each action has a function for each variant (`step_tables_f1.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Not worked out yet:** which thing in the game it is.
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy58_f1.c](enemy58_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy58_Update` | Runs the object for one frame |
| `Enemy58_InitRespawning` | Sets up variant 0: drawn, with no shadow, and back some time after it is destroyed |
| `Enemy58_InitHidden` | Sets up variant 1: not drawn, with no shadow |
| `Enemy58_InitShown` | Sets up variant 2: drawn, with no shadow |
| `Enemy58_RunIntactAction` | Action 1: the object is whole |
| `Enemy58_ShowIntactModel` | Variant 1 while whole: shows the room's "whole" model and hides the "broken" one |
| `Enemy58_TakeHit` | Answers a hit: only a weapon with flag 0x10 in its row of the weapon table (gWeapons; 63 rows) destroys the object |
| `Enemy58_RunDestroyAction` | Action 2: the object is being destroyed |
| `Enemy58_DestroyStep` | Variant 0 being destroyed: an effect and a sound, then on to action 3 (destroyed) |
| `Enemy58_RunDestroyedAction` | Action 3: the object is destroyed |
| `Enemy58_RestoreStep` | Variant 0 once destroyed: waits, then comes back whole |
| `Enemy58_ShowBrokenModel` | Variant 1 once destroyed: shows the room's "broken" model and hides the "whole" one |
| `Enemy58_HideDestroyed` | Variant 2 once destroyed: not drawn, with no health |
| `Enemy58_DoNothing` | Does nothing: for the variants that have nothing to do in an action |

### [enemy58_break_with_light_f2.c](enemy58_break_with_light_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Enemy58_BreakWithLightB` | Breaks with a flash: the burst and the light, the shots that go off, its event flag, and a wait before it is gone |

### [enemy58_break_with_light_b.c](enemy58_break_with_light_b.c)

| Function | What it does |
|---|---|
| `Enemy58_BreakWithLightAndVanish` | Variant 2 being destroyed: a burst, a flash of light and a sound; then it is gone |

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [type_58_run_actions_f2.c](type_58_run_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Enemy58_RunBreakAction` | Breaks: runs the function of its variant, and cannot be hit any more |
| `Enemy58_RunBrokenAction` | Is broken: runs the function of its variant, and cannot be hit |
| `Enemy58_HideOnceBroken` | Once: hides it and takes its health |

### [type_58_variant_one_f1.c](type_58_variant_one_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy58_Init` | Action 0: sets the object up |
| `Enemy58_BreakWithLight` | Variant 1 being destroyed: a burst, a flash of light and a sound; the room's "broken" model takes the place of the "whole" one |

Made by `tools/signs.py`.
