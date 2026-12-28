# Gamma hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **gamma hunter**

**This folder:** The gamma hunter (enemy type 23): walking its route and going in and out of the water.

## How it works

- **In the game:** the gamma hunter walks its route, goes in and out of the water, swipes and grabs.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its two grab attacks are action 2, steps 3 and 5 (`grab_attack_steps.c`). File 2 keeps only the water-edge check of the route helpers.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/hunters.md](../../../../docs/enemies/hunters.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions.c](actions.c)

| Function | What it does |
|---|---|
| `GammaHunter_CheckWaterEdge` | While the gamma hunter walks or chases along its route and touches a wall, checks whether the route crosses the water's edge and, if so, starts its leap into ... |
| `GammaHunter_UpdateWaterFloor` | Keeps the gamma hunter's height and its water state up to date: finds the floor under it and the water's surface above it, and when it stands in water it ... |
| `GammaHunter_AlignToFloor` | Tilts the gamma hunter's body to match the slope of the floor while it is hurt or down (actions 3 and 4) on land, so it lies along a slope instead of floating ... |
| `GammaHunter_GrabSwallowFront` | Action 2, step 4: the gamma hunter holds the player it grabbed in front of it and swallows them |
| `GammaHunter_GrabSwallowJump` | Action 2, step 6: the gamma hunter holds the player it caught with its grab from the water (action 2, step 5) and swallows them, as in step 4 but with the ... |
| `GammaHunter_StepSwallowPull` | Action 2, step 2: after its lunge from the water caught a player, the gamma hunter drags the player into the water |
| `GammaHunter_TakeHit` | Works out what a hit does to the gamma hunter: who hit it, from which side, the hit effect and sound, the damage, and which hurt or down step it goes to |
| `GammaHunter_TakeHitF2` | File 2's gamma hunter takes a hit: as in File 1, with one way out for a knock and a reaction timer by where it was hit and how it lies |

