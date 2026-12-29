# The Thanatos

Thanatos is enemy type 43 (Capcom's e43, `ENEMY_THANATOS`; see [VALUES.md](../VALUES.md)), with tables in
both games. Its code is in `src/game/enemies/thanatos/`. Unlike most enemies it has actions for heading to the next
room (8) and coming into one (9).

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2's table has twelve actions; most of its step-running
functions have no C yet.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 setting up (Thanatos_SetUp)
    a1 : 1 walking its route (Thanatos_Roam)
    a5 : 5 waiting (Thanatos_Wait)
    a7 : 7 going for its target (Thanatos_RunTargetAction)
    a2 : 2 attacking (Thanatos_Attack)
    a3 : 3 hurt (Thanatos_Hurt)
    a8 : 8 heading for the next room (Thanatos_GoToNextRoom)
    a9 : 9 coming into a room (Thanatos_ComeIntoRoom)
    a10 : 10 hidden (Thanatos_Hidden)
    [*] --> a0
    a1 --> a5 : Thanatos_WanderStep, Thanatos_TurnAndWaitStep
    a5 --> a1 : Thanatos_WaitStep
    a5 --> a8 : Thanatos_WaitStep
    any --> a7 : Thanatos_StartSlideToSavedSpot
    any --> a8 : Thanatos_WalkToDoorStep
    any --> a3 : a hit, Thanatos_TakeHit
    any --> a10 : Thanatos_Hide
    any --> a5 : Thanatos_WaitIfNotRoomOwner
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

What starts action 2 (the strikes) and action 9 (coming into a room) is in code that has no C yet, so
the picture has no arrow into them.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It wanders | 1, step 0 | `Thanatos_WanderStep` | It walks from node to node of the room's route map, turning to the next when it is within 100 units. |
| It waits | 5 | `Thanatos_Wait` | It goes for a target as soon as it has one; else it plays its motion and waits, then heads on (action 8) or wanders again. |
| It goes for you | 7 | `Thanatos_RunTargetAction` | It runs the step it is in, or picks another action when it has no target. |
| It attacks | 2, step 0, 1 or 3 | `Thanatos_StrikeStep` | It strikes at you, turning toward you first when you are out of its view. |
| It is hurt | 3 | `Thanatos_TakeHit` | It takes the damage and the hit effect; its comment says it also handles its death. |
| It follows you | 8, then 9 | `Thanatos_GoToNextRoom, Thanatos_ComeIntoRoom` | It heads for the next room, then comes in: breaking through the door (step 0) or bursting into room 0x53 or 0x5B (step 1). |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `D_00707AB0` in `src/game/enemies/thanatos/step_tables_f1.c`; File 2: `D_0074C830` in `src/game/enemies/thanatos/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_SetUp` | `func_006CECE0` | File 1: Action 0, setting up: runs the function of its current step. File 2: Runs the handler for the actor's current substate. |
| 1 (0x1) | `Thanatos_Roam` | `func_006CF640` | File 1: Action 1, walking its route: runs the function of its current step. File 2: Runs the handler for the actor's current substate. |
| 2 (0x2) | `Thanatos_Attack` | `Thanatos_RunAction` | File 1: Runs the handler for the actor's sub-action and sets player flag 0x50. File 2: Runs the handler for the enemy's current substate, then sets player flag 0x50 outside scenes 0x15 to 0x17. |
| 3 (0x3) | `Thanatos_Hurt` | same | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate. |
| 4 (0x4) | `Thanatos_SlideToSavedSpot` | `func_006D4680` | File 1: Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and in motion 4 when it is far, then goes back to the saved action, step and timers. File 2: Sets flag 1 on the actor and runs the handler for its current substate. |
| 5 (0x5) | `Thanatos_Wait` | `Thanatos_StepMain` | File 1: Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step. File 2: Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickSpottedAction; otherwise runs the handler for its substate and, outside scenes 0x15 to 0x17, sets player flag 0x50. |
| 6 (0x6) | `Thanatos_Chase` | `Thanatos_FollowTarget` | File 1: Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it has no target. File 2: Keeps an actor on its target: copies the target's position to the actor's vector at 0xC60 while the byte at 0xD84 is clear, runs the handler for the current step, and sets player flag 0x50 outside the Showdown scenarios (SCENARIO_SHOWDOWN_1 to 3). |
| 7 (0x7) | `Thanatos_RunTargetAction` | `Thanatos_RunSpottedAction` | File 1: Action 7: runs the function of its current step, or picks another action when it has no target. File 2: Runs the handler for the enemy's current substate with its target in gThanatosTarget (Thanatos_ChooseNext without one), then sets player flag 0x50 outside scenes 0x15 to 0x17. |
| 8 (0x8) | `Thanatos_GoToNextRoom` | `func_006D2F00` | File 1: Action 8, heading for the next room: runs the function of its current step. File 2: Runs the handler for the actor's current substate. |
| 9 (0x9) | `Thanatos_ComeIntoRoom` | `Thanatos_RunUntouchableAction` | File 1: Action 9, coming into a room: takes it out of play and runs the function of its current step. File 2: Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current substate. |
| 10 (0xA) | `Thanatos_Hidden` | same | Action 10: hides it and takes it out of play. |
| 11 (0xB) | nil (no row) | `Enemy_StepReturnToPost` | The same steps as Enemy_SlideToSavedPos20 with motions 4 and 3; the halfword at 0xBD2 chooses between two motion routines. |

### The steps of action 1

Source: File 1: `jtbl_00707AE0` in `src/game/enemies/thanatos/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_WanderStep` | nil (no row) | Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100. |
| 1 (0x1) | `Thanatos_TurnAndWaitStep` | nil (no row) | Action 1, step 1: turns round with motion 7, then waits for a target (action 5). |
| 2 (0x2) | `Thanatos_StepWalkAbout` | nil (no row) | no C yet |
| 3 (0x3) | `Thanatos_StepWalkAbout` | nil (no row) | no C yet |
| 4 (0x4) | `Thanatos_StepGoToSpot` | nil (no row) | no C yet |

### The steps of action 2

Source: File 1: `D_00707B10` in `src/game/enemies/thanatos/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_StrikeStep` | nil (no row) | Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. |
| 1 (0x1) | `Thanatos_StrikeStep` | nil (no row) | Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. |
| 2 (0x2) | `Thanatos_TurnAndWatchTarget` | nil (no row) | Plays motion 0x14 and watches the target: once it is far enough away and out of view, turns toward it until it is in view again. |
| 3 (0x3) | `Thanatos_StrikeStep` | nil (no row) | Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when it is out of view, setting its two strike sizes (0xC78, 0xC68) from D_0023B2C8. |

### The steps of action 3

Source: File 1: `jtbl_00707B20` in `src/game/enemies/thanatos/step_tables_f1.c`; File 2: `jtbl_00707B20` in `src/game/enemies/thanatos/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_Flinch` | same | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next action. |
| 1 (0x1) | `Thanatos_ReactToHit` | same | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next action. |
| 2 (0x2) | `Thanatos_ReactToHit` | same | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next action. |
| 3 (0x3) | `Thanatos_FlinchMotion10` | same | Plays motion 0x10 (turning the actor around when one motion had passed frame 40), then moves it on at the motion's event bit 0x40. |
| 4 (0x4) | `Thanatos_StaggerAndHold` | same | no description yet |
| 5 (0x5) | `Thanatos_Flinch` | same | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next action. |

### The steps of action 5

Source: File 1: `D_00707AF8` in `src/game/enemies/thanatos/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_WaitStep` | nil (no row) | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of Thanatos_CompareFloorWithDoor: starts the follow-up action 8, arms the 0xD50 timer, or hands over. |
| 1 (0x1) | `Thanatos_WaitStep` | nil (no row) | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of Thanatos_CompareFloorWithDoor: starts the follow-up action 8, arms the 0xD50 timer, or hands over. |
| 2 (0x2) | `Thanatos_WaitStep` | nil (no row) | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of Thanatos_CompareFloorWithDoor: starts the follow-up action 8, arms the 0xD50 timer, or hands over. |

### The steps of action 9

Source: File 1: `jtbl_00707B38` in `src/game/enemies/thanatos/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Thanatos_StepDoorBreakthrough` | nil (no row) | Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion 0x12, and resets its room entry state once the animation completes. |
| 1 (0x1) | `Thanatos_BurstIntoRoom` | nil (no row) | Action 9, step 1: comes into room 0x53 or 0x5B. |
| 2 (0x2) | `Thanatos_PauseAfterEntryStep` | nil (no row) | Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls Thanatos_ChooseNext and Enemy_ForgetTargets when it ends; runs the actor's animation and sets player flag 0x50 every frame. |

## Still to find out

- File 2's actions 0, 1, 4 and 8 have no C yet, so its step tables (`jtbl_0074C860` roaming, `D_0074C890` attacks, `D_0074C878` waiting, `jtbl_0074C8B8` entering) cannot be tied to an action number yet.
- This page does not trace how Thanatos dies; `Thanatos_TakeHit` is where to start.
