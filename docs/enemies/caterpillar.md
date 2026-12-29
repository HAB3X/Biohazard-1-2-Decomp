# The giant caterpillar

The giant caterpillar is enemy type 10 (Capcom's e10, `ENEMY_CATERPILLAR`; see
[VALUES.md](../VALUES.md)), in both games. Its code is in `src/game/enemies/caterpillar/`. File 2's caterpillar was
laid out differently: it has nine actions where File 1 has eight, and step tables for attacking and being hurt that File 1 does
not have.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (Caterpillar_Init)
    a6 : 6 hanging hidden (Caterpillar_WaitAndDropIn)
    a1 : 1 moving about (Caterpillar_RunMoveAction)
    a2 : 2 spitting (Caterpillar_SpitShot)
    a3 : 3 flinching (Caterpillar_FlinchBack)
    a4 : 4 dying (Caterpillar_DieAndShrink)
    a7 : 7 gliding to a sent pose (Caterpillar_GlideToSentPose)
    [*] --> a0
    a0 --> a6 : Caterpillar_Init
    a0 --> a4 : Caterpillar_Init
    a6 --> a1 : Caterpillar_ChooseNext
    a2 --> a1 : Caterpillar_ChooseNext
    a3 --> a1 : Caterpillar_ChooseNext
    any --> a1 : Caterpillar_ChooseMoveStep
    any --> a4 : a hit, Caterpillar_TakeHit
    any --> a7 : Caterpillar_BeginGlide
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

In File 1 a hit always starts action 4: `Caterpillar_TakeHit` takes the damage and starts the
dying action. What starts File 1's actions 2, 3 and 5 is in code that has no C yet.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It waits out of sight | 6 | `Caterpillar_WaitAndDropIn` | It hangs hidden until its enemy set is let loose, waits out its delay, then drops to the floor, lands and starts moving about. |
| It wanders | 1, step 0 | `Caterpillar_IdleStep` | It idles until its timer runs out. |
| It wanders | 1, step 2 | `Caterpillar_CrawlAlongRoute` | It crawls along its route for 4 to 10 seconds, and stops within 30 units of its target. |
| It attacks | 2 | `Caterpillar_SpitShot` | It spits at a near target. |
| It is hurt | 3 | `Caterpillar_FlinchBack` | It flinches from a hit and slides back, then picks what to do next. |
| It dies | 4 | `Caterpillar_DieAndShrink` | It dies; its room record marks it dead (health -1). |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gCaterpillarActions` in `src/game/enemies/caterpillar/step_tables_f1.c`; File 2: `D_0073C5D0` in `src/game/enemies/caterpillar/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Caterpillar_Init` | `Caterpillar_Enter` | File 1: Action 0: sets the giant caterpillar up when it comes into the room. File 2: Action 0 (set up): runs the current step (the step table jtbl_249FB0, still in asm). |
| 1 (0x1) | `Caterpillar_RunMoveAction` | `Caterpillar_RunMoveActionF2` | File 1: Action 1 (moving about). File 2: Action 1 (moving about): runs the current step (step_tables_f2.c, jtbl_0073C600). |
| 2 (0x2) | `Caterpillar_SpitShot` | `Caterpillar_Attack` | File 1: Action 2: the caterpillar spits at a near target. File 2: Action 2 (attack): runs the current step (step_tables_f2.c, jtbl_0073C630). |
| 3 (0x3) | `Caterpillar_FlinchBack` | `Caterpillar_RunHurtAction` | File 1: Action 3: the caterpillar flinches from a hit (motion 6) and slides back from the blow, then picks what to do next. File 2: Action 3 (hurt): marks its room record (0x10: the set's timer runs), keeps who hit it, and runs the current step (step_tables_f2.c, jtbl_0073C660). |
| 4 (0x4) | `Caterpillar_DieAndShrink` | `Caterpillar_Die` | File 1: Action 4: the caterpillar dies. File 2: Action 4: the caterpillar dies. |
| 5 (0x5) | `Caterpillar_RunCrawlAction` | `func_0069C690` | Action 5 (crawl at its target): runs the current step. (File 2: no C yet) |
| 6 (0x6) | `Caterpillar_WaitAndDropIn` | `Caterpillar_RunAppearAction` | File 1: Action 6: the caterpillar hangs hidden until its set is let loose, waits out its delay, then drops to the floor, lands (motion 15) and starts moving about. File 2: Action 6 (hang hidden, then appear): runs the current step. |
| 7 (0x7) | `Caterpillar_GlideToSentPose` | same | Action 7: online, the caterpillar glides to the pose another player's machine sent, over 20 frames, playing its crawl motion. |
| 8 (0x8) | nil (no row) | `Caterpillar_Hide` | Action 8: the caterpillar is hidden and out of play: not drawn, not moved, nothing can hit it. |

### The steps of action 1

Source: File 1: `gCaterpillarMoveSteps` in `src/game/enemies/caterpillar/step_tables_f1.c`; File 2: `jtbl_0073C600` in `src/game/enemies/caterpillar/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `Caterpillar_IdleStep` | `func_006994C0` | Action 1, step 0: the caterpillar idles until its timer runs out, then picks what to do next. (File 2: no C yet) |
| 1 (0x1) | `Caterpillar_PlayMotionChain` | `func_00699BD0` | Action 1, step 1: the caterpillar plays a short chain of motions, one after the other, then picks what to do next. (File 2: no C yet) |
| 2 (0x2) | `Caterpillar_CrawlAlongRoute` | `Caterpillar_ChaseTarget` | File 1: Action 1, step 2: the caterpillar crawls along its route (motion 4) toward its goal for 4 to 10 seconds, and stops when it gets within 30 of its target. File 2: Action 1, step 2: the caterpillar crawls after its target. |
| 3 (0x3) | `Caterpillar_WaitCrawlAndRest` | `Caterpillar_ClimbAway` | File 1: Action 1, step 3: the caterpillar idles for a while, crawls along its route toward its goal, and rests again when it gets within 30 of its target. File 2: Action 1, steps 3 and 4: the caterpillar climbs up and away. |
| 4 (0x4) | nil (no row) | `Caterpillar_ClimbAway` | Action 1, steps 3 and 4: the caterpillar climbs up and away. |
| 5 (0x5) | nil (no row) | `func_0069B1C0` | no C yet |
| 6 (0x6) | nil (no row) | `func_0069B530` | no C yet |
| 7 (0x7) | nil (no row) | `Caterpillar_WaitThenRaise` | Action 1, step 7: the caterpillar waits two seconds in motion 3, then rears up (motion 4) and picks its next move. |
| 8 (0x8) | nil (no row) | `Caterpillar_CrawlFarAlongRoute` | Action 1, step 8: after it climbed away, the caterpillar crawls a long way along its route, point to point, turning on the spot when the next point is not ahead. |

