# Regis licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **regis licker**

**This folder:** The Regis Licker (enemy type 20): what a hit does to it, and its tongue slash aimed up or down at its target.

## How it works

- **In the game:** a boss licker that hangs in one place, lashes with its tongue in a three-slash attack, and can catch a character and pull them in.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its tongue slash is aimed up or down at the target (`hit_and_aim.c`); it goes down one of two ways when it dies.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_and_aim.c](hit_and_aim.c)

| Function | What it does |
|---|---|
| `RegisLicker_TakeHit` | Answers a hit on the Regis Licker |
| `RegisLicker_AimTongueSlash` | Aims the Regis Licker's tongue slash at its target, up or down |

### [regis_licker.c](regis_licker.c)

| Function | What it does |
|---|---|
| `RegisLicker_RunIdleAction` | Action 1: idle |
| `RegisLicker_IdleStep` | Idle, step 0: the Regis Licker rests |
| `RegisLicker_WaitInvulnerableStep` | Idle, step 2: the Regis Licker waits out its start delay |
| `RegisLicker_RunAttackAction` | Action 2: attacking |
| `RegisLicker_PitchedAttackStep` | Attack, step 0: the tongue slash, aimed up or down at the target |
| `RegisLicker_RunHurtAction` | Action 3: hurt |
| `RegisLicker_Flinch` | Hurt, step 0: the Regis Licker flinches, with one of three animations (11 to 13, 0xB to 0xD, picked when the step started); when the animation ends it goes on ... |
| `RegisLicker_RunDownAction` | Action 4: down |

### [regis_licker_actions.c](regis_licker_actions.c)

| Function | What it does |
|---|---|
| `RegisLicker_SetAction` | Starts an action and step from their beginning |
| `RegisLicker_StartMotion` | Plays one of the Regis Licker's animations: starts it if it is not the one playing, otherwise moves it on by one frame |
| `RegisLicker_SetStepTimers` | Sets what a new step starts with: a wait of one second when the licker goes from the aimed slash back to idling, and one of three variants at random for the ... |
| `RegisLicker_AfterHitStep` | Sends the Regis Licker on after a hit: with no health left it starts to die (action 4, step 0); otherwise it chooses its next action |
| `RegisLicker_StartFirstMotion` | Starts the first animation of a Regis Licker that has just been set up: lying dead (0x11) if it starts dead (action 4), else its resting animation (0) |
| `RegisLicker_TripleSlash` | Attack, step 3: three slashes in a row |

### [regis_licker_actions_f2.c](regis_licker_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_CollapseStep` | Down, step 0: the Regis Licker collapses |
| `RegisLicker_StartMotion` | Plays one of the Regis Licker's animations: starts it if it is not the one playing, otherwise moves it on by one frame |
| `RegisLicker_StartFirstMotion` | Starts the first animation of a Regis Licker that has just been set up: lying dead (0x11) if it starts dead (action 4), else its resting animation (0) |

### [regis_licker_anchor_task.c](regis_licker_anchor_task.c)

| Function | What it does |
|---|---|
| `IdU32` | Returns the number it is given |
| `Task_CopyTargetAnchor` | Keeps a caught victim fixed to the Regis Licker's tongue while the holding animations play |

### [regis_licker_choose_next_action.c](regis_licker_choose_next_action.c)

| Function | What it does |
|---|---|
| `RegisLicker_ChooseNextAction` | Chooses the Regis Licker's next action and step |

### [regis_licker_flinch_f2.c](regis_licker_flinch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_FlinchSecondStep` | Hurt, step 1: the Regis Licker recoils (animation 0xE); when the animation ends it goes on by its health (RegisLicker_AfterHitStep) |
| `RegisLicker_FlinchThirdStep` | Hurt, step 2: the Regis Licker recoils harder (animation 0xF); when the animation ends it goes on by its health |
| `RegisLicker_ChooseAttackOrMove` | Sends the Regis Licker on after a hit: to the three slashes (action 2, step 3) when its timer0 is running, else to idling (action 1, step 0) with the step's ... |

### [regis_licker_init_f1.c](regis_licker_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_Init` | Action 0: sets a Regis Licker up |

### [regis_licker_init_f2.c](regis_licker_init_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_InitF2` | Action 0: sets a Regis Licker up |

### [regis_licker_pull_held_victim_f1.c](regis_licker_pull_held_victim_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_TongueSnare` | Action 2, step 1: the Regis Licker shoots its tongue at its target |
| `RegisLicker_PullHeldVictim` | Action 2, step 2: the Regis Licker holds a caught victim and pulls them in |

### [regis_licker_related_actor_motion_f1.c](regis_licker_related_actor_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `RegisLicker_RecoilA` | Hurt, step 1: the Regis Licker recoils (animation 0xE); when the animation ends it goes on by its health (RegisLicker_AfterHitStep) |
| `RegisLicker_RecoilB` | Hurt, step 2: the Regis Licker recoils harder (animation 0xF); when the animation ends it goes on by its health |
| `RegisLicker_ResumeAfterHit` | Sends the Regis Licker on after a hit: to the three slashes (action 2, step 3) when its timer0 is running, else to idling (action 1, step 0) with the step's ... |

### [regis_licker_snare.c](regis_licker_snare.c)

| Function | What it does |
|---|---|
| `RegisLicker_TryCloseSnare` | Lets the Regis Licker shoot its tongue at a target that is close below it |

### [regis_licker_tongue_snare_f2.c](regis_licker_tongue_snare_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `RegisLicker_TongueSnareF2` | Action 2, step 1: the Regis Licker shoots its tongue at its target |
| `RegisLicker_PullHeldVictimF2` | Action 2, step 2: the Regis Licker holds a caught victim and pulls them in |

### [regis_licker_turn_and_motion.c](regis_licker_turn_and_motion.c)

| Function | What it does |
|---|---|
| `RegisLicker_TurnToFaceTargetStep` | Idle, step 1: the Regis Licker turns to face its target |
| `RegisLicker_TickBlendedMotion` | Plays one frame of an animation that runs on two layers at once and mixes them, so you see a slash between two of its stored slashes |
| `RegisLicker_TryCloseSnare` | Lets the Regis Licker shoot its tongue at a target that is close below it: you see it snatch at a character who comes within 100 game units under it, whatever ... |

### [regis_licker_update.c](regis_licker_update.c)

| Function | What it does |
|---|---|
| `MaskedBits` | Returns the yes/no marks of "set" that are also in "mask": RegisLicker_CollapseStep uses it to test a story event flag |
| `RegisLicker_CollapseStep` | Down, step 0: the Regis Licker collapses |
| `RegisLicker_Update` | Runs the Regis Licker for one frame |
| `RegisLicker_FallToFloorStep` | Down, step 0 (the other way of dying): the Regis Licker falls from where it hangs |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
