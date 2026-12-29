# The zombie

The zombie is enemy type 1 (Capcom's e01, `ENEMY_ZOMBIE`; see
[VALUES.md](../VALUES.md)), in both games. Its code is in `src/game/enemies/zombie/`. Every zombie also has a **kind**
(the `unk4` field, copied from its enemy set): the kind picks how it moves in action 1 (`gZombieMoveByKind`), for
example an ordinary zombie (kind 0), a scripted one (kind 1) or one that lies in wait (kind 9).

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2 uses the same action numbers.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (Zombie_Init)
    a5 : 5 hidden or waiting (Zombie_RunSpecialStep)
    a1 : 1 moving about (Zombie_Move)
    a2 : 2 grabbing or attacking (Zombie_RunGrab)
    a3 : 3 reacting to a hit (Zombie_MarkSetAndRunStep)
    a4 : 4 down (Zombie_Downed)
    a7 : 7 doors (Zombie_UseDoor)
    a10 : 10 coming back into the room (Zombie_ReenterRoom)
    [*] --> a0
    a0 --> a1 : Zombie_Init
    a0 --> a5 : Zombie_Init
    a0 --> a4 : Zombie_Init
    a5 --> a1 : Zombie_StandThenStart
    a5 --> a2 : Zombie_WaitThenDropIn, step 0xA
    a5 --> a4 : Zombie_WaitForSetThenGetUp, step 0xC
    a5 --> a7 : Zombie_WaitThenEnterByDoor, step 6
    a1 --> a2 : Zombie_ChooseActionByTargetHeight, step 3, 6, 9 or 12
    any --> a3 : a hit, Zombie_ReactToHit, Zombie_EnterHitReaction
    a2 --> a1 : Zombie_GrabC, step 0x1C
    a2 --> a4 : Zombie_StepBackAndDie, step 8
    a3 --> a4 : Zombie_FallFromHit, step 2 or 0xB
    a3 --> a1 : Zombie_ChooseAfterGetUp
    a4 --> a1 : Zombie_GetUpBlend, step 0
    a4 --> a10 : Zombie_RespawnAtRoomPoint
    a10 --> a4 : Zombie_AppearSequence, step 0xC
    a10 --> a7 : Zombie_ReturnToRoomStart, step 6
    a7 --> a1 : Zombie_WaitThenFollowRoute
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

