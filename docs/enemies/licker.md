# The licker

The licker is enemy type 0 (Capcom's e00, `ENEMY_LICKER`; see [VALUES.md](../VALUES.md)), in both
games. Its code is in `src/game/enemies/licker/`. It can cling to floors, walls and ceilings, and much of its moving
about is changing from one surface to another. The regis licker (type 20) has its own code.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2 has the same six actions.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (Licker_Init)
    a5 : 5 hidden (Licker_RunHiddenAction)
    a1 : 1 moving (Licker_RunMovingAction)
    a2 : 2 attacking (Licker_RunAttackAction)
    a3 : 3 hurt (Licker_RunHurtAction)
    a4 : 4 down or dead (Licker_RunDownAction)
    [*] --> a0
    any --> a1 : Licker_PickIdleStep, Licker_PickResponseAction
    any --> a2 : Licker_ChooseCloseAttack
    any --> a3 : a hit, Licker_TakeHit
    a2 --> a1 : Licker_PounceStep, Licker_HoldTargetStep, step 0xD
    a2 --> a3 : Licker_HoldTargetStep, step 4
    a3 --> a1 : Licker_AfterHitStep, step 0xD
    a3 --> a4 : Licker_RecoilFallStep, Licker_AfterHitStep
    a4 --> a5 : Licker_FadeOutStep, step 1
    a5 --> a1 : Licker_DropInStep, Licker_WalkInStep
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

`Licker_Init` (action 0) has no C yet, so the picture cannot show where it sends the licker
first.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It waits out of sight | 5, step 0 | `Licker_WaitToComeOutStep` | It waits in its idle motion until its enemy set is released, then starts idling. |
| It comes in | 5, step 2 or 3 | `Licker_DropInStep, Licker_WalkInStep` | It drops in or walks in, then starts moving about (action 1). |
| It wanders | 1, step 0 | `Licker_IdleStep` | It idles; `Licker_PickIdleStep` picks one of four idle steps (0 to 3) at random. |
| It notices you | 1, step 4 | `Licker_TurnToFaceTargetStep` | It turns to face its target; `Licker_ReactToTarget` picks its next move toward you. |
| It chases you | 1, step 5 or 6 | `Licker_ChaseWithMotion6, Licker_ChaseWithMotion7` | It chases you while its wait runs, steering away from walls. |
| It attacks | 2, steps 0 to 3 | `Licker_ChooseCloseAttack` | It strikes, reaches for you, pounces or holds you; the step is picked from its surface (floor, wall, ceiling), its bearing and the height between you. |
| It is hurt | 3, steps 0 to 5 | `Licker_TakeHit` | It flinches, reels back or is knocked off its wall or ceiling. |
| It goes down | 4, step 0 | `Licker_FallDownStep` | It falls to the floor. |
| It gets up | 4, step 1 or 5 | `Licker_ReviveA, Licker_ReviveB` | It gets up and picks its next action. |
| It fades out | 4, step 8 | `Licker_FadeOutStep` | It goes to action 5 (hidden), step 1 (`Licker_ReturnFromHidingStep`). |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gLickerActions` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerActions` in `src/game/enemies/licker/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_Init` | `func_005F8440` | no C yet |
| 1 (0x1) | `Licker_RunMovingAction` | same | Action 1, moving: what the licker does each frame while it is not attacking, hurt, down or hidden. |
| 2 (0x2) | `Licker_RunAttackAction` | same | Action 2 (attacking): shows the licker at full colour on its first frame and runs the step in act[1]. |
| 3 (0x3) | `Licker_RunHurtAction` | same | Action 3 (hurt): marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step in act[1]. |
| 4 (0x4) | `Licker_RunDownAction` | same | Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor, then runs the step in act[1]. |
| 5 (0x5) | `Licker_RunHiddenAction` | same | Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour, then runs the step in act[1]. |

### The steps of action 1

Source: File 1: `gLickerMoveSteps` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerMoveSteps` in `src/game/enemies/licker/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_IdleStep` | same | Action 1, step 0. |
| 1 (0x1) | `Licker_WalkRouteStep` | same | Action 1, step 1. |
| 2 (0x2) | `Licker_LookAroundStep` | same | Action 1, step 2. |
| 3 (0x3) | `tick_spin_in_place` | same | Action 1, step 3. |
| 4 (0x4) | `Licker_TurnToFaceTargetStep` | same | Action 1, step 4. |
| 5 (0x5) | `Licker_ChaseWithMotion6` | `Licker_ChaseWalkStep` | File 1: Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next action. File 2: Action 1, step 5. |
| 6 (0x6) | `Licker_ChaseWithMotion7` | `Licker_ChaseRunStep` | File 1: Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next action. File 2: Action 1, step 6. |
| 7 (0x7) | `Licker_SideStepTurnStep` | same | Step 7 of the Licker's "moving about" action (action 1): it side-steps while turning to face its target. |
| 8 (0x8) | `Licker_IdleThenChooseStep` | same | Action 1, step 8. |
| 9 (0x9) | `Licker_SideStepOppositeStep` | `Licker_SideStepTurnRepeatStep` | File 1: Action 1, step 9. File 2: Action 1, step 9. |
| 10 (0xA) | `Licker_TurnAwayStep` | `Licker_CrouchWaitStep` | File 1: Action 1, step 10. File 2: Action 1, step 13 (File 2: step 10). |
| 11 (0xB) | `Licker_BackAwayStep` | `Licker_JumpDownStep` | File 1: Action 1, step 11: the licker backs away from its target, keeping its back to it, until timer1 runs out, then picks its next move. File 2: Action 1, step 14 (File 2: step 11). |
| 12 (0xC) | `Licker_SideStepTurnRepeatStep` | `Licker_ChangeSurfaceStep` | File 1: Action 1, step 9. File 2: Action 1, step 15 (File 2: step 12). |
| 13 (0xD) | `Licker_CrouchWaitStep` | `Licker_TurnToSurface` | Action 1, step 13 (File 2: step 10). (File 2: no description yet) |
| 14 (0xE) | `Licker_JumpDownStep` | `Licker_WalkOntoCeilingStep` | File 1: Action 1, step 14 (File 2: step 11). File 2: Action 1, step 17: the licker walks (motion 7) until it clings to the ceiling (posture 2), then picks an idle step. |
| 15 (0xF) | `Licker_ChangeSurfaceStep` | `Licker_GlideToSavedPointStep` | File 1: Action 1, step 15 (File 2: step 12). File 2: Action 1, step 15. |
| 16 (0x10) | `Licker_TurnToSurface` | nil (no row) | no description yet |
| 17 (0x11) | `Licker_WalkOntoCeilingStep` | nil (no row) | Action 1, step 17: the licker walks (motion 7) until it clings to the ceiling (posture 2), then picks an idle step. |
| 18 (0x12) | `Licker_WalkToGoalStep` | nil (no row) | Action 1, step 18. |
| 19 (0x13) | `Licker_RestWhileFlagStep` | nil (no row) | Action 1, step 19. |
| 20 (0x14) | `Licker_ReachForGoalStep` | nil (no row) | Action 1, step 20. |
| 21 (0x15) | `Licker_GlideToSentPose` | nil (no row) | Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200 away), then takes over the action and timers sent with it. |

### The steps of action 2

Source: File 1: `gLickerAttackSteps` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerAttackSteps` in `src/game/enemies/licker/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_MeleeAttackStep` | same | Action 2, step 0. |
| 1 (0x1) | `Licker_ReachForTargetStep` | same | Action 2, step 1. |
| 2 (0x2) | `Licker_PounceStep` | same | Action 2, step 2. |
| 3 (0x3) | `Licker_HoldTargetStep` | `func_005FA7B0` | Action 2, step 3. (File 2: no C yet) |

### The steps of action 3

Source: File 1: `gLickerHurtSteps` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerHurtSteps` in `src/game/enemies/licker/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_Flinch` | same | Action 3, step 0. |
| 1 (0x1) | `Licker_RecoilStep` | same | Action 3, step 1: the licker reels back from a hit (motion 0x22). |
| 2 (0x2) | `Licker_RecoilFallStep` | same | Action 3, step 2: the licker reels back and falls (motion 0x23). |
| 3 (0x3) | `Licker_KnockedOffSurfaceStep` | same | Action 3, step 3. |
| 4 (0x4) | `Licker_FallFromSurfaceStep` | same | Action 3, step 4. |
| 5 (0x5) | `Licker_RecoilAndFall` | same | no description yet |

### The steps of action 4

Source: File 1: `gLickerDownSteps` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerDownSteps` in `src/game/enemies/licker/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_FallDownStep` | same | Action 4, step 0. |
| 1 (0x1) | `Licker_ReviveA` | `Licker_ReviveStep` | File 1: Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends. File 2: Action 4, step 1. |
| 2 (0x2) | `Licker_CollapseA` | `func_005FB5D0` | Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends. (File 2: no C yet) |
| 3 (0x3) | `Licker_LieStep` | same | Action 4, step 3: the licker lies on the floor (motion 0x2C). |
| 4 (0x4) | `Licker_LieDownStep` | same | Action 4, step 4: the licker settles on the floor (motion 0x2D). |
| 5 (0x5) | `Licker_ReviveB` | `Licker_ReviveOtherSideStep` | File 1: Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends. File 2: Action 4, step 5. |
| 6 (0x6) | `Licker_CollapseB` | `func_005FBA20` | Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends. (File 2: no C yet) |
| 7 (0x7) | `Licker_LieOtherSideStep` | same | Action 4, step 7: as Licker_LieStep, lying on its other side (motion 0x30); it gets up by step 5. |
| 8 (0x8) | `Licker_FadeOutStep` | same | Action 4, step 8. |

### The steps of action 5

Source: File 1: `gLickerHiddenSteps` in `src/game/enemies/licker/step_tables_f1.c`; File 2: `gLickerHiddenSteps` in `src/game/enemies/licker/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Licker_WaitToComeOutStep` | `Licker_HiddenStepEmpty` | File 1: Waits in its idle motion until its set record is released (gEnemySetsReleased), then, on the console that owns the room, tells the others and starts idling. File 2: Action 5, step 0 (File 2): does nothing. |
| 1 (0x1) | `Licker_ReturnFromHidingStep` | `Licker_HiddenStepEmptyOne` | File 1: Action 5, step 1. File 2: Action 5, step 1 (File 2): does nothing. |
| 2 (0x2) | `Licker_DropInStep` | `Licker_HiddenStepEmptyTwo` | File 1: Action 5, step 2. File 2: Action 5, step 2 (File 2): does nothing. |
| 3 (0x3) | `Licker_WalkInStep` | `Licker_HiddenStepEmptyThree` | File 1: Action 5, step 3. File 2: Action 5, step 3 (File 2): does nothing. |
| 4 (0x4) | `Licker_HiddenSignalStep` | same | Action 5, step 4. |
| 5 (0x5) | `Licker_HideStep` | same | Action 5, step 5: the licker is hidden and out of play: not drawn, not hit, not stopped by walls, not put on the floor, and its animation does not move it. |

## Still to find out

- `Licker_Init` (action 0) has no C yet in File 1, and `func_005F8440` (its File 2 twin) none either.
- `Licker_SideStepTurnRepeatStep` says "Action 1, step 9": that is its row in File 2's table; in File 1 it is step 12.
- Many step comments are only "Action N, step M." and do not say what the player sees yet.