### The steps of action 2

Source: File 2: `jtbl_0073C630` in `src/game/enemies/caterpillar/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | nil (no row) | `Caterpillar_AttackSingle` | Action 2, steps 0 and 1: a single blow (step 0 motion 0xD, step 1 motion 0x12). |
| 1 (0x1) | nil (no row) | `Caterpillar_AttackSingle` | Action 2, steps 0 and 1: a single blow (step 0 motion 0xD, step 1 motion 0x12). |
| 2 (0x2) | nil (no row) | `func_0069D0D0` | no C yet |
| 3 (0x3) | nil (no row) | `func_0069D500` | no C yet |
| 4 (0x4) | nil (no row) | `Caterpillar_LungeAttack` | Action 2, step 4: a lunge. |
| 5 (0x5) | nil (no row) | `Caterpillar_AttackDouble` | Action 2, steps 5 and 6: a double blow, motion 0xD then 0x12 (step 6 the other way round). |
| 6 (0x6) | nil (no row) | `Caterpillar_AttackDouble` | Action 2, steps 5 and 6: a double blow, motion 0xD then 0x12 (step 6 the other way round). |
| 7 (0x7) | nil (no row) | `func_0069CDF0` | no C yet |
| 8 (0x8) | nil (no row) | `func_0069CDF0` | no C yet |

### The steps of action 3

Source: File 2: `jtbl_0073C660` in `src/game/enemies/caterpillar/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | nil (no row) | `Caterpillar_NoHurtStep` | Action 3, step 0: does nothing (a hurt step that is never filled in). |
| 1 (0x1) | nil (no row) | `Caterpillar_ReactToHit` | Action 3, steps 1 and 2: the caterpillar reacts to a hit (motion 0x16). |
| 2 (0x2) | nil (no row) | `Caterpillar_ReactToHit` | Action 3, steps 1 and 2: the caterpillar reacts to a hit (motion 0x16). |
| 3 (0x3) | nil (no row) | `Caterpillar_KnockedDown` | Action 3, step 3: the caterpillar is knocked down. |
| 4 (0x4) | nil (no row) | `func_0069DD90` | no C yet |

## Still to find out

- No respawn step was found for the caterpillar.
- File 2's actions 0, 5 and some steps have no C yet (see the tables).