The arrow from action 1 to action 2 runs through the zombie's choosers: when a move ends,
`Zombie_ChooseNextAction` (the chooser of some kinds) calls `Zombie_ChooseActionByTargetHeight`. That function starts a grab
when the target is within 100 or 150 units and the zombie notices it; which step it starts depends on how much higher
or lower the target is.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It appears | 0 | `Zombie_Init` | Nothing yet: the game sets up its gravity, shadow and collision by its variant, then picks its first action. |
| It waits out of sight | 5, for example step 4 | `Zombie_WaitForSetThenGetUp` | A zombie lying still until its enemy set may start; after the set's wait (in seconds) it gets up (action 4, step 0xC). |
| It wanders | 1, step 0 | `Zombie_Idle` | The zombie stands idling. |
| It wanders | 1, step 1 | `Zombie_WalkRoute` | The zombie walks its route. |
| It notices you | 1, step 0, sub-step 2 | `Zombie_WaitThenReact` | It has a target: after a short wait it goes for it. |
| It chases you | 1, step 4 | `Zombie_Chase` | The zombie walks after its target. |
| It attacks | 2, step 3, 6, 9 or 12 | `Zombie_ChooseActionByTargetHeight` | It turns and grabs or swipes at you; File 1's grab holds are steps 0, 1 and 2 (`Zombie_GrabA`, `Zombie_GrabB`, `Zombie_GrabC`). |
| It is hurt | 3, step 2, 3, 6 or 8 | `Zombie_EnterHitReaction` | It flinches or staggers; the step depends on its kind and how hard the hit was (`hitStrength`). |
| It falls | 3, step 2 | `Zombie_FallFromHit` | It plays its recovery motion, then goes down (action 4): step 0xB when it is dead and will come back, else step 2. |
| It gets up | 4, step 0xC | `Zombie_GetUpBlend` | It gets up and goes back to idling (action 1, step 0). |
| It dies | 3, step 2 or 3, then 4, step 0xB | `Zombie_FallFromHit, Zombie_ReactByHitSide` | When `Zombie_IsDeadToRespawn` says it is dead and will come back, it goes down at action 4, step 0xB (`Zombie_RelocateOtherPose`). |
| It comes back | 4, step 10 or 11 | `Zombie_Relocate, Zombie_RelocateOtherPose` | A dead zombie whose enemy set has respawn byte 1 fades out of play and later comes back elsewhere, through action 10. |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gZombieActions` in `src/game/enemies/zombie/step_tables_f1.c`; File 2: `gZombieActions` in `src/game/enemies/zombie/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_Init` | `func_00674FC0` | Sets the zombie up when it appears: its gravity, shadow and collision sphere by its variant, then its first action. (File 2: no C yet) |
| 1 (0x1) | `Zombie_Move` | same | Action 1, moving about. |
| 2 (0x2) | `Zombie_RunGrab` | same | Action 2 of the zombie, grabbing: shows the zombie and runs the handler for its step, but only for step 0xB or when it has a target. |
| 3 (0x3) | `Zombie_MarkSetAndRunStep` | same | Marks its enemy set as in trouble (one status bit) and runs the function of its current sub-step. |
| 4 (0x4) | `Zombie_Downed` | same | Action 4, down: runs its current step (gZombieDownSteps: lying, the ways of getting up, shrinking away, fading out and coming back). |
| 5 (0x5) | `Zombie_RunSpecialStep` | `Zombie_WaitToAppear` | File 1: Action 5 (special: waiting out of play): runs the function of its current step, then sets one flag. File 2: Runs the actor's handler for its current substate and marks it with flag 0x100. |
| 6 (0x6) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 7 (0x7) | `Zombie_UseDoor` | same | Action 7 (door): runs the function of its current step. |
| 8 (0x8) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 9 (0x9) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 10 (0xA) | `Zombie_ReenterRoom` | `Zombie_ReturnToRoom` | File 1: Action 10, coming back into the room: runs its current step (gZombieReenterSteps). File 2: Action 10, coming back into the room: runs the function of its current step. |
| 11 (0xB) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |

### The steps of action 1

Source: File 1: `gZombieMoveSteps` in `src/game/enemies/zombie/step_tables_f1.c`; File 2: `gZombieMoveSteps` in `src/game/enemies/zombie/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_Idle` | same | Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 start, 1 idle, 2 wait then react). |
| 1 (0x1) | `Zombie_WalkRoute` | same | Action 1, step 1 (walking its route): runs the function of its current sub-step. |
| 2 (0x2) | `Zombie_WalkSlopePlus` | same | Action 1, step 2, walking up a slope (the slope byte unkD45 is 1). |
| 3 (0x3) | `Zombie_WalkSlopeMinus` | same | Action 1, step 3, walking down a slope (unkD45 is -1). |
| 4 (0x4) | `Zombie_Chase` | same | Action 1, step 4, chasing its target: runs its current piece (gZombieChasePieces: 0 start, 1 first strides, 2 chase). |
| 5 (0x5) | `Zombie_Rush` | same | Action 1, step 5 (a short fast dash): runs the function of its current sub-step. |
| 6 (0x6) | `Zombie_Pause` | same | Action 1, step 6 (a short pause): runs the function of its current sub-step. |
| 7 (0x7) | `Zombie_ChaseSlopePlus` | `func_006762D0` | File 1: Action 1, step 7, chasing up a slope: its motion moves it by its own distance (MOVE_UNSCALED) and it runs its current piece (gZombieChaseSlopePlusPieces). File 2: Action 1, step 7: does nothing in File 2. |
| 8 (0x8) | `Zombie_ChaseSlopeMinus` | `func_006762E0` | File 1: Action 1, step 8, chasing down a slope: its motion moves it by its own distance (MOVE_UNSCALED) and it runs its current piece (gZombieChaseSlopeMinusPieces). File 2: Action 1, step 8: does nothing in File 2. |
| 9 (0x9) | `Zombie_ReachForTarget` | same | Action 1, step 9 (reaching for its target): runs the function of its current sub-step. |
| 10 (0xA) | `Zombie_Patrol` | same | Action 1, step 10, patrolling: runs its current piece (gZombiePatrolPieces). |
| 11 (0xB) | `Zombie_HoldPose` | same | Action 1, step 0xB (holding a pose for a while): runs the function of its current sub-step. |
| 12 (0xC) | `Zombie_LieStill` | same | Action 1, step 0xC (lying still): makes the zombie unhittable while it lies in its motion, and runs the function of its current sub-step. |
| 13 (0xD) | `Zombie_ChaseAround` | same | Action 1, step 0xD (chasing its target, around a wall if needed): runs the function of its current sub-step. |
| 14 (0xE) | `Zombie_GoToPoint` | same | Action 1, step 0xE (going to a point): runs the function of its current sub-step. |
| 15 (0xF) | `Zombie_GoSlopePlus` | `func_00677170` | File 1: Action 1, step 15, going to a point up a slope: its motion moves it by its own distance (MOVE_UNSCALED) and it runs its current piece (gZombieGoSlopePlusPieces). File 2: Action 1, step 0xF: does nothing in File 2. |
| 16 (0x10) | `Zombie_GoSlopeMinus` | `func_00677180` | File 1: Action 1, step 16, going to a point down a slope: its motion moves it by its own distance (MOVE_UNSCALED) and it runs its current piece (gZombieGoSlopeMinusPieces). File 2: Action 1, step 0x10: does nothing in File 2. |
| 17 (0x11) | `Zombie_GoAroundObstacle` | same | Action 1, step 0x11 (going to its destination around an obstacle): runs the function of its current sub-step. |
| 18 (0x12) | `Zombie_ApproachObstacle` | same | Action 1, step 0x12 (walking up to something solid ahead): runs the function of its current sub-step. |
| 19 (0x13) | `Zombie_ChaseDirect` | `Zombie_ChaseNearHome` | File 1: Action 1, step 19, walking straight at its target: runs its current piece (gZombieChaseDirectPieces). File 2: Action 1, step 0x13: runs the function of its current sub-step. |
| 20 (0x14) | `Zombie_ReturnHome` | same | Action 1, step 0x14 (going back to where it started): runs the function of its current sub-step. |
| 21 (0x15) | `Zombie_WalkToMark` | `Zombie_Idle` | File 1: Action 1, step 21, walking to its mark (a spot its script names): runs its current piece (gZombieWalkToMarkPieces). File 2: Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 start, 1 idle, 2 wait then react). |
| 22 (0x16) | `Zombie_ActAtMark` | `Zombie_Idle` | File 1: Action 1, step 22, acting at its mark. File 2: Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 start, 1 idle, 2 wait then react). |
| 23 (0x17) | `Zombie_FollowRoute` | same | Action 1, step 0x17 (following its route without stopping): runs the function of its current sub-step. |
| 24 (0x18) | `Zombie_StandAtPlacement` | same | Action 1, step 0x18 (standing where its enemy set placed it): makes the zombie unhittable and runs the function of its current sub-step. |
| 25 (0x19) | `Zombie_LieWait` | same | Action 1, step 0x19 (lying and waiting): runs the function of its current sub-step. |
| 26 (0x1A) | `Zombie_SlowRouteWalk` | same | Action 1, step 0x1A (walking its route slowly): runs the function of its current sub-step. |
| 27 (0x1B) | `Zombie_ReachChase` | same | Action 1, step 0x1B (chasing its target with arms out): runs the function of its current sub-step. |
| 28 (0x1C) | `Zombie_LieAfterGrab` | same | Action 1, step 28, lying on the floor after a grab: runs its current piece (gZombieLieAfterGrabPieces). |
| 29 (0x1D) | `Zombie_GoToTargetNode` | same | Action 1, step 0x1D (going to the route node nearest its target): sets its movement flags and runs the function of its current sub-step. |
| 30 (0x1E) | `Zombie_LieInWait` | same | Action 1, step 0x1E (lying in wait for a target): makes the zombie unhittable and runs the function of its current sub-step. |
| 31 (0x1F) | `Zombie_WalkAfterTarget` | same | Action 1, step 0x1F (walking after its target): runs the function of its current sub-step. |
| 32 (0x20) | `Zombie_WalkRouteToNextDoor` | `func_00678B10` | no C yet |
| 33 (0x21) | `Zombie_IdleThenHalfTurnGrab` | same | Starts its idle motion, then starts the half-turn grab (action 2, step 6) once its flag is set. |
| 34 (0x22) | `Zombie_LieUntilTargetNear` | `Zombie_WaitUntilNear` | File 1: Plays its lying motion and waits for a target to come near; then, after a wait, it gets up (action 4). File 2: Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4. |
| 35 (0x23) | `Zombie_LieUntilTargetNearOtherPose` | `Zombie_WaitUntilNear2` | File 1: Plays its other lying motion and waits for a target to come near; then, after a wait, it gets up (action 4). File 2: Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4. |
| 36 (0x24) | `Zombie_LieForAWhile` | same | Action 1, step 36, lying still for a while: runs its current piece (gZombieLieForAWhilePieces). |
| 37 (0x25) | `Zombie_SlideBackToSavedPlace` | `Enemy_SlideToSavedPos20` | File 1: Action 1, step 0x25: slides back to the place it was saved at over 20 frames (position and heading in equal parts), in the walk motion, or the turning one when far, then goes back to the saved action, step and timers. File 2: The same steps as Enemy_SlideToSavedPos10 over 20 frames, starting motion 3 when byte 0xCE2 says the place is far and motion 2 when it is near. |

### The steps of action 2

Source: File 1: `gZombieGrabSteps` in `src/game/enemies/zombie/substeps_f1.c`; File 2: `gZombieGrabSteps` in `src/game/enemies/zombie/substeps_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_GrabA` | `Enemy_RunStepWhileTargetInMotionB0` | File 1: Action 2, step 0 (first kind of hold): runs the function of its current sub-step, or picks another action when its target gets free during sub-steps 2 to 5. File 2: A grab step shared by several enemies: runs the current piece while the victim stays in its "being held" state (0xB0). |
| 1 (0x1) | `Zombie_GrabB` | `Zombie_SecondGrab` | File 1: Action 2, step 1 (second kind of hold): runs the function of its current sub-step, or picks another action when its target gets free during sub-steps 2 to 5. File 2: Action 2, step 1: holds its target: runs the function of its current sub-step, or picks another action when the target leaves motion 0xB0, being held, during sub-steps 2 to 5. |
| 2 (0x2) | `Zombie_GrabC` | `Zombie_ThirdGrab` | File 1: Action 2, step 2 (third kind of hold): runs the function of its current sub-step, or goes to action 1, step 0x1C when its target gets free during sub-steps 2 to 4. File 2: Action 2, step 2: runs the function of its current sub-step, or starts action 1, step 0x1C when the target leaves motion 0xB0, being held, during sub-steps 2 to 4. |
| 3 (0x3) | `Zombie_TurnGrab` | same | Action 2 (grab), step 3 (turning toward its target): runs the function of its current sub-step. |
| 4 (0x4) | `Zombie_Lunge` | `Zombie_NoLungeStep` | File 1: Action 2, step 4, a lunge at its target: runs its current piece (gZombieLungePieces). File 2: Action 2, step 4: does nothing in File 2. |
| 5 (0x5) | `Zombie_ReachGrab` | same | Action 2 (grab), step 5 (reaching for its target): runs the function of its current sub-step. |
| 6 (0x6) | `Zombie_HalfTurnGrab` | same | Action 2 (grab), step 6 (turning half round to its target): runs the function of its current sub-step. |
| 7 (0x7) | `Zombie_HopToSetPlace` | `func_0067B130` | File 1: Action 2, step 7: the zombie hops to its enemy set's place before it attacks (kind 6 zombies start here). File 2: Action 2, step 7: sets its flags to 0xD, clears flag 0x2000 and runs the function of its current sub-step. |
| 8 (0x8) | `Zombie_PlacedGrab` | same | The same as SeveredArms_HoldStep for another enemy kind, which enters state 2 step 7 instead of running the handler. |
| 9 (0x9) | `Zombie_TurnAttack` | same | Action 2, step 9, turning round to attack: runs its current piece (gZombieTurnAttackPieces). |
| 10 (0xA) | `Zombie_Drop` | same | Action 2, step 0xA (dropping to the floor): sets its movement flags, marks it as off the floor, makes it unhittable and runs the function of its current sub-step. |
| 11 (0xB) | `Zombie_Swipe` | same | Action 2, step 0xB (a swipe): sets its movement flags, makes it unhittable and runs the function of its current sub-step. |
| 12 (0xC) | `Zombie_TurnSwipe` | `f2_func_0067C1A0` | File 1: Action 2, step 12, turning round to swipe: runs its current piece (gZombieTurnSwipePieces). File 2: Runs the step from jtbl_00726BE0: func_0067C1C0, Zombie_TurnSwipeTurn, f2_func_0067C2D0, Zombie_TurnToSavedFacingFast and Zombie_FinishMotionFast. |

### The steps of action 3

Source: File 1: `gZombieHurtSteps` in `src/game/enemies/zombie/substeps_f1.c`; File 2: `gZombieHurtSteps` in `src/game/enemies/zombie/substeps_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_Flinch` | same | Action 3 (hit reaction), step 0: binds the zombie's cached target and plays the motion its action argument names, then picks what to do next when the motion ends. |
| 1 (0x1) | `Zombie_PlayFallBySide` | same | Action 3 (hit reaction): binds the zombie's cached target and plays the fall motion for the side it was hit on, then picks what to do next. |
| 2 (0x2) | `Zombie_FallFromHit` | `Zombie_FallAction` | File 1: Action 3 (hit reaction): plays its recovery motion, then sends it to action 4 (down) by its health when the motion ends. File 2: Action handler of a fall: clears flag 8 of the enemy's set. |
| 3 (0x3) | `Zombie_ReactByHitSide` | `Zombie_FallActionFromStart` | File 1: Action 3 (hit reaction): plays the stagger motion for the side it was hit on, then the recovery motion, and sends it to action 4 (down) by its health. File 2: The same steps as Zombie_FallAction, with motion 0x11 from its first frame. |
| 4 (0x4) | `Zombie_FallDownAfterHit` | `func_0067C850` | Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching step of action 4 by health and enemy-set status. (File 2: no C yet) |
| 5 (0x5) | `Zombie_PlayHitMotion` | `Zombie_ThrownOff` | File 1: Action 3 (hit reaction), step 5: plays its hit motion, then picks what to do next. File 2: Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the animation and, when it ends, enters action 4 step 1 (health left), 0xA (Zombie_IsDeadToRespawnB true) or 0; when the motion reaches the frame in 0x10 the actor loses 500 health, down to 1, and the effect starts. |
| 6 (0x6) | `Zombie_StartDownMotion` | `Zombie_PlayMotion3FThenEnd` | File 1: Action 3: sets its recovery flags, plays its first falling motion, then goes down (action 4, step 8). File 2: Starts motion 0x3F, then routes the actor to its authority handler when the animation ends. |
| 7 (0x7) | `Zombie_LieForTenUpdates` | `Zombie_StartDownMotion` | File 1: Plays its lying motion for ten updates, then picks what to do next. File 2: Action 3: sets its recovery flags, plays its first falling motion, then goes down (action 4, step 8). |
| 8 (0x8) | `Zombie_StartDownMotionLate` | `Zombie_LieForTenUpdates` | File 1: Action 3: plays its second falling motion from frame 46, then goes down (action 4, step 9). File 2: Plays its lying motion for ten updates, then picks what to do next. |
| 9 (0x9) | nil (no row) | `Zombie_StartDownMotionLate` | Action 3: plays its second falling motion from frame 46, then goes down (action 4, step 9). |

### The steps of action 4

Source: File 1: `gZombieDownSteps` in `src/game/enemies/zombie/substeps_f1.c`; File 2: `gZombieDownSteps` in `src/game/enemies/zombie/substeps_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_LieDowned` | `func_0067D020` | Action 4, lying down: starts the motion, counts its timers down (starting action 4 again once the room's owner allows it) and, at step 3, refills its health and goes back to its saved state. (File 2: no C yet) |
| 1 (0x1) | `Zombie_GetUpPoseA` | same | Action 4, step 0xD: gets up from its first lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends. |
| 2 (0x2) | `Zombie_LieThenGetUp` | `func_0067D4E0` | Action 4 (down): lies in its waiting motion; when its enemy set's timer runs out it gets up (action 4, step 3). (File 2: no C yet) |
| 3 (0x3) | `Zombie_GetUpNoBlend` | `Zombie_GetUpNoBlendF2` | File 1: Action 4 (down), step 3: gets up in its get-up motion, without blending, and goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 50. File 2: File 2's Zombie_GetUpNoBlend: gets up in motion 0x14 without blending (its set's timer entry cleared to 0xFF) and goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 90. |
| 4 (0x4) | `Zombie_GetUpPoseB` | same | Action 4: gets up from its second lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends. |
| 5 (0x5) | `Zombie_GetUpPoseC` | same | Action 4: gets up from its third lying pose: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends. |
| 6 (0x6) | `Zombie_GetUpPoseD` | same | Action 4: gets up from the pose its parameter names: plays the motion, marks its enemy set ready to respawn and goes back to idling when the motion ends. |
| 7 (0x7) | `Zombie_ShrinkAndRelocate` | `Zombie_RespawnAtRandomSpot` | File 1: The zombie shrinks out of sight, reappears at one of four places at full health and starts its first action. File 2: Action handler: steps 0 and 1 start motion 0x12 or 0x13 and go to step 5; step 5 shrinks the actor's height scale and, once it reaches the limit, hides the actor, restores its full health and its kind's scale and moves it to a random one of four spots; step 6 counts down, then shows the actor, starts the attached effect and enters action 1. |
| 8 (0x8) | `Zombie_Reappear` | same | Action 5, reappearing: waits at the stored place of its enemy set; when the room's owner allows it and its slot is free, it refills its health, shows itself and goes back to walking (action 1, step 0x18). |
| 9 (0x9) | `Zombie_FadeOutBody` | same | Action 5, fading out: starts its lying motion, counts 20 frames, then lowers its colour by 8 a frame until it is gone and hides it. |
| 10 (0xA) | `Zombie_Relocate` | `Zombie_RunWaitStepA` | File 1: Action 4, step 10: a dead zombie that will come back (its set's respawn byte is 1) fades out of play to reappear elsewhere. File 2: The zombie waits out of play for a new place in its first waiting step, running the part of the wait it is in. |
| 11 (0xB) | `Zombie_RelocateOtherPose` | `Zombie_RunWaitStepB` | File 1: Action 4, step 11: as step 10 (Zombie_Relocate), for a zombie lying in its other pose. File 2: The zombie waits out of play for a new place in its second waiting step, the same as the first with its second lying motion. |
| 12 (0xC) | `Zombie_GetUpBlend` | `Zombie_GetUpBlendF2` | File 1: Action 4, step 0xC: gets up in its get-up motion, blending into it, and goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 50. File 2: File 2's Zombie_GetUpBlend: gets up in motion 0x14 with blending (its set's timer entry cleared to 0xFF) and goes back to idling (action 1, step 0); on a slope the pushes on it fade from frame 90. |

### The steps of action 5

Source: File 1: `gZombieHiddenSteps` in `src/game/enemies/zombie/step_tables_f1.c`; File 2: `D_007266B0` in `src/game/enemies/zombie/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_IdleUntilSetReleased` | same | Plays a motion picked at random until its enemy set may start, waits the set's seconds, then picks what to do next. |
| 1 (0x1) | `Zombie_IdleUntilSetReleased` | same | Plays a motion picked at random until its enemy set may start, waits the set's seconds, then picks what to do next. |
| 2 (0x2) | `Zombie_WaitThenEnterByDoor` | same | Action 5, hidden wait: copies the values of its enemy set, stays hidden until the set is ready, waits the set's seconds, then saves its state and starts action 7, step 6 (the door). |
| 3 (0x3) | `Zombie_WaitForRelease` | same | The zombie waits hidden at its set's place until the set releases it, then plays the motion of the door it stands at, or starts its first action. |
| 4 (0x4) | `Zombie_WaitForSetThenGetUp` | same | Waits in its lying motion until its enemy set may start, then, after the set's seconds, gets up (action 4, step 0xC). |
| 5 (0x5) | `Zombie_WaitForSetThenGetUpPoseA` | same | Waits in its other lying motion until its enemy set may start, then, after the set's seconds, starts action 4, step 1. |
| 6 (0x6) | `Zombie_WaitForSetThenStand` | same | Action 5, step 6: stays still in its waiting motion until its enemy set may start, then, after that set's delay in seconds, starts action 4, step 5. |
| 7 (0x7) | `Zombie_WaitForSetThenGetUpPoseD` | same | Waits in one of two lying motions (its parameter picks) until its enemy set may start, then, after the set's seconds, starts action 4, step 6. |
| 8 (0x8) | `Zombie_HoldUntilReleased` | `Zombie_WaitThenTurnAround` | File 1: The zombie holds the first frame of its motion until its enemy set is released, then plays it out and turns round. File 2: Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay from the set, step 2 counts the delay down, and step 3 waits for the animation, turns the actor half a circle, starts motion 0 and saves its prior state. |
| 9 (0x9) | `Zombie_WaitLyingThenRise` | `Zombie_AppearWithEffect` | File 1: Action 5, step 9: hidden until its enemy set may start; then it lies in its lying motion, from a random frame, for that set's delay and gets up (action 4, step 4). File 2: Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag of the actor's enemy set, then shows the actor, starts the attached effect and takes its delay from the set; step 2 counts the delay down and enters action 4 step 4. |
| 10 (0xA) | `Zombie_WaitThenFallIn` | `Zombie_WaitAtFixedSpot` | File 1: Action 5, hidden wait: waits for its enemy set and the set's seconds, then plays two motions in view of the players and goes to action 4, step 0xC. File 2: Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's enemy set and takes its delay from the set; step 2 counts the delay down; step 3 clears flag 8, runs the animation and saves the actor's prior state when it ends. |
| 11 (0xB) | `Zombie_SetFlagThenGetUp` | same | The zombie plays its two leaving motions, waits for its set to release it, sets the event flag its parameters name and goes on to its next action. |
| 12 (0xC) | `Zombie_WaitForSetThenReach` | same | Waits in its other lying motion until its enemy set may start, then, after the set's seconds, goes to action 1, step 9; it also tells the other players. |
| 13 (0xD) | `Zombie_StartLyingInWait` | same | Starts its lying motion and goes straight to lying in wait (action 1, step 0x1E); its later sub-steps wait for its enemy set and the set's seconds, then start the reaching grab (action 2, step 5). |
| 14 (0xE) | `Zombie_AppearAfterDelay` | `Zombie_WaitThenWalkIn` | File 1: Action 5, hidden wait: stays hidden until its enemy set is released, shows itself and waits the set's seconds, then plays motion 8 for params[5] x 10 frames and ends the action (Enemy_EndAction picks what its kind does next). File 2: Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then shows the actor, starts the attached effect and takes its delay in seconds from the set; step 2 counts the delay down and starts motion 3 for a time set by the byte at 0xBC9; step 3 runs the animation and counts down before handing over to the category control handler. |
| 15 (0xF) | `Zombie_ComeOutOfDoor` | `func_0067FE80` | File 1: A zombie comes into the room through its door. File 2: Action 5, step 0xF: does nothing in File 2. |
| 16 (0x10) | `Zombie_HideThenReturnToStandSpot` | `func_0067FE90` | File 1: A zombie leaves, and comes back at its standing place. File 2: Action 5, step 0x10: does nothing in File 2. |
| 17 (0x11) | `Zombie_HideInPlace` | `Zombie_StayHidden` | File 1: Action 5, step 0x11: stays hidden and out of play. File 2: Hides the actor: its flags at 0x546 become 0x1F, its bytes 0x32 and 0xBBD 0xFF and 1, and bits 0, 3 and 9 of 0xCB0 are set. |
| 18 (0x12) | `Zombie_HideThenWalkIn` | `Zombie_AppearLaterAction` | File 1: Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its walking motion four cycles and goes to action 4, step 0xC. File 2: Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's byte 0x41 says and publishes the action record; step 1 counts it down and shows the enemy with the attached effect and motion 6; step 2 goes to state 4 step 0xC after four passes of the motion. |
| 19 (0x13) | `Zombie_HideThenShowAndChoose` | `Zombie_WaitThenAppear` | File 1: Action 5, hidden wait: keeps it hidden until its enemy set is ready and the set's seconds pass, then shows it and picks its first step for its kind. File 2: Action handler of an enemy that appears later: step 0 keeps it hidden until its set's byte 0x2E is raised, then sets a timer of as many seconds as the set's byte 0x41 says and publishes the action record; step 1 counts it down, then shows the enemy and picks its first action. |
| 20 (0x14) | `Zombie_HideThenGetUp` | same | Action 5, hidden wait: stays hidden until its enemy set is ready and the set's seconds pass, then plays its get- up motion and the one after it and goes to action 4, step 0xC. |
| 21 (0x15) | `Zombie_RunMotionChain` | same | The zombie waits hidden for its set's delay, plays four motions in turn, sets the event flag its parameters name and goes on to its next action. |
| 22 (0x16) | `Zombie_EnterHoldPose` | same | Starts holding a pose (action 1, step 0xB): sets its movement flags and tells the other players. |
| 23 (0x17) | `Zombie_ShowAndWalk` | same | Shows the zombie, starts its walking motion and then holds it. |
| 24 (0x18) | `Zombie_WaitForEventThenLeave` | same | Action 5, step 0x18: stands in its waiting motion, from a random frame and at its own speed, until the event flag of its enemy set is set; then it walks off and hides. |
| 25 (0x19) | `Zombie_HideThenWalkForAWhile` | `Zombie_WaitStandingThenWalkIn` | File 1: Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, shows it walking for a number of tenths of a second its parameters name, then saves its state and picks its first step for its kind. File 2: Action handler: like Zombie_WaitThenWalkIn with the hiding step starting motion 0 and the effect started at the end of the delay; step 3 saves the actor's prior state when its time is up. |
| 26 (0x1A) | `Zombie_WaitHiddenThenLieStill` | same | Hidden wait: after the row's seconds it shows the actor on motion 0x2F at a random frame (0 to 69); when its timer ends it enters state 1/0xC. |
| 27 (0x1B) | `Zombie_WalkToRoutePoint` | same | The zombie waits hidden until its set releases it, then walks to the route point its parameters name with one of four motions and hides again; a flag already set skips the walk. |
| 28 (0x1C) | `Zombie_DropOnFlag` | same | The zombie waits hidden until its set releases it, then appears and waits for an event flag, which starts its fall; a flag already set skips all of it. |
| 29 (0x1D) | `Zombie_WaitThenSlowWalkIn` | same | Action 5, step 29: a hidden zombie that walks into view later. |
| 30 (0x1E) | `Zombie_EndActionStep` | `Zombie_FadeOutAfterMotions` | File 1: For steps File 2 does not use: picks what to do next. File 2: The zombie waits hidden for a scene flag, plays three motions with a visual effect, then fades out and hides. |
| 31 (0x1F) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 32 (0x20) | `Zombie_DropToFloor` | same | The zombie waits hidden for an event flag and a delay, then drops to the floor and plays its landing motions; a flag already set skips all of it. |
| 33 (0x21) | `Zombie_HideThenWalkAndGetUp` | same | Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set and publishes the action record; step 1 counts the delay down, then shows the actor and either jumps to step 3 (room 1, variant 1 with unk1E 1) or starts motion 3 with a time from the byte at 0xBC9; steps 2 to 5 run the animation and chain motion 3, motion 0x37 and the return to action 4 step 0xC. |
| 34 (0x22) | `Zombie_WaitThenDropIn` | same | Action 5, waiting step of a zombie that drops in: stays hidden until its enemy set may start, waits the set's seconds, then shows it dropping (action 2, step 0xA). |
| 35 (0x23) | `Zombie_WaitThenAttackIn` | same | Action 5, hidden wait: stays hidden until its enemy set is ready, waits the set's seconds, then starts its swipe (action 2, step 0xB). |
| 36 (0x24) | `Zombie_StandThenRaiseFlag` | same | Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion 0x33 at a random frame; step 1 waits for the flag of its enemy set, then sets the timer from the set; step 2 counts the timer down, raises the event flag and starts motion 0x34; step 3 waits for the animation, then enters action 1 step 1. |
| 37 (0x25) | `Zombie_StandThenStart` | same | Action 5, waiting step of a zombie that stands in view: plays its idle motion until its enemy set may start, waits the set's seconds, then starts action 1, step 0x21. |
| 38 (0x26) | `Zombie_LieThenStart` | same | Shows the actor in motion 0x13 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x22. |
| 39 (0x27) | `Zombie_LieThenStartOtherPose` | same | Shows the actor in motion 0x12 until its enemy set is triggered, then counts down the set's wait and moves it to action 1, substate 0x23. |
| 40 (0x28) | `Zombie_EndActionStep` | `func_006825F0` | For steps File 2 does not use: picks what to do next. (File 2: no C yet) |
| 41 (0x29) | `Zombie_EndActionStep` | `Zombie_HeadTurnTestStep` | File 1: For steps File 2 does not use: picks what to do next. File 2: Plays motion 0 and switches func_00688440's per-frame work on and off with pad button 0x100; switching it off runs func_00688410 and starts motion 2, then 0. |
| 42 (0x2A) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 43 (0x2B) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 44 (0x2C) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 45 (0x2D) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 46 (0x2E) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 47 (0x2F) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 48 (0x30) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 49 (0x31) | `Zombie_EndActionStep` | same | For steps File 2 does not use: picks what to do next. |
| 50 (0x32) | `Zombie_EndActionStep` | nil (no row) | For steps File 2 does not use: picks what to do next. |
| 51 (0x33) | `Zombie_EndActionStep` | nil (no row) | For steps File 2 does not use: picks what to do next. |
| 52 (0x34) | `Zombie_EndActionStep` | nil (no row) | For steps File 2 does not use: picks what to do next. |
| 53 (0x35) | `Zombie_EndActionStep` | nil (no row) | For steps File 2 does not use: picks what to do next. |
| 54 (0x36) | `Zombie_EndActionStep` | nil (no row) | For steps File 2 does not use: picks what to do next. |

### The steps of action 7

Source: File 1: `gZombieDoorSteps` in `src/game/enemies/zombie/substeps_f1.c`; File 2: `gZombieDoorSteps` in `src/game/enemies/zombie/substeps_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_GoThroughDoor` | same | Runs the function of its current sub-step while the zombie goes through a door. |
| 1 (0x1) | `Zombie_OpenDoor` | same | Action 7 (doors), step 1, opening a door: its motion moves it by its own distance (MOVE_UNSCALED) and it runs its current piece (gZombieOpenDoorPieces). |
| 2 (0x2) | `Zombie_DoorDelay` | same | Action 7, step 2 (waiting by a door): makes the zombie unhittable and runs the function of its current sub-step. |
| 3 (0x3) | `Zombie_ClearDoorway` | `Zombie_GoThroughDoor` | File 1: Action 7, step 3, clearing the doorway: runs its current piece (gZombieClearDoorwayPieces). File 2: Runs the function of its current sub-step while the zombie goes through a door. |
| 4 (0x4) | `Zombie_ComeInDoor` | `Zombie_ComeInByDoor` | File 1: Action 7, step 4, coming in by a door. File 2: Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current sub-step. |
| 5 (0x5) | `Zombie_WalkOutOfDoor` | same | Action 7, step 5, walking out by a door: the same protection as Zombie_ComeInDoor, then its current piece (gZombieWalkOutOfDoorPieces). |
| 6 (0x6) | `Zombie_ComeInLinkedDoor` | nil (no row) | Action 7, step 6, coming in by a door linked to another room: the same protection as Zombie_ComeInDoor, then its current piece (gZombieComeInLinkedDoorPieces). |

### The steps of action 10

Source: File 1: `gZombieReenterSteps` in `src/game/enemies/zombie/substeps_f1.c`; File 2: `gZombieReenterSteps` in `src/game/enemies/zombie/substeps_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Zombie_ReturnToRoomStart` | same | Action handler of a hidden enemy: step 0 copies its set's byte 0x43 to 0x24 and byte 0x41 (modulo 8) to the halfword at 0x3E and starts a 10 frame wait, step 1 counts it down and then switches to action 7 step 4. |
| 1 (0x1) | `Zombie_WaitInitialIncline` | `Zombie_EntranceWait` | File 1: Waits out the enemy set's initial gZombieWaitTimes start delay while matching flat (8), uphill (0xC), or downhill (0xE) idle posture, then enters the zombie's initial authority bank. File 2: Entrance action handler: step 0 shows the enemy with the attached effect and motion 3, sets its set's halfword at 0x3E to the set's byte 0x41 modulo 8 and takes the timer from D_00726D80 by it; step 1 plays the motion and picks the first action when the timer runs out. |
| 2 (0x2) | `Zombie_AppearSequence` | `Zombie_EntranceGetUp` | File 1: Shows the zombie and plays three motions in turn (get up, walk, and the last one), then goes to action 4, step 0xC. File 2: Entrance action handler: step 0 shows the enemy with the attached effect and starts motion 0x14; motions 3 and 0x37 follow, and after them it goes to state 4 step 0xC. |
| 3 (0x3) | `Zombie_AppearTimedOrSkip` | `Zombie_ReturnWalking` | File 1: Shows the zombie walking for about three seconds and then puts it back in its start state; when the first three scenario values are all 1 it plays the whole walk and the last motion instead and goes to action 4, step 0xC. File 2: Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips ahead to step 2 (in room 1, variant 1 with unk1E 1) or starts motion 3 with a timer of 0xB4 over the frame divisor; step 1 counts the timer down and saves the prior state, step 2 starts motion 0x37 and step 3 enters action 4 step 0xC. |
| 4 (0x4) | `Zombie_ComeInFourCycles` | `Zombie_ReturnSlowWalk` | File 1: Plays its walking motion four times in view of the players, then gets up (action 4, step 0xC). File 2: Entrance action handler: step 0 shows the enemy with the attached effect and motion 6; step 1 goes to state 4 step 0xC after four passes of the motion. |

## Still to find out

- Two step comments in the code disagree with the tables: `Zombie_Reappear` and `Zombie_FadeOutBody` say "Action 5", but both are rows of action 4's table (steps 8 and 9) in both games. `Zombie_GetUpPoseA` says "Action 4, step 0xD", but it is step 1.
- File 2's set-up function (action 0, `func_00674FC0`) has no C yet.
- The diagram follows File 1. File 2's tables have the same action numbers, but its step tables differ in places (see the tables).
