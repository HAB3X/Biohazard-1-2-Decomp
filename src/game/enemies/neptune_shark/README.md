# Neptune shark

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **neptune shark**

**This folder:** The mutant shark Neptune (enemy type 26): its shadow and the shapes a hit is tested against.

## How it works

- **In the game:** the mutant shark Neptune waits hidden in the water, looks for a player beside the pool, then lunges, bites and swims (File 1 only).
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. It is kept at the water's surface; `neptune_shark_trigger_box_f1.c` holds the box it watches beside the pool.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [hit_shapes_f1.c](hit_shapes_f1.c)

**File 1 only.**

### [neptune_shark.c](neptune_shark.c)

| Function | What it does |
|---|---|
| `Neptune_WaitForPlayerStep` | Waiting, step 0: the shark stays out of sight until a player walks into its trigger box, then leaps |

### [neptune_shark_f1.c](neptune_shark_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_Init` | Action 0: sets the shark up |
| `Neptune_LungeAndBite` | Attack, steps 1 and 2: the swimming shark dives, comes up beside its target, lunges and bites |
| `Neptune_SwimAndSpotTarget` | Chase, step 1: the shark swims at a player who is in the water |
| `Neptune_SwimRoute` | Action 1, steps 1 to 3: the shark swims its route round the pool |

### [neptune_shark_actions_f1.c](neptune_shark_actions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_Update` | Runs the shark for one frame |
| `Neptune_Move` | Action 1: move |
| `Neptune_Attack` | Action 2: attack |
| `Neptune_LeapStep` | Attack, step 0: the leap of the hidden shark |
| `Neptune_RunChaseAction` | Action 5: chase |
| `Neptune_Hurt` | Action 3: hurt |
| `Neptune_ResetForNextAttack` | Gets the shark ready for its next attack |

### [neptune_shark_hit_f1.c](neptune_shark_hit_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_PickStartPosition` | Puts the hidden shark where its leap starts |
| `Neptune_Flinch` | Action 3, steps 0 to 2: the shark flinches from a hit |
| `Neptune_StartIdleAction` | Puts the shark in action 1 (move): step 0 (wait hidden) for kind 0, step 1 (swim the route) for the other kind |
| `Neptune_StartIdleOrAttackAction` | Kind 0 (the shark that waits out of sight) goes back to waiting hidden (action 1, step 0); kind 1 (the one that swims a route) attacks (action 2, step 1: lunge ... |
| `Neptune_TakeHit` | Answers a hit on the shark |
| `Neptune_SendActionOnline` | (Online) tells the other players' machines what the shark is doing, when an action asked for that |
| `Neptune_DieAndFloat` | Action 4: the shark dies and floats |

### [neptune_shark_pick_target_f1.c](neptune_shark_pick_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_TargetPlayerInAction21` | Looks for a player in motion kinds 21 to 24 (probably: in the water; the "21" in the name is the first of them) and makes the first one found the shark's target |

### [neptune_shark_start_motions_f1.c](neptune_shark_start_motions_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_StartMotion` | Starts one of the shark's animations at a chosen frame, on the animation layers not marked to start over; then marks every layer to start over |

### [neptune_shark_trigger_box_f1.c](neptune_shark_trigger_box_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Neptune_FindPlayerInTriggerBox` | Looks for a player standing in the shark's trigger box: the strip beside the pool (x 1000 to 1200, z 5700 to 7800) |
| `Neptune_ForceDepth` | Keeps the shark at the water's surface (height -1280) on every frame where no action took charge of its height |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

Made by `tools/signs.py`.
