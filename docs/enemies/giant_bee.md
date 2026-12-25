# The giant bee

The giant bee is enemy type 6 (Capcom's e06, `ENEMY_GIANT_BEE`; see [VALUES.md](../VALUES.md)), in both
games. Its code is in `src/game/enemies/giant_bee/`. It flies, and it can also land on walls and ceilings.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2 has the same actions.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (GiantBee_Init)
    a5 : 5 hidden (GiantBee_Hidden)
    a1 : 1 moving (GiantBee_Move)
    a2 : 2 attacking (GiantBee_Attack)
    a3 : 3 hurt (GiantBee_Hurt)
    a4 : 4 down (GiantBee_Down)
    a10 : 10 respawned (GiantBee_Respawned)
    [*] --> a0
    a0 --> a1 : GiantBee_Init
    a0 --> a4 : GiantBee_Init
    a0 --> a5 : GiantBee_Init
    a5 --> a1 : GiantBee_WaitToAppearStep, GiantBee_AppearOnWallStep
    any --> a1 : GiantBee_FlyOn
    any --> a2 : GiantBee_PickAttackOrMove
    any --> a3 : a hit, GiantBee_TakeHit, GiantBee_StartHitReaction
    any --> a4 : GiantBee_DieInAir, GiantBee_DieOnFloorStep
    a4 --> a10 : GiantBee_Respawn
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

Actions 6 to 9 only play a looping motion (`Enemy_PlayLoopingMotion`) and are left out.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It waits out of sight | 5, step 2 | `GiantBee_WaitToAppearStep` | It stays hidden until its enemy set is released, then appears in the air, or on a wall (steps 3 and 4). |
| It wanders | 1, step 0, 1 or 11 | `GiantBee_IdleStep, GiantBee_WalkAboutStep, GiantBee_WanderInAir` | It idles, walks about or wanders in the air. |
| It chases you | 1, step 4 | `GiantBee_ChaseTarget` | It flies after you, turning toward you and bobbing up and down. |
| It attacks | 2, step 0 or 1 | `GiantBee_Attack` | It darts at you (step 0) or makes its sting dive (step 1). |
| It is hurt | 3, steps 0 to 8 | `GiantBee_TakeHit` | It falls and lands, flinches in the air, sinks, staggers or falls from its wall or ceiling. |
| It dies | 3, step 9 or 10 | `GiantBee_DieOnFloorStep, GiantBee_DieInAir` | Killed in the air it falls, lands and plays its death motion; then action 4, step 2 when its set's respawn byte is 1, else step 0. |
| Its body goes | 4, step 0 | `GiantBee_FadeAwayStep` | The dead bee fades away. |
| It comes back | 4, step 2, then 10 | `GiantBee_Respawn, GiantBee_Respawned` | A dead bee that comes back: action 10 runs the step its respawn point gave it. |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gGiantBeeActions` in `src/game/enemies/giant_bee/step_tables_f1.c`; File 2: `gGiantBeeActionsF2` in `src/game/enemies/giant_bee/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantBee_Init` | same | Sets up a giant bee when the room places it (action 0). |
| 1 (0x1) | `GiantBee_Move` | same | Action 1, moving about: brings up to date how interested the bee is in each player, then runs the step of action 1 it is in (the table gGiantBeeMoveSteps). |
| 2 (0x2) | `GiantBee_Attack` | same | Action 2, attacking: runs the attack step the bee is in (0 the dart, 1 the sting dive). |
| 3 (0x3) | `GiantBee_Hurt` | same | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (what it is for is not known yet) and runs the hurt step it is in. |
| 4 (0x4) | `GiantBee_Down` | same | Action 4, down or dead: nothing can hit the bee and players' aim skips it; runs the step it is in. |
| 5 (0x5) | `GiantBee_Hidden` | same | Action 5, hidden until its enemy set lets it appear: runs the hidden step it is in (the table gGiantBeeHiddenSteps), then sets enemy flag 0x100 (what it does is not known yet). |
| 6 (0x6) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 7 (0x7) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 8 (0x8) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 9 (0x9) | `Enemy_PlayLoopingMotion` | same | Plays animation 0x64 (probably the enemy's first: enemy animation numbers start at 0x64) over and over. |
| 10 (0xA) | `GiantBee_Respawned` | same | Action 10, respawned: runs the step the respawn point gave the bee. |

### The steps of action 1

Source: File 1: `gGiantBeeMoveSteps` in `src/game/enemies/giant_bee/step_tables_f1.c`; File 2: `gGiantBeeMoveStepsF2` in `src/game/enemies/giant_bee/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantBee_IdleStep` | same | Action 1, step 0: the bee idles in place. |
| 1 (0x1) | `GiantBee_WalkAboutStep` | same | Action 1, step 1: the bee walks about on its surface and turns away from edges and walls. |
| 2 (0x2) | `GiantBee_TakeOffStep` | same | Action 1, step 2: the bee takes off from the floor. |
| 3 (0x3) | `GiantBee_TakeOffFromWallStep` | same | Action 1, step 3: the bee lets go of a wall. |
| 4 (0x4) | `GiantBee_ChaseTarget` | same | Action 1, step 4: the bee flies after its target, turning toward them and bobbing up and down. |
| 5 (0x5) | `GiantBee_Descend` | same | Action 1, step 5: the bee flies forward while sinking. |
| 6 (0x6) | `GiantBee_EmergeOntoWallStep` | same | Action 1, step 6: the bee lands on a wall. |
| 7 (0x7) | `GiantBee_ChangeSurfaceStep` | same | Action 1, step 7: the bee moves onto another surface round a corner, or between the floor, a wall and the ceiling. |
| 8 (0x8) | `GiantBee_TurnInPlaceStep` | same | Action 1, step 8: the bee walks on the spot and turns about 1.4 degrees a frame (0x100), to the left or the right by timer0. |
| 9 (0x9) | `GiantBee_WaitUnhittableStep` | same | Action 1, step 9: the bee hangs still in the air and nothing can hit it. |
| 10 (0xA) | `GiantBee_StandStep` | same | Action 1, step 10: the bee stands in its idle motion and counts down its wait. |
| 11 (0xB) | `GiantBee_WanderInAir` | same | Action 1, step 11: the bee wanders in the air. |
| 12 (0xC) | `GiantBee_DescendAndWatchStep` | same | Action 1, step 12: the bee lets itself down 10 units a frame. |
| 13 (0xD) | `GiantBee_FlyToPointHeightStep` | same | Action 1, step 13: the bee flies straight up or down, 8 units a frame, to 150 units above the point that bees of kind 1 stay near. |
| 14 (0xE) | `GiantBee_HoverNearPointStep` | same | Action 1, step 14: a bee of kind 1 hovers near its point (gGiantBeeHoverPoint). |
| 15 (0xF) | `GiantBee_SwoopAndBob` | same | Action 1, step 15: the bee swoops past its target. |
| 16 (0x10) | `GiantBee_GlideStopAndGo` | same | Action 1, step 16: the bee glides to a stop. |

### The steps of action 3

Source: File 1: `jtbl_006FC180` in `src/game/enemies/giant_bee/step_tables_f1.c` (placed by its comment); File 2: `jtbl_006FC180` in `src/game/enemies/giant_bee/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantBee_FallAndLandStep` | same | Action 3, step 0: the bee is knocked down. |
| 1 (0x1) | `GiantBee_FallAndLandStepCopy` | same | Action 3, steps 1 and 2: the same as GiantBee_FallAndLandStep, line for line; the original has two copies. |
| 2 (0x2) | `GiantBee_FallAndLandStepCopy` | same | Action 3, steps 1 and 2: the same as GiantBee_FallAndLandStep, line for line; the original has two copies. |
| 3 (0x3) | `GiantBee_FlinchInAirStep` | same | Action 3, step 3: the bee flinches in the air (motion 0xE) and flies on after its target (action 1, step 4). |
| 4 (0x4) | `GiantBee_SinkToFloor` | same | Action 3, steps 4 and 5: a hit bee drops. |
| 5 (0x5) | `GiantBee_SinkToFloor` | same | Action 3, steps 4 and 5: a hit bee drops. |
| 6 (0x6) | `GiantBee_StaggerStep` | same | Action 3, step 6: the bee staggers (motion 0x15), then flies after its target again (action 1, step 4). |
| 7 (0x7) | `GiantBee_FallFromWallStep` | same | Action 3, step 7: the bee is hit on a wall. |
| 8 (0x8) | `GiantBee_FallFromCeilingStep` | same | Action 3, step 8: the bee is hit on the ceiling. |
| 9 (0x9) | `GiantBee_DieOnFloorStep` | same | Action 3, step 9: the bee dies on the floor. |
| 10 (0xA) | `GiantBee_DieInAir` | `func_006A9040` | Action 3, step 10: a bee killed in the air falls (motion 0x10), lands on the floor (motion 0x13), plays its death motion (0x16) and goes to action 4: step 2 (respawn) when its set's respawn byte is 1, else step 0 (fade away). (File 2: no C yet) |

### The steps of action 4

Source: File 1: `jtbl_006FC1B0` in `src/game/enemies/giant_bee/step_tables_f1.c`; File 2: `jtbl_006FC1B0` in `src/game/enemies/giant_bee/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantBee_FadeAwayStep` | same | Action 4, step 0: the dead bee fades away. |
| 1 (0x1) | `GiantBee_GetUpStep` | same | Action 4, step 1: the bee gets up (motion 0x15) and picks an idle step. |
| 2 (0x2) | `GiantBee_Respawn` | same | Action 4, step 2: a dead bee that comes back. |

### The steps of action 5

Source: File 1: `gGiantBeeHiddenSteps` in `src/game/enemies/giant_bee/step_tables_f1.c`; File 2: `gGiantBeeHiddenStepsF2` in `src/game/enemies/giant_bee/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantBee_StayHidden` | same | Action 5, steps 0 and 1: the bee stays hidden and out of play. |
| 1 (0x1) | `GiantBee_StayHidden` | same | Action 5, steps 0 and 1: the bee stays hidden and out of play. |
| 2 (0x2) | `GiantBee_WaitToAppearStep` | same | Action 5, step 2: the bee stays hidden until its enemy set is released. |
| 3 (0x3) | `GiantBee_AppearOnWallNowStep` | same | Action 5, step 3: the bee stays hidden until its enemy set is released, then appears at once. |
| 4 (0x4) | `GiantBee_AppearOnWallStep` | same | Action 5, step 4: the bee stays hidden until its enemy set is released and the set's start delay has passed. |

## Still to find out

- Action 2's steps (the dart and the dive) are not in a table our search found; the action's comment names them.
- File 1's action 3 table (`jtbl_006FC180`) is placed by its own comment ("Action 3, hurt"): the File 1 function that reads it has no C yet.