### [gamma_hunter.c](gamma_hunter.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleStep` | Action 1, step 3: the gamma hunter stands still (treading water when it swims) for one play of its idle motion, then chooses its next action toward its target |
| `GammaHunter_Attack` | Action 2, attacking: runs the attack step the gamma hunter is in, from the table jtbl_006D6280 (its list of attack steps; the step list is at the top of this ... |
| `GammaHunter_LeapAttackStep` | Action 2, step 0: the gamma hunter turns to face its target and leaps up at it in one attack motion (0xF), with its attack sound (0x4D in File 1, 0x4E in File ... |
| `GammaHunter_LungeFromWaterStep` | Action 2, step 1: the gamma hunter lunges out of the water at a player on the bank |
| `GammaHunter_StepSwallowPull` | Action 2, step 2: after its lunge from the water caught a player, the gamma hunter drags the player into the water |
| `GammaHunter_SwipeStep` | Action 2, step 7: the gamma hunter swipes at the target close in front of it (motion 0x10) with its swipe sound (0x6A), then idles (action 1, step 3) |
| `GammaHunter_Hurt` | Action 3, being hurt: marks its enemy set as hurt this frame and runs the hurt step it is in, from the table jtbl_006D62A0 (0 Flinch, 1 FlinchBySide, 2 ... |
| `GammaHunter_Flinch` | Action 3, step 0: the gamma hunter flinches with one of two motions picked at random (0x1D or 0x1E on land, 0x1F or 0x20 in water), then chooses its next action |
| `GammaHunter_Down` | Action 4, down: runs the step the knocked-down gamma hunter is in, from the table jtbl_006D62B0 (the step list is at the top of this file) |
| `GammaHunter_LieDownStep` | Action 4, step 0: the gamma hunter lies on the ground (motion 0x2C) until its wait ends, then gets up (action 4, step 1) |
| `GammaHunter_FlinchBySide` | Action 3, step 1: the gamma hunter flinches with one of four motions, by whether it swims and by the side the hit came from (hitWhere 0 in front, 1 behind): ... |
| `GammaHunter_RollVariant` | Picks at random (a coin toss: random_number(1) & 1) which of its two motion variants a step will use, in action 1 steps 0, 2, 6 and 7, and action 3 step 0 |
| `GammaHunter_SetStepTimers` | Sets the wait a step starts with, then rolls its motion variant (GammaHunter_RollVariant) |

### [gamma_hunter_f1.c](gamma_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: the gamma hunter turns on the spot to the side picked at random (act[3]), until its wait ends (then it moves about again) or it spots a ... |

### [gamma_hunter_f2.c](gamma_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpLastStep` | Action 4, step 7: the gamma hunter gets up with the last of its three get-up motions (0x34) |
| `GammaHunter_StartMoving` | Starts action 1 (moving about) at step 0, a pause, or step 1, walking its route |
| `GammaHunter_RollVariant` | Picks at random (a coin toss: random_number(1) & 1) which of its two motion variants a step will use, in action 1 steps 0, 2 and 6, and action 3 step 0 |

### [gamma_hunter_choose_action.c](gamma_hunter_choose_action.c)

| Function | What it does |
|---|---|
| `GammaHunter_ChooseAction` | Picks the gamma hunter's next action toward its target |
| `GammaHunter_StartAction` | Starts the given action at the given step, from its first piece, and sets that step's timers; online, it tells the other players' machines |
| `GammaHunter_PlayMotion` | Starts one of the gamma hunter's motions (its animations), blended from the one before: the old motion fades into the new over a number of animation frames (a ... |
| `GammaHunter_StartMoving` | Starts action 1 (moving about): at step 0, a pause; or, when it was already pausing, at step 1, walking its route, with a chance of 7 in 10 in water (3 in 10 ... |

### [gamma_hunter_down_steps_f1.c](gamma_hunter_down_steps_f1.c)

**File 1 only.**

### [gamma_hunter_get_up_f1.c](gamma_hunter_get_up_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_GetUpTurnedStep` | Action 4, step 1: the gamma hunter gets up with its first get-up motion (0x2E), first turned half round when it lay in its first lying motion (0x2C) |
| `GammaHunter_CollapseStep` | Action 4, step 2: the gamma hunter collapses dead (motion 0x2D, health 0), first turned half round when it fell in motion 0x25 or 0x2A so it lies the way it ... |
| `GammaHunter_LieDownAgainStep` | Action 4, step 3: the gamma hunter lies in its second lying motion (0x2F) until its wait ends, then gets up (action 4, step 4) |
| `GammaHunter_GetUpStep` | Action 4, step 4: the gamma hunter gets up with its second get-up motion (0x31) |
| `GammaHunter_LieDownLastStep` | Action 4, step 6: the gamma hunter lies in its third lying motion (0x32), first turned half round when it fell in motion 0x28, until its wait ends, then gets ... |
| `GammaHunter_GetUpLastStep` | Action 4, step 7: the gamma hunter gets up with the last of its three get-up motions (0x34) |

### [gamma_hunter_get_up_f2.c](gamma_hunter_get_up_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_LieDownAgainStep` | Action 4, step 3: the gamma hunter lies in its second lying motion (0x2F) until its wait ends, then gets up (action 4, step 4) |
| `GammaHunter_GetUpStep` | Action 4, step 4: the gamma hunter gets up with its second get-up motion (0x31) |
| `GammaHunter_GetUpTurnedStep` | Action 4, step 1: the gamma hunter gets up with its first get-up motion (0x2E), first turned half round when it lay in its first lying motion (0x2C) |
| `GammaHunter_LieDownLastStep` | Action 4, step 6: the gamma hunter lies in its third lying motion (0x32), first turned half round when it fell in motion 0x28, until its wait ends, then gets ... |

### [gamma_hunter_knockback_fly.c](gamma_hunter_knockback_fly.c)

| Function | What it does |
|---|---|
| `GammaHunter_KnockbackFlyStep` | Action 3, step 3: the gamma hunter is thrown back by a hard hit |

### [gamma_hunter_move_f2.c](gamma_hunter_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player (sight range, view, a near range in unkBD0 where it senses players outside ... |
| `GammaHunter_TurnInPlaceStep` | Action 1, step 2: the gamma hunter turns on the spot to the side picked at random (act[3]), until its wait ends (then it moves about again) or it spots a ... |

### [gamma_hunter_resume_and_turn.c](gamma_hunter_resume_and_turn.c)

| Function | What it does |
|---|---|
| `GammaHunter_RestartMotion` | Starts again the motion the gamma hunter should be playing for its action and step, and marks every animation layer to start over: in action 4 a lying motion ... |
| `GammaHunter_SideStepTurnStep` | Action 1, step 5: the gamma hunter turns toward a close target that is well to its side, with a side-step motion (9 / 0xA in water, 7 / 8 on land, by the side ... |
| `GammaHunter_LeapStep` | Action 1, steps 6 and 7 (File 2 has only step 6): the gamma hunter leaps into or out of the water |

### [gamma_hunter_start_and_grab_f2.c](gamma_hunter_start_and_grab_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_StartF2` | Sets up a gamma hunter: its shapes, its marks, and its first step, or its death when its set was dead |
| `GammaHunter_GrabSwallowFront` | Runs the 5-step standing grab-and-swallow sequence in motions 0x14 to 0x17 |
| `GammaHunter_GrabSwallowJump` | Runs the 5-step leaping grab-and-swallow sequence in motions 0x19 to 0x1C. Runs as entry 6 of the table that GammaHunter_Attack reads |

### [gamma_hunter_steps_f1.c](gamma_hunter_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_Move` | Action 1, moving about: updates how interested the gamma hunter is in each player (sight range, view, a near range in unkBD0 where it senses players outside ... |
| `GammaHunter_DieStep` | Action 4, step 5: the gamma hunter dies: its health goes to 0 and it plays its death fall (motion 0x30), then lies dead (action 4, step 3) |
| `GammaHunter_DieInWaterStep` | Action 4, step 8: the gamma hunter dies in the water: as step 5 but with the water death motion (0x33), then lies dead (action 4, step 6) |

### [gamma_hunter_update_f2.c](gamma_hunter_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_UpdateF2` | Updates a gamma hunter for one frame: its target's distance and angle, hits, the water it is in, the step of its action, movement, knockbacks and the message ... |

### [gamma_hunter_water_checks_f2.c](gamma_hunter_water_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_TryLeapByWater` | Starts an attack or a leap when its target is on the other side of the water's edge from it |

### [gamma_hunter_water_lunge_f2.c](gamma_hunter_water_lunge_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GammaHunter_LungeFromWaterStepF2` | Action 2, step 1: the gamma hunter lunges out of the water |

### [grab_attack_steps.c](grab_attack_steps.c)

| Function | What it does |
|---|---|
| `GammaHunter_GrabAttackStep` | Action 2, step 3: the gamma hunter reaches out to grab its target (motion 0x13, with its grab sound 0x68) |
| `GammaHunter_GrabSwallowFront` | Action 2, step 4: the gamma hunter holds the player it grabbed in front of it and swallows them |
| `GammaHunter_GrabAttackOtherStep` | Action 2, step 5: the gamma hunter's grab from the water: the same as step 3 with its other reach (motion 0x18, sound 0x69) |
| `GammaHunter_GrabSwallowJump` | Action 2, step 6: the gamma hunter holds the player it caught with its grab from the water and swallows them, as in step 4 but with the other motions |

### [motion_data.c](motion_data.c)

### [motion_sounds.c](motion_sounds.c)

| Function | What it does |
|---|---|
| `GammaHunter_PlayMotionEvents` | Plays the sounds of the motion the gamma hunter is in as their frames pass: each line below plays one sound when the animation reaches the given animation frame |

### [route_walk.c](route_walk.c)

| Function | What it does |
|---|---|
| `GammaHunter_WalkRoute` | Action 1, step 1: the gamma hunter walks (motion 4) or swims (motion 5) along its route, until its wait ends (then it moves about again), it spots a target ... |

### [select_actor_surface_variant_transition_from_f1.c](select_actor_surface_variant_transition_from_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GammaHunter_TryLeapByWater` | Starts a leap or a lunge when the water's edge lies between the gamma hunter and its target, or now and then on land |

### [shared_actions.c](shared_actions.c)

| Function | What it does |
|---|---|
| `GammaHunter_IdleCycle` | Action 1, step 0: the gamma hunter waits in place |
| `GammaHunter_ChaseTarget` | Action 1, step 4: the gamma hunter chases its target, running (motion 6) or swimming (motion 5), until its wait ends or it is within 120 game units of the ... |
| `GammaHunter_FinishFall` | Action 3, step 2: the gamma hunter falls over after a big hit |
| `GammaHunter_GlideToSavedSpot` | Action 1, step 8 (File 2: step 7): online, when another player's machine sends where this gamma hunter really is, it glides there over 20 frames (two thirds of ... |
| `Gamma_F32Val` | Hands back the number it is given; it does nothing in the game |
| `GammaHunter_ApplyRootMotion` | Moves the gamma hunter as far as its animation moves it this frame (root motion: the move built into each animation), turned to its heading and tilt, and ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
