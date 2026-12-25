# Type 60

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **type 60**

**This folder:** Enemy type 60; which creature it is, is not known yet. It stays unseen, then appears with a light, a burst and a sound.

## How it works

- **In the game:** something that stays unseen and cannot be hit, waits for a time, then appears with a light, a burst and a sound.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its update runs once a frame like every enemy's (`enemy60.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Not worked out yet:** which creature it is.
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [enemy60.c](enemy60.c)

| Function | What it does |
|---|---|
| `Enemy60_Update` | Runs one enemy of type 60 for one frame |
| `Enemy60_Init` | Action 0: sets the enemy up when its room is entered |
| `Enemy60_RunWaitAction` | Action 1 (wait): runs the current step from its list of steps (gEnemy60WaitSteps; step 0 is Enemy60_CountDownStep) |
| `Enemy60_CountDownStep` | Action 1, step 0 (wait): counts the wait down, then starts action 2 (appear), step 0 |
| `Enemy60_RunHiddenAction` | Action 5 (hidden): runs the current step from its list of steps (gEnemy60HiddenSteps; steps 0 and 1 are both Enemy60_HideStep) |
| `Enemy60_HideStep` | Action 5 (hidden), steps 0 and 1: the enemy is not drawn, nothing can hit it and the players' aim skips it |
| `Enemy60_StartAction` | Starts an action at a step, from its first piece |

### [enemy60_steps_f1.c](enemy60_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Enemy60_RunAppearAction` | Action 2 (appear): runs the current step from its list of steps (gEnemy60AppearSteps; step 0 is Enemy60_AppearStep) |
| `Enemy60_AppearStep` | The enemy appears |
| `Enemy60_UnusedActionThree` | Does nothing |
| `Enemy60_UnusedActionFour` | Does nothing |
| `Enemy60_UnusedStepRead` | Looks at how far through its step the enemy is, and does nothing with the answer |
| `Enemy60_SetStepTimers` | Sets how long the enemy waits in the first step of action 1 |

Made by `tools/signs.py`.
