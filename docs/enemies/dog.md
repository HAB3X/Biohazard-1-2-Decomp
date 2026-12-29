# The dog (Cerberus)

The zombie dog, Cerberus, is enemy type 2 (Capcom's e02, `ENEMY_DOG`; see [VALUES.md](../VALUES.md)), in
both games. Its code is in `src/game/enemies/dog/`.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2 has the same six actions, but fewer steps in some of them.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (Dog_Setup)
    a5 : 5 hidden (Dog_RunHiddenAction)
    a1 : 1 moving (Dog_RunMoveAction)
    a2 : 2 attacking (Dog_Attack)
    a3 : 3 hurt (Dog_RunHurtAction)
    a4 : 4 down (Dog_RunDownAction)
    [*] --> a0
    a0 --> a1 : Dog_Setup
    a0 --> a4 : Dog_Setup
    a0 --> a5 : Dog_Setup
    any --> a1 : Dog_ChooseTargetAction
    any --> a2 : Dog_ChooseTargetAction
    a1 --> a2 : Dog_TurnToTargetStep
    any --> a3 : a hit, Dog_TakeHit
    any --> a4 : Dog_TakeHit, Dog_StartDown
    a2 --> a3 : Dog_BiteHeldTarget, step 5
    a3 --> a1 : Dog_ChooseAfterHit, step 5
    a3 --> a4 : Dog_ChooseAfterHit, step 3
    a4 --> a1 : Dog_GetUpStep, step 10 or 12
    a4 --> a5 : Dog_FadeAwayStep, step 5
    a5 --> a1 : Dog_DropInStep, Dog_HiddenReturnStep
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It waits out of sight | 5, step 0 | `Dog_WaitForSignalStep` | It stays hidden until its enemy set is released, then goes to action 5, step 1. |
| It wanders | 1, step 0 | `Dog_IdleStep` | It idles until its wait ends or a target comes into range. |
| It notices you | 1 | `Dog_ChooseTargetAction` | It chooses to chase, circle or leap at you, from your distance, which way you face and a random roll. |
| It chases you | 1, step 4 | `Dog_ChaseStep` | It runs at you, turning a little each frame. |
| It attacks | 2, steps 0 to 2 | `Dog_LeapAttackStep` | It leaps at you (step 0), lunges and grabs (step 1) and bites while it holds you (step 2). |
| It is hurt | 3 | `Dog_TakeHit` | It takes the damage and recoils, is knocked down or is thrown back. |
| It goes down | 3, then 4 | `Dog_ChooseAfterHit` | With no health left, or its knock-down counter at 1000, it goes down; else it goes back to action 1, step 5. |
| It gets up | 4, step 2 | `Dog_GetUpStep` | It gets up, with full health when it had none left. |
| It dies and comes back | 4, step 5 | `Dog_FadeAwayStep` | The dead dog fades out over a second, then goes to action 5, step 5 (hidden), and tells the other players. |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gDogActions` in `src/game/enemies/dog/step_tables_f1.c`; File 2: `gDogActions` in `src/game/enemies/dog/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_Setup` | `func_005DAD30` | Action 0: sets a new dog up and starts the action its set asks for: hidden or asleep (action 5), down (action 4, step 1) or up and about (action 1). (File 2: no C yet) |
| 1 (0x1) | `Dog_RunMoveAction` | `Dog_RunMoveActionF2` | File 1: Action 1 of the dog, moving: looks at the players and the enemies, picks a target in steps 4 to 12, shows the dog on the first frame of a step and runs the step (File 2 numbers the steps differently). File 2: File 2's version of Dog_RunMoveAction: the target is picked in steps 3 to 7. |
| 2 (0x2) | `Dog_Attack` | `func_005DBEC0` | Action 2 of the dog, attacking: on the first step shows it at full colour, then runs the step from the table. (File 2: no C yet) |
| 3 (0x3) | `Dog_RunHurtAction` | `Dog_RunHurtActionF2` | File 1: Action 3 of the dog, hurt: raises the hurt flag of its set, shows it at full colour on the first step and runs the step from the table. File 2: File 2's version of Dog_RunHurtAction: also marks the dog when it has no health left. |
| 4 (0x4) | `Dog_RunDownAction` | `Dog_RunDownActionF2` | File 1: Action 4 of the dog, down: shows it at full colour on the first step and runs the step from the table. File 2: File 2's version of Dog_RunDownAction: also marks the dog when it has no health left. |
| 5 (0x5) | `Dog_RunHiddenAction` | `Dog_RunHiddenActionF2` | File 1: Action 5 of the dog, hidden: sets its flags, restores its full colour on the first step and runs the step from the table. File 2: File 2's version of Dog_RunHiddenAction: sets the dog's flags and, on the first tick, its full colour. |

### The steps of action 1

Source: File 1: `gDogMoveSteps` in `src/game/enemies/dog/step_tables_f1.c`; File 2: `gDogMoveSteps` in `src/game/enemies/dog/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_IdleStep` | `Dog_SearchIdleStepF2` | File 1: Action 1, step 0: idles in the motion the variant gives until its wait ends or a target comes into range; steps 5 and 6 play motion 0x10 first. File 2: File 2: idles looking for a target. |
| 1 (0x1) | `Dog_RoamStep` | `Dog_RoamStepF2` | Written this way so it rebuilds the original exactly; the game plays the same. (File 2: no C yet) |
| 2 (0x2) | `Dog_RiseThenGoOnStep` | `Dog_ReactToTargetStep` | File 1: Action 1, step 2: plays motion 0x12, then goes on to the step in the action's fourth number. File 2: Action 1, step 3: plays motion 4, then picks the next action. |
| 3 (0x3) | `Dog_ReactToTargetStep` | `Dog_ChaseStepF2` | Action 1, step 3: plays motion 4, then picks the next action. (File 2: no C yet) |
| 4 (0x4) | `Dog_ChaseStep` | `func_005DB5B0` | Action 1, step 4: runs at its target, turning a little each frame. (File 2: no C yet) |
| 5 (0x5) | `Dog_RushTargetStep` | `Dog_SlowDownStep` | File 1: Action 1, step 5: the dog runs at its target. File 2: Action 1, step 6: plays motion 0xD, then goes on to the step in the action's fourth number. |
| 6 (0x6) | `Dog_SlowDownStep` | `Dog_WatchTargetStepF2` | File 1: Action 1, step 6: plays motion 0xD, then goes on to the step in the action's fourth number. File 2: File 2: waits in place in one of two idle motions (2 or 3; 2 for kind 0x41). |
| 7 (0x7) | `Dog_ApproachTargetStep` | `func_005DBB40` | Action 1, step 7: moves with motion 7, turning toward the target, until the wait ends or the target is more than 500 units away. (File 2: no C yet) |
| 8 (0x8) | `Dog_PlayMoveThenChooseStep` | `Dog_GlideToSentPose` | File 1: Action 1, step 8: with a target, plays motion 0xB, then picks the next action. File 2: Glides the dog over 20 frames to the pose another player sent, walking with motion 5 (8 when it is more than 200 away), then takes over the action and timers sent with it. |
| 9 (0x9) | `Dog_CircleTargetStep` | nil (no row) | Action 1, step 9: circles the target with motion 6, a quarter turn to the side the variant gives, until the wait ends or the target is more than 800 units away. |
| 10 (0xA) | `Dog_WatchTargetStep` | nil (no row) | Action 1, step 10: watches its target with motion 2. |
| 11 (0xB) | `Dog_WatchTargetLoopStep` | nil (no row) | Action 1, step 11: the same as step 10 with motion 3, which loops. |
| 12 (0xC) | `Dog_TurnToTargetStep` | nil (no row) | Action 1, step 12: plays motion 0x13, turning toward the target between frames 6 and 30, and from frame 34 moves to the step saved with it. |
| 13 (0xD) | `Dog_EmptyMoveStep13` | nil (no row) | Action 1, step 13: does nothing. |
| 14 (0xE) | `Dog_EmptyMoveStep14` | nil (no row) | Action 1, step 14: does nothing. |
| 15 (0xF) | `Dog_GlideToSentPose` | nil (no row) | Glides the dog over 20 frames to the pose another player sent, walking with motion 5 (8 when it is more than 200 away), then takes over the action and timers sent with it. |

### The steps of action 2

Source: File 1: `gDogAttackSteps` in `src/game/enemies/dog/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_LeapAttackStep` | nil (no row) | Action 2, step 0: the dog leaps at its target. |
| 1 (0x1) | `Dog_LungeAndGrabStep` | nil (no row) | Action 2, step 1: lunges at its target with motion 0x16 and, when it gets hold of a player or NPC, goes to step 2; otherwise it plays motion 0x17 and picks the next action. |
| 2 (0x2) | `Dog_BiteHeldTarget` | nil (no row) | Action 2, step 2. |

### The steps of action 3

Source: File 1: `gDogHurtSteps` in `src/game/enemies/dog/step_tables_f1.c`; File 2: `gDogHurtSteps` in `src/game/enemies/dog/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_Flinch` | `Dog_FlinchF2` | File 1: Plays a flinch motion (0x1C plus the variant), then picks the next action by its health. File 2: File 2's version of Dog_Flinch: plays a motion chosen by the variant, waits for it to end, then goes to the follow-up action. |
| 1 (0x1) | `Dog_ThrowBackStep` | `Dog_ThrowBackStepF2` | File 1: Action 3, step 1: is thrown back by a hit with motion 0x1F, turned away from the attacker, then falls over (step 5) when it is tilted, else goes down. File 2: File 2's version of Dog_ThrowBackStep: step 0 starts motion 0x1A and turns the dog to the back of the one who hit it; step 1 plays the animation and makes the exit when it ends. |
| 2 (0x2) | `Dog_RecoilStep` | `Dog_RecoilStepF2` | File 1: Action 3, step 2: plays motion 0x20, then gets over the hit or goes down (File 2's copy is Dog_RecoilStepF2). File 2: File 2's version of Dog_RecoilStep: plays motion 0x1B, then picks what follows with Dog_ChooseAfterHitF2. |
| 3 (0x3) | `Dog_FallDownStep` | `Dog_FallDownStepF2` | File 1: Action 3, step 3: plays motion 0x21, then falls over (step 5) when it is tilted, else goes down (File 2's copy is Dog_FallDownStepF2). File 2: File 2's version of Dog_FallDownStep: plays motion 0x1C, then goes to action 4. |
| 4 (0x4) | `Dog_StepBallisticRecoil` | `Dog_StepBallisticRecoilF2` | Action 3, step 4. (File 2: no C yet) |
| 5 (0x5) | `Dog_TumbleOffLedgeStep` | nil (no row) | Action 3, step 5: falls over an edge in the target's direction, if there is one: rolls down along the floor with motion 0x24 until the floor ahead is level or a wall stops it, then comes to rest with motion 0x25 and goes to action 4. |

### The steps of action 4

Source: File 1: `gDogDownSteps` in `src/game/enemies/dog/step_tables_f1.c`; File 2: `gDogDownSteps` in `src/game/enemies/dog/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_PlayFallMotion` | `Dog_FallAfterHitStepF2` | File 1: Plays the dog's fall motion 0x26 (File 2's copy, in dog_f2.c, plays 0x22), then goes down with Dog_StartDown, which picks the step by its health and its set's flag. File 2: File 2: plays motion 0x1F with its flags set, waits for the animation to end, then picks the follow-up that its health decides. |
| 1 (0x1) | `Dog_LieDownAndTwitch` | `Dog_LieDownAndTwitchF2` | File 1: Action 4, step 1. File 2: A dog lies on the ground and twitches. |
| 2 (0x2) | `Dog_GetUpStep` | `Dog_GetUpStepF2` | File 1: Action 4, step 2: gets up with motion 0x28, with its full health back when it had none left, then goes to action 1: a turn when the target is well to the side, else step 10. File 2: File 2's version of Dog_GetUpStep: step 0 turns the dog by an amount that fits the motion it was in, starts motion 0x21, sets its set's timer to 0xFF, gives it full health when it had none and clears its knock-down counter; when the motion ends, step 1 goes to action 1, step 7 if its angle is more than about a quarter turn out, else to step 6. |
| 3 (0x3) | `Dog_DropDownStep` | `Dog_PlayFallMotion` | File 1: Action 4, step 3: goes down with motion 0x29, then lies there (step 1) or is dead (step 5). File 2: Plays the dog's fall motion 0x26 (File 2's copy, in dog_f2.c, plays 0x22), then goes down with Dog_StartDown, which picks the step by its health and its set's flag. |
| 4 (0x4) | `Dog_DropDownAgainStep` | `Dog_LieDownStepF2` | File 1: Action 4, step 4: goes down with motion 0x2A, then lies there (step 1) or is dead (step 5). File 2: File 2: plays motion 0x23 with its flags set, then takes the exit that its health decides. |
| 5 (0x5) | `Dog_FadeAwayStep` | `Dog_FadeAwayStepF2` | File 1: Action 4, step 5: the dead dog fades out over a second, then goes to action 5, step 5, and tells the other players. File 2: File 2's version of Dog_FadeAwayStep: step 0 clears its health and starts a 60-tick timer; step 1 fades its colour and opacity as the timer runs down, then hands over to action 5, step 4. |

### The steps of action 5

Source: File 1: `gDogHiddenSteps` in `src/game/enemies/dog/step_tables_f1.c`; File 2: `gDogHiddenSteps` in `src/game/enemies/dog/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Dog_WaitForSignalStep` | `Dog_WaitForSignalStepF2` | File 1: Keeps the dog hidden until its set is released, then, on the machine that owns the room, tells the others and goes to action 5, step 1. File 2: File 2's version of Dog_WaitForSignalStep: step 0 hides the dog; step 1 starts action 5, step 1 once this machine owns the room and the flag of its set is raised. |
| 1 (0x1) | `Dog_RunInStep` | same | Action 5, step 1: plays motion 8 (7 in File 2) for as many seconds as its parameter says, then releases the dog: tells the other machines and picks its next action. |
| 2 (0x2) | `Dog_WaitOutDelayStep` | same | A dog hidden until its enemy set calls it while this machine owns the room; after the number of seconds the set gives it tells the others and enters action 5, step 3. |
| 3 (0x3) | `Dog_DropInStep` | `Dog_DropInStepF2` | Written this way so it rebuilds the original exactly; the game plays the same. (File 2: no C yet) |
| 4 (0x4) | `Dog_AmbushRestStep` | `Dog_HiddenReturnStepF2` | File 1: Action 5, step 4: rests, with motions 0x14 and 0x15 in turn, until its set may start. File 2: File 2's version of Dog_HiddenReturnStep: step 0 hides the dog; step 1, once this machine owns the room and the timer of its set is off, finds a place for it in the room and moves it there. |
| 5 (0x5) | `Dog_HiddenReturnStep` | nil (no row) | Action 5, step 5: stays hidden after it died, with its health back, until its set's timer has run out; then it comes back at the room's place for it, resting (action 5, step 3), or where it was, in action 1. |

## Still to find out

- File 2's attack action (`func_005DBEC0`) has no C yet, so File 2 has no attack step table here.
- Some names do not match their row: File 2's step 2 runs `Dog_ReactToTargetStep` (File 1's step 3).
