# The giant spider

The giant spider is enemy type 7 (Capcom's e07, `ENEMY_GIANT_SPIDER`; see [VALUES.md](../VALUES.md)),
in both games. Its code is in `src/game/enemies/giant_spider/`. It walks on floors, walls and ceilings.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The picture follows File 1. File 2 has the same five actions and the same steps.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (GiantSpider_Init)
    a1 : 1 moving on a surface (GiantSpider_Move)
    a2 : 2 attacking (GiantSpider_Attack)
    a3 : 3 hurt (GiantSpider_Hurt)
    a4 : 4 falling and getting up (GiantSpider_Down)
    [*] --> a0
    any --> a1 : GiantSpider_ChooseAction, GiantSpider_StartRandomIdle
    any --> a2 : GiantSpider_ChooseAction
    any --> a3 : a hit, Spider_TakeHit, GiantSpider_StartHitReaction
    any --> a4 : GiantSpider_StartDownAfterHit
    a1 --> a4 : GiantSpider_DropToFloor, step 5
    a3 --> a2 : GiantSpider_Flinch, step 1
    a3 --> a4 : finish_drop, step 1 or 2
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

`GiantSpider_Init` (action 0) has no C yet, so the picture cannot show where it goes first.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It wanders | 1, step 0 or 1 | `GiantSpider_IdleStep, GiantSpider_WalkAboutStep` | It plays its idle motion and counts down its wait, or walks about. |
| It notices you | 1 | `GiantSpider_ChooseAction` | It picks its next move from your distance and angle and the surface it clings to: chase, bite, lunge, or turn to face you first. |
| It chases you | 1, step 4 | `GiantSpider_ChaseStep` | It walks after you, turning at most a fixed angle a frame; a blocked path ahead sends it to step 6 (dropping to the floor). |
| It attacks | 2, steps 0 to 3 | `GiantSpider_SpitStep, GiantSpider_BiteStep` | It spits a shot at you at frame 16 of its motion (step 0), leaps (step 1), spits slowly (step 2) or bites (step 3). |
| It is hurt | 3 | `Spider_TakeHit` | It takes the damage, lets go of anyone it holds, plays its sound and flinches or is knocked down. |
| It goes down | 4, step 0 | `GiantSpider_FallDownStep` | It goes down, then lies there (step 1) or is dead (step 2). |
| It gets up | 4, step 1 | `GiantSpider_GetUpStep` | It gets up, with its health full again if it had none. |
| It dies | 4, step 2 | `GiantSpider_DieStep` | It plays its fall, then stays down for good. |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `D_006FD0C0` in `src/game/enemies/giant_spider/step_tables_f1.c`; File 2: `D_0073E030` in `src/game/enemies/giant_spider/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantSpider_Init` | `func_006ACEC0` | no C yet |
| 1 (0x1) | `GiantSpider_Move` | same | Action 1, moving about: updates how interested the spider is in each player, looks for a target in steps 3 to 6, and runs the step it is in. |
| 2 (0x2) | `GiantSpider_Attack` | same | Action 2, attacking: runs the attack step the spider is in. |
| 3 (0x3) | `GiantSpider_Hurt` | same | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (not known what it is for) and runs the hurt step it is in. |
| 4 (0x4) | `GiantSpider_Down` | same | Action 4, being down: lets go of what it held on to and runs the step it is in. |

### The steps of action 1

Source: File 1: `D_006FD0E0` in `src/game/enemies/giant_spider/step_tables_f1.c`; File 2: `D_0073E050` in `src/game/enemies/giant_spider/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantSpider_IdleStep` | same | Plays its idle motion and counts down its wait; when a target appears or the wait ends it picks its next action. |
| 1 (0x1) | `GiantSpider_WalkAboutStep` | same | Action 1, step 1: walks about, steering clear of walls, until its wait is over (then it picks a new step), it sees a target, or a wall close by makes it turn (step 2) or jump down (step 6). |
| 2 (0x2) | `GiantSpider_TurnInPlaceStep` | same | Plays a turning motion and turns the spider on the spot, to the side its variant says, until the wait ends; then it chooses its next action. |
| 3 (0x3) | `GiantSpider_StandStep` | same | Action 1, step 3: stands still until its wait is over, then picks its next action. |
| 4 (0x4) | `GiantSpider_ChaseStep` | same | Action 1, step 4: chases its target with its walking motion, turning at most a fixed angle a frame, until the wait ends or the target is near enough; a blocked path ahead sends it to action 1, step 6. |
| 5 (0x5) | `GiantSpider_TurnToTargetStep` | same | Action 1, step 5: turns on the spot toward its target until it nearly faces it or its wait ends. |
| 6 (0x6) | `GiantSpider_DropToFloor` | same | The spider falls from the surface it clings to to the floor and lands, then chooses what to do next, or goes to its death action when it has no health left. |
| 7 (0x7) | `GiantSpider_TurnOntoSurface` | same | Plays the turn onto another surface, then goes back to what the spider was doing, now standing on the new surface. |
| 8 (0x8) | `GiantSpider_SlideBackStep` | same | Slides the spider back to the position and heading it saved, over 20 frames, while it plays its walking motion; then goes back to its saved action. |

### The steps of action 2

Source: File 1: `jtbl_006FD110` in `src/game/enemies/giant_spider/step_tables_f1.c`; File 2: `jtbl_006FD110` in `src/game/enemies/giant_spider/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantSpider_SpitStep` | same | While it has a target, plays one motion and at frame 16 spits a shot at the target; then chooses its next action. |
| 1 (0x1) | `GiantSpider_LeapAtTargetStep` | same | Leaps at its target: plays the jump motion with a hit zone, falls under its own weight when high above the floor, and chooses its next move when it lands. |
| 2 (0x2) | `GiantSpider_SpitSlowStep` | same | While it has a target, plays one motion and at frame 30 spits a shot at the target; then chooses its next action. |
| 3 (0x3) | `GiantSpider_BiteStep` | same | While it has a target, bites: plays the bite motion with a hit zone, then chooses its next action. |

### The steps of action 3

Source: File 1: `jtbl_006FD120` in `src/game/enemies/giant_spider/step_tables_f1.c`; File 2: `jtbl_0073E090` in `src/game/enemies/giant_spider/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantSpider_Flinch` | same | Action 3, step 0: flinches from a hit (motion 0xD). |
| 1 (0x1) | `GiantSpider_JumpOffSurfaceStep` | same | Jumps off the surface it clings to in an arc, hangs for a moment, then falls. |
| 2 (0x2) | `GiantSpider_Drop` | same | Drops from the surface the spider clings to and falls, faster every frame. |

### The steps of action 4

Source: File 1: `jtbl_006FD130` in `src/game/enemies/giant_spider/step_tables_f1.c`; File 2: `jtbl_0073E0A0` in `src/game/enemies/giant_spider/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GiantSpider_FallDownStep` | same | Action 4, step 0: goes down with motion 0xF, then lies there (step 1) or is dead (step 2). |
| 1 (0x1) | `GiantSpider_GetUpStep` | same | Action 4, step 1: gets up (with its health full again if it had none), then picks its next action. |
| 2 (0x2) | `GiantSpider_DieStep` | same | Action 4, step 2: dies: plays its fall, then stays down for good. |
| 3 (0x3) | `GiantSpider_StaggerStep` | same | Plays a stagger motion, then goes down (action 4, step 4 or 5, by its health) when it ends. |
| 4 (0x4) | `GiantSpider_GetUpOtherSideStep` | same | Action 4, step 4: gets up from the other side (with its health full again if it had none), then picks its next action. |
| 5 (0x5) | `GiantSpider_DieOtherSideStep` | same | Action 4, step 5: dies on the other side: plays its fall, then stays down for good. |

## Still to find out

- No respawn step was found for the giant spider: its dying step keeps it down for good.
