# Severed arms

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **severed arms**

**This folder:** The pair of severed arms (enemy type 59): how they grab a player, let go, and where a hit on them lands.

## How it works

- **In the game:** a pair of severed arms that wait out of sight, reach out when a player comes near, and grab and hold whoever they touch.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Each step starts with a wait; File 1 and File 2 keep their own grab (`severed_arms_f1.c`, `_f2.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [finish_actor_6edec0_interaction_f1.c](finish_actor_6edec0_interaction_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SeveredArms_FinishGrab` | The last pieces of the grab: the arms play their letting-go animation to its end, then draw back (action 3) |

### [hit_shapes.c](hit_shapes.c)

### [severed_arms.c](severed_arms.c)

| Function | What it does |
|---|---|
| `SeveredArms_HiddenIdleStep` | Waiting, step 0: the arms stay out of sight and listen for a player |
| `SeveredArms_StartIdlePhase` | Piece 0 of waiting: start one of the three idle animations at random, and set one second (30 frames, counted once a frame at 30 a second, with no gFrameStep) ... |
| `SeveredArms_IdleUntilNear` | Piece 1 of waiting: the arms make a sound now and then, and attack when a player comes within 500 (the game's units of distance) |
| `SeveredArms_HiddenWaitStep` | Waiting, step 1 (after an attack): out of sight again, for a set time before the arms may attack again |
| `SeveredArms_StartWaitPhase` | Piece 0 of the wait after an attack: nothing to set up; on to piece 1 |
| `SeveredArms_WaitUntilNear` | Piece 1 of the wait after an attack: runs every frame of the wait |
| `SeveredArms_RunAttackAction` | Action 2: attack |
| `SeveredArms_ReachOutStep` | Attack, step 0: the arms reach out |
| `SeveredArms_AppearPhase` | Piece 0 of reaching out: the arms come into view, with their bursting-out animation (9) |
| `SeveredArms_SettlePhase` | Piece 1 of reaching out: runs every frame until the bursting-out animation ends; then the arms start waving (one of three animations, at random) and can now ... |
| `SeveredArms_StartGrabWait` | Piece 0 of the grab: allow one second for the victim to answer, and stop the arms touching anyone else |
| `SeveredArms_PlayHoldEntry` | Piece 2 of the grab: the arms play their taking-hold animation |
| `SeveredArms_HoldVictim` | Piece 3 of the grab: the arms hold their victim |
| `SeveredArms_Hurt` | Action 3: hurt |
| `SeveredArms_HurtStep` | Hurt, step 0: the arms flinch and draw back out of sight |
| `SeveredArms_RunDeadAction` | Action 4: dead |
| `SeveredArms_HideStep` | Dead, step 0: the arms are not drawn and nothing can hit them |
| `SeveredArms_RunPutAwayAction` | Action 5: put away (the arms belong to another room, or the room's script holds them back) |
| `SeveredArms_PutAwayStep` | Put away, step 0: hides the arms, then sends them to waiting (action 1) |
| `SeveredArms_RunWaitAction` | Action 1: wait |
| `SeveredArms_ReachUntilTouch` | Piece 2 of reaching out: the arms wave until they touch someone, then grab them |

### [severed_arms_f1.c](severed_arms_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `SeveredArms_GrabStep` | Attack, step 1: the grab |
| `SeveredArms_WaitForHold` | Piece 1 of the grab: wait for the victim to go into its "being held" state |
| `SeveredArms_UnusedStepRead` | Does nothing in the game: it only reads the arms' piece number |
| `SeveredArms_SetStepTimers` | Sets the wait a new step starts with |

### [severed_arms_f2.c](severed_arms_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_HoldStep` | Attack, step 1: the grab |
| `SeveredArms_WaitForHoldStep` | Piece 1 of the grab: wait for the victim to go into its "being held" state |
| `SeveredArms_UnusedStepRead` | Does nothing in the game: it only reads the arms' piece number |
| `SeveredArms_SetStepTimers` | Sets the wait a new step starts with |
| `SeveredArms_StartHurtAction` | After a hit: puts the arms in action 3 (hurt), step 0 |

### [severed_arms_let_go_f2.c](severed_arms_let_go_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SeveredArms_LetGoStep` | The last pieces of the grab: the arms play their letting-go animation to its end, then draw back (action 3) and clear enemy flag 0x2000 |
| `SeveredArms_StartAction` | Starts an action and step from their beginning |

### [severed_arms_set_motion.c](severed_arms_set_motion.c)

| Function | What it does |
|---|---|
| `SeveredArms_SetMotion` | Plays one of the arms' animations: starts it if it is not the one playing, otherwise moves it on by one frame |

### [severed_arms_start_action.c](severed_arms_start_action.c)

| Function | What it does |
|---|---|
| `SeveredArms_StartAction` | Starts an action and step from their beginning |
| `SeveredArms_StartDeadAction` | Puts the arms in action 4 (dead), step 0, from its first piece |
| `SeveredArms_StartHurtAction` | After a hit: puts the arms in action 3 (hurt) |

### [severed_arms_take_hit.c](severed_arms_take_hit.c)

| Function | What it does |
|---|---|
| `SeveredArms_TakeHit` | Answers a hit on the arms |

### [severed_arms_update.c](severed_arms_update.c)

| Function | What it does |
|---|---|
| `SeveredArms_Update` | Runs the arms for one frame |
| `SeveredArms_Init` | Action 0: sets the arms up when their room is entered |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [update.c](update.c)

Made by `tools/signs.py`.
