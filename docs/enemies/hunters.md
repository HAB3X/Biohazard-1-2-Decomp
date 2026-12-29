# The hunters (alpha hunter and gamma hunter)

Two enemy types share the name hunter. The **alpha hunter** is enemy type 22 (Capcom's e22,
`ENEMY_ALPHA_HUNTER`) and the **gamma hunter** is type 23 (e23, `ENEMY_GAMMA_HUNTER`; see [VALUES.md](../VALUES.md)).
Both are in both games, with their own code: `src/game/enemies/alpha_hunter/` and `src/game/enemies/gamma_hunter/`.
This page covers the alpha hunter first, then the gamma hunter.

An enemy's **action** is the number in its `act[0]` field and its **step** the number in `act[1]` (see
[FOLLOW_ONE_ENEMY.md](../FOLLOW_ONE_ENEMY.md) and [FIELDS.md](../FIELDS.md)). Each frame the game runs the function in
row `act[0]` of the enemy's action table, and most actions then run the function in row `act[1]` of that action's
step table. Changing those numbers is how the enemy goes from one thing to the next.

## Its life in one picture

The alpha hunter, File 1. File 2 has the same eleven actions.

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (AlphaHunter_Init)
    a5 : 5 hidden (AlphaHunter_RunHiddenAction)
    a1 : 1 moving (AlphaHunter_RunMoveAction)
    a2 : 2 attacking (AlphaHunter_RunAttackAction)
    a3 : 3 hurt (AlphaHunter_RunHurtAction)
    a4 : 4 down (AlphaHunter_RunDownAction)
    a10 : 10 reset (AlphaHunter_RunResetAction)
    [*] --> a0
    a0 --> a1 : AlphaHunter_Init
    a0 --> a4 : AlphaHunter_Init
    a0 --> a5 : AlphaHunter_Init
    any --> a1 : AlphaHunter_ChooseNextAction, AlphaHunter_StartChase
    any --> a2 : AlphaHunter_TryStartAttack
    any --> a3 : a hit, AlphaHunter_StartHurt
    any --> a4 : AlphaHunter_StartDown
    a2 --> a1 : AlphaHunter_AttackWeakTarget, step 2
    a3 --> a4 : AlphaHunter_FallAfterHit
    a4 --> a1 : AlphaHunter_GetUpPosture1, AlphaHunter_GetUpPosture2
    a4 --> a10 : AlphaHunter_FadeOutAndRelocate
```

How to read the picture: each box is one action, with its number and the File 1 function that runs it. An arrow
is a change of action that the code makes, and its label names the function that makes it (with the step it starts,
where the code gives one). Arrows from "any action" come from functions that can run whatever the enemy is doing,
such as the one that takes a hit. The picture leaves out the changes inside one action (from step to step).

Action 7 (`AlphaHunter_RunEntranceAction`, File 1: coming in by a door) and the unused actions 6,
8 and 9 are left out of the picture; the code our search covers does not show what starts action 7 in File 1.

## Its life step by step

Each row is one moment of its life, in the order a player meets them, with where it is in the code. The numbers are File 1's; the tables below give File 2's.

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It waits out of sight | 5, steps 0 and 1 | `AlphaHunter_Hide` | It is hidden: not drawn, not put on the floor, and nothing can hit it. |
| It wanders | 1, step 0 or 1 | `AlphaHunter_Idle, AlphaHunter_Roam` | It plays one of two idle motions at random, or roams. |
| It notices you | 1, step 2 | `AlphaHunter_StandAndAim` | It stands and aims at its target (the step's name). |
| It chases you | 1, step 3 | `AlphaHunter_ChaseTarget` | It chases its target; `AlphaHunter_ChooseNextAction` keeps it idling or roaming while its score for the target is below 250. |
| It attacks | 2, steps 0 to 5 | `AlphaHunter_TryStartAttack` | It slashes or pounces. The close slash (step 0) is fatal when the target is at a quarter of its health or less. |
| It is hurt | 3 | `AlphaHunter_StartHurt` | It flinches, staggers or hops back; step 3 when it is in the air, else by the kind of hit. |
| It goes down | 3, step 4, then 4 | `AlphaHunter_FallAfterHit` | It falls from the hit, then lies down (action 4). |
| It gets up | 4, step 1 or 3 | `AlphaHunter_GetUpPosture2, AlphaHunter_GetUpPosture1` | It gets up and goes back to moving about. |
| It dies and comes back | 4, step 4 | `AlphaHunter_FadeOutAndRelocate` | It fades out and is moved, then runs action 10 (reset). |

## Every action and step

These tables are made from the enemy's step tables in the code; each row number is the number the game keeps in `act[0]` or `act[1]`. The last column is the first sentence of each function's opening comment. "Same" is the same function in both games; "no C yet" is a function nobody has turned into C, so it has no comment; "nil (no row)" is a row that game's table does not have.

### The actions

Source: File 1: `gAlphaHunterActions` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterActions` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_Init` | `AlphaHunter_InitF2` | File 1: Written this way so it rebuilds the original exactly; the game plays the same. File 2: Sets the alpha hunter up in File 2: as File 1's AlphaHunter_Init, but it starts off the floor and settles on it only when it starts idling, sets two more bytes of its work block (3 at 0x71, 0xC at 0x83), and a hidden hunter skips its root motion. |
| 1 (0x1) | `AlphaHunter_RunMoveAction` | `AlphaHunter_RunMoveActionF2` | File 1: Action 1: looks for its target and runs the step. File 2: Action 1: looks for its target and runs the step. |
| 2 (0x2) | `AlphaHunter_RunAttackAction` | `AlphaHunter_RunAttackActionF2` | File 1: Action 2, attacking: runs its current step (gAlphaHunterAttackSteps). File 2: Action 2 (attack), File 2: sets the unknown state byte to 1 (unknowns.tsv) and runs the current step. |
| 3 (0x3) | `AlphaHunter_RunHurtAction` | `AlphaHunter_RunHurtActionF2` | File 1: Action 3, hurt: marks its enemy set as hit (bit 0x10 of the set's dead byte) and runs its current step (gAlphaHunterHurtSteps). File 2: Marks its enemy set as hit, clears the state byte and runs the current step. |
| 4 (0x4) | `AlphaHunter_RunDownAction` | `AlphaHunter_RunDownActionF2` | File 1: Action 4, down: runs its current step (gAlphaHunterDownSteps). File 2: Action 4 (down): clears its state byte and runs the step. |
| 5 (0x5) | `AlphaHunter_RunHiddenAction` | `AlphaHunter_RunHiddenActionF2` | File 1: Action 5, hidden: runs its current step (gAlphaHunterHiddenSteps). File 2: Clears the state byte and runs the current step. |
| 6 (0x6) | `AlphaHunter_UnusedAction` | `AlphaHunter_UnusedActionF2` | File 1: Actions 6, 8 and 9. File 2: Actions 6, 8 and 9. |
| 7 (0x7) | `AlphaHunter_RunEntranceAction` | `func_005EEB50` | Action 7, coming into the room: runs its current step (gAlphaHunterEntranceSteps). (File 2: no C yet) |
| 8 (0x8) | `AlphaHunter_UnusedAction` | `AlphaHunter_UnusedActionF2` | File 1: Actions 6, 8 and 9. File 2: Actions 6, 8 and 9. |
| 9 (0x9) | `AlphaHunter_UnusedAction` | `AlphaHunter_UnusedActionF2` | File 1: Actions 6, 8 and 9. File 2: Actions 6, 8 and 9. |
| 10 (0xA) | `AlphaHunter_RunResetAction` | `AlphaHunter_RunResetActionF2` | File 1: Action 10, reset: runs its current step. File 2: Action 10 (reset): clears the actor's state byte (what it records is unknown, see unknowns.tsv) and runs the current step. |

### The steps of action 1

Source: File 1: `gAlphaHunterMoveSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterMoveSteps` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_Idle` | `AlphaHunter_IdleF2` | File 1: Sets a wait and starts one of two idle motions at random. File 2: Action 1, step 0. |
| 1 (0x1) | `AlphaHunter_Roam` | same | Action 1, step 1. |
| 2 (0x2) | `AlphaHunter_StandAndAim` | `AlphaHunter_StandAndAimF2` | File 1: Action 1, step 2. File 2: File 2's copy of AlphaHunter_StandAndAim: stands and aims at its target, and picks its next action when its timer runs out. |
| 3 (0x3) | `AlphaHunter_ChaseTarget` | same | Action 1, step 3. |
| 4 (0x4) | `AlphaHunter_ApproachTarget` | same | Action 1, step 4. |
| 5 (0x5) | `AlphaHunter_RunAfterTarget` | `AlphaHunter_RunAfterTargetF2` | File 1: Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame. File 2: Action 1, step 5. |
| 6 (0x6) | `AlphaHunter_HopForward` | `func_005EAFE0` | Action 1, step 6. (File 2: no C yet) |
| 7 (0x7) | `AlphaHunter_BackHop` | `func_005EB2D0` | Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the floor, plays landing motion 5, and chooses its next target action. (File 2: no C yet) |
| 8 (0x8) | `AlphaHunter_BackAwayStep` | same | Action 1, step 8: the alpha hunter backs away from its target, five units a frame, turning to keep facing it, and drips blood as it goes. |
| 9 (0x9) | `AlphaHunter_PlayMotion6ThenChoose` | same | Step 9 of action 1: plays motion 6, then chooses its next action when the motion ends. |
| 10 (0xA) | `AlphaHunter_WaitAndWatch` | same | Step 10 of action 1: starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer. |
| 11 (0xB) | `AlphaHunter_GlideToSentPose` | same | Glides the actor to its stored position and yaw over 20 frames with motion 1 or 3, then restores its saved action and timers. |
| 12 (0xC) | `AlphaHunter_TurnInPlaceStep` | nil (no row) | Action 1, step 12: the alpha hunter stands still for 30 frames, turns round (motion 0x1C), and starts over, so it keeps looking about. |

### The steps of action 2

Source: File 1: `gAlphaHunterAttackSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterAttackSteps` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_AttackWeakTarget` | `AlphaHunter_AttackWeakTargetF2` | File 1: Action 2, step 0: the close attack at a target on a quarter of its health or less. File 2: Action 2 (attack), step 0: step 0 picks the heading to the target and starts attack motion 0x12, step 1 turns toward it between frames 6 and 15, step 2 waits for the animation and starts action 1 step 2. |
| 1 (0x1) | `AlphaHunter_MidRangeAttack` | same | Action 2 (attack), step 1, one of the 150-range attacks AlphaHunter_TryStartAttack picks: turns to its target, with a half turn (motion 0x1C) first when the target is far behind, then attacks in motion 0x13 and chooses what to do next. |
| 2 (0x2) | `AlphaHunter_TrackingAttack` | `AlphaHunter_TrackingAttackF2` | File 1: Action 2 (attack), step 2: the 200-range attack, used when the hunter or its target is low on health. File 2: Action 2 (attack), step 2: as step 1 with attack motion 0x14, turning between frames 154 and 172. |
| 3 (0x3) | `AlphaHunter_AttackUnarmedTarget` | same | Action 2 (attack), step 3: the 150-range attack at a target with nothing in its hands (or picked at random). |
| 4 (0x4) | `AlphaHunter_TurnAndPounce` | `func_005EBF50` | Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and motion finish, plays recovery motion 0x17, and picks its next action. (File 2: no C yet) |
| 5 (0x5) | `AlphaHunter_CloseAttack` | same | Action 2 (attack), step 5: the close attack (target within 100, above a quarter health). |

### The steps of action 3

Source: File 1: `gAlphaHunterHurtSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterHurtSteps` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_Flinch` | `AlphaHunter_FlinchF2` | File 1: Action 3, step 0: the alpha hunter flinches from a hit, then goes for a target within 250 units or goes back to idling or roaming. File 2: Plays motion 9 when a flag is set, else one of motions 6 to 8 at random; when it ends, picks the next action, or idles or roams when it has no target. |
| 1 (0x1) | `AlphaHunter_StaggerFromHit` | same | Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks the next action. |
| 2 (0x2) | `AlphaHunter_FallThenGoDown` | `func_005EC680` | Action 3, step 2. (File 2: no C yet) |
| 3 (0x3) | `AlphaHunter_HopFromHit` | same | Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind (hitWhere), and hops away from them at 5 units a frame, backward or forward, with an upward speed of 12 (motion 0x1A or 0x1B). |
| 4 (0x4) | `AlphaHunter_FallAfterHit` | same | Action 3, step 4: the alpha hunter falls from a hit (motion 0xC, or 0xD by where the hit landed), then is down. |
| 5 (0x5) | `AlphaHunter_KnockedDown` | `AlphaHunter_KnockedDownF2` | File 1: Starts motion 0x1D, then goes to action 4: step 4 when a flag byte of its enemy set is 1, else step 2. File 2: Step handler: step 0 starts motion 0x1D; step 1 does a per-frame check after frame 100 while its aiming is on and starts motion 0x22 when the animation ends; step 2 plays it out and goes to action 4, step 4 when its set is set to keep it dead and step 2 otherwise. |
| 6 (0x6) | `AlphaHunter_FallAfterStrongHit` | `func_005ECEB0` | Action 3, step 6: the alpha hunter falls from a strong hit (motion 0x1E, or 0x1D by where the hit landed); players do not aim at it. (File 2: no C yet) |
| 7 (0x7) | `AlphaHunter_HopFromHitThenKnockDown` | `func_005ED090` | Step 7 of the hurt action: the same hop, kept from being hit again (enemyFlags bit 0), ending in step 5 of the hurt action (AlphaHunter_KnockedDown). (File 2: no C yet) |
| 8 (0x8) | `AlphaHunter_RecoilThenRecoverOrDie` | same | Action 3 (hurt), the step after the stagger: plays the recoil motion 0xA or 0xB that AlphaHunter_StaggerFromHit picked, then goes to action 4 if dead and back to chasing its target if not. |
| 9 (0x9) | `AlphaHunter_ResumeChase` | `AlphaHunter_ResumeChaseF2` | File 1: Action 3, step 9. File 2: Goes back to its target: action 1, step 3. |

### The steps of action 4

Source: File 1: `gAlphaHunterDownSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterDownSteps` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_LieDownPosture2` | `AlphaHunter_LieDownPosture2F2` | File 1: Action 4, step 0: the alpha hunter lies on the floor in pose 2 (motion 0xF, held on its first frame). File 2: Lying step with posture 2: step 0 plays motion 0xF; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and goes to action 4, step 1; step 3 plays motion 0xF again. |
| 1 (0x1) | `AlphaHunter_GetUpPosture2` | `AlphaHunter_GetUpPosture2F2` | File 1: Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the actor to action 1, step 0. File 2: Step handler: step 0 sets its posture to 2, switches off its set's timer in gEnemySetTimer and starts motion 0xF, then 0x10 over it; step 1 returns to action 1 when the animation ends. |
| 2 (0x2) | `AlphaHunter_LieDownPosture1` | `AlphaHunter_LieDownPosture1F2` | File 1: Action 4, step 2: as AlphaHunter_LieDownPosture2, lying in pose 1 (motion 0xE); it gets up by step 3. File 2: Lying step with posture 1: step 0 plays motion 0xE; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and goes to action 4, step 3; step 3 plays motion 0xE again. |
| 3 (0x3) | `AlphaHunter_GetUpPosture1` | `AlphaHunter_GetUpPosture1F2` | File 1: The same with motions 0xE and 0x11, with posture 1 instead of 2. File 2: The same step handler with posture 1 and motions 0xE and 0x11. |
| 4 (0x4) | `AlphaHunter_FadeOutAndRelocate` | same | Action 4, step 4. |

### The steps of action 5

Source: File 1: `gAlphaHunterHiddenSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`; File 2: `gAlphaHunterHiddenSteps` in `src/game/enemies/alpha_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_Hide` | `AlphaHunter_HideF2` | File 1: Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor, and nothing can hit it. File 2: Hides the actor and sets its flags. |
| 1 (0x1) | `AlphaHunter_Hide` | `AlphaHunter_HideF2` | File 1: Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor, and nothing can hit it. File 2: Hides the actor and sets its flags. |
| 2 (0x2) | `AlphaHunter_AppearAfterDelay` | same | Action 10, step 2. |
| 3 (0x3) | `AlphaHunter_WaitForEventFlag` | same | Action 10, step 3. |
| 4 (0x4) | `AlphaHunter_RiseAndDropIn` | same | Waits for its enemy set to trigger and its start delay to expire, rises upward while playing motion 4, leaps forward along its facing direction, and lands with motion 5. |
| 5 (0x5) | nil (no row) | `func_005EE6E0` | no C yet |
| 6 (0x6) | nil (no row) | `AlphaHunter_WaitForSetThenIdle` | Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay in seconds, then plays out the animation and chooses an idle or roam state. |

### The steps of action 7

Source: File 1: `gAlphaHunterEntranceSteps` in `src/game/enemies/alpha_hunter/step_tables_f1.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `AlphaHunter_StepDoor` | nil (no row) | Action 7, step 0: the alpha hunter stands at its door and comes in when the door allows. |
| 1 (0x1) | `AlphaHunter_AppearAtStoredPlace` | nil (no row) | Appears at its stored place and heading, plays motion 1 for 30 frames, then idles or roams. |
| 2 (0x2) | `AlphaHunter_EntranceStep2` | nil (no row) | Action 7, step 2. |
| 3 (0x3) | `AlphaHunter_StepLinkedDoor` | nil (no row) | Action 7, step 3: the alpha hunter comes in by a linked door. |

## The gamma hunter

The gamma hunter (type 23) swims as well as walks: several of its steps check whether it is in water.
Its set-up function (action 0) has no C in File 2, and the picture shows no arrow out of it. The picture follows File 1;
File 2 has the same five actions.

### Its life in one picture

```mermaid
stateDiagram-v2
    any : any action
    a0 : 0 set up (GammaHunter_Init)
    a1 : 1 moving (GammaHunter_Move)
    a2 : 2 attacking (GammaHunter_Attack)
    a3 : 3 hurt (GammaHunter_Hurt)
    a4 : 4 down (GammaHunter_Down)
    [*] --> a0
    any --> a1 : GammaHunter_ChooseAction, GammaHunter_StartMoving
    any --> a2 : GammaHunter_ChooseAction
    any --> a3 : a hit, GammaHunter_TakeHit
    any --> a4 : GammaHunter_TakeHit
    a2 --> a1 : GammaHunter_GrabAttackStep and others, step 3
    a2 --> a3 : GammaHunter_StepSwallowPull, step 2
    a2 --> a4 : GammaHunter_GrabSwallowFront, step 1
    a3 --> a4 : GammaHunter_FinishFall
```

### Its life step by step

| Moment | Action, step | Function | What the player sees |
|---|---|---|---|
| It wanders | 1, step 0 or 1 | `GammaHunter_IdleCycle, GammaHunter_WalkRoute` | It idles, cycling between its idle motions until it picks a target, or walks its route. |
| It notices you | 1 | `GammaHunter_ChooseAction` | It picks its next action: idles when you interest it too little, else walks on or attacks, turning first when you are well to the side. |
| It chases you | 1, step 4 | `GammaHunter_ChaseTarget` | It follows you along the route nodes (motion 6, or 5 in water) until it is within 120 units. |
| It attacks | 2, steps 0 to 7 | `GammaHunter_Attack` | It grabs and swallows, lunges from the water, attacks from behind or swipes (the steps' names). |
| It is hurt | 3 | `GammaHunter_TakeHit` | It takes the damage and flinches, or is knocked back. |
| It goes down | 3, step 2 | `GammaHunter_FinishFall` | It falls; the motion depends on the side of the hit and whether it is in water. |
| It gets up | 4, step 4 | `GammaHunter_GetUpStep` | It gets up, with its health full again if it had none, and picks its next action. |
| It dies | 4, step 5 | `GammaHunter_DieStep` | Its health becomes 0, it falls, then lies still (action 4, step 3). |

### Every action and step of the gamma hunter

#### The actions

Source: File 1: `gGammaHunterActions` in `src/game/enemies/gamma_hunter/step_tables_f1.c`; File 2: `D_00718440` in `src/game/enemies/gamma_hunter/step_tables_f2.c`.

| Action (act[0]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GammaHunter_Init` | `func_0057E910` | Action 0: sets a gamma hunter up. (File 2: no C yet) |
| 1 (0x1) | `GammaHunter_Move` | same | Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in. |
| 2 (0x2) | `GammaHunter_Attack` | same | Action 2: runs the attack step the gamma hunter is in. |
| 3 (0x3) | `GammaHunter_Hurt` | same | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (not known what it is for) and runs the hurt step it is in. |
| 4 (0x4) | `GammaHunter_Down` | same | Action 4, being down: runs the step the downed gamma hunter is in. |

#### The steps of action 1

Source: File 1: `D_006D6250` in `src/game/enemies/gamma_hunter/step_tables_f1.c`; File 2: `D_00718460` in `src/game/enemies/gamma_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GammaHunter_IdleCycle` | same | Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count runs out or it picks a target. |
| 1 (0x1) | `GammaHunter_WalkRoute` | same | Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its water flag changes, or it touches a wall when the room has no routes. |
| 2 (0x2) | `GammaHunter_TurnInPlaceStep` | same | Action 1, step 2: turns on the spot to one side, with the motion for that side and way of moving, until its wait ends (then it idles) or it finds a target. |
| 3 (0x3) | `GammaHunter_IdleStep` | same | Action 1, step 3: idles (with the treading-water motion when it is in water) and, when the motion ends, chooses its next action toward its target. |
| 4 (0x4) | `GammaHunter_ChaseTarget` | same | Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes within 120 units, or its water flag changes. |
| 5 (0x5) | `GammaHunter_SideStepTurnStep` | same | Action 1, step 5: turns toward its target with a side-step motion (which one depends on water and on the side the target is on) until its wait ends or the target is nearly ahead, then returns to the step saved in act[3]. |
| 6 (0x6) | `GammaHunter_LeapStep` | same | Action 1, steps 6 and 7 (File 2: one of them): leaps. |
| 7 (0x7) | `GammaHunter_LeapStep` | `GammaHunter_GlideToSavedSpot` | Action 1, steps 6 and 7 (File 2: one of them): leaps. (File 2: no description yet) |
| 8 (0x8) | `GammaHunter_GlideToSavedSpot` | nil (no row) | no description yet |

#### The steps of action 2

Source: File 1: `jtbl_006D6280` in `src/game/enemies/gamma_hunter/step_tables_f1.c`; File 2: `jtbl_006D6280` in `src/game/enemies/gamma_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GammaHunter_LeapAttackStep` | same | While it has a target, turns to face it and leaps up at it in one motion, the leap stretched to the height of the target's head (at most 2.5 times); then goes back to action 1, step 3. |
| 1 (0x1) | `GammaHunter_LungeFromWaterStep` | `GammaHunter_LungeFromWaterStepF2` | File 1: Action 2, step 1: lunges out of the water at its target. File 2: Action 2, step 1: the gamma hunter lunges out of the water. |
| 2 (0x2) | `GammaHunter_StepSwallowPull` | same | Action 2, step 2. |
| 3 (0x3) | `GammaHunter_GrabAttackStep` | same | Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back to idling, and when the target answers the grab it takes the target and goes to action 2, step 4. |
| 4 (0x4) | `GammaHunter_GrabSwallowFront` | same | no description yet |
| 5 (0x5) | `GammaHunter_GrabAttackOtherStep` | same | Action 2, step 5: the same grab as step 3 with another motion and sound; when the target answers it takes the target and goes to action 2, step 6. |
| 6 (0x6) | `GammaHunter_GrabSwallowJump` | same | no description yet |
| 7 (0x7) | `GammaHunter_SwipeStep` | same | Action 2, step 7: swipes at the target with one attack motion and its hit sound, then goes back to action 1, step 3. |

#### The steps of action 3

Source: File 1: `jtbl_006D62A0` in `src/game/enemies/gamma_hunter/step_tables_f1.c`; File 2: `jtbl_006D62A0` in `src/game/enemies/gamma_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GammaHunter_Flinch` | same | Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action. |
| 1 (0x1) | `GammaHunter_FlinchBySide` | same | Action 3, step 1: flinches with one of four motions, chosen by whether it is in water and by the side the hit came from, then chooses its next action. |
| 2 (0x2) | `GammaHunter_FinishFall` | same | Chooses the knockdown motion by hit side and whether the hunter is in water. |
| 3 (0x3) | `GammaHunter_KnockbackFlyStep` | same | Action 3, step 3: the gamma hunter is thrown back by a hit. |

#### The steps of action 4

Source: File 1: `jtbl_006D62B0` in `src/game/enemies/gamma_hunter/gamma_hunter_down_steps_f1.c`; File 2: `jtbl_006D62B0` in `src/game/enemies/gamma_hunter/step_tables_f2.c`.

| Step (act[1]) | File 1 function | File 2 function | What the code says it does |
|---|---|---|---|
| 0 (0x0) | `GammaHunter_LieDownStep` | same | Action 4, step 0: lies on the ground until its wait ends and then gets up (action 4, step 1). |
| 1 (0x1) | `GammaHunter_GetUpTurnedStep` | same | Action 4, step 1: gets up with its first get-up motion, first turning round when it was lying in the motion 0x2C, refilling its health if it had none; when the motion ends it chooses its next action. |
| 2 (0x2) | `GammaHunter_CollapseStep` | `func_00581630` | Action 4, step 2: collapses with one motion, health set to 0, then goes to action 4, step 0 to lie there. (File 2: no C yet) |
| 3 (0x3) | `GammaHunter_LieDownAgainStep` | `GammaHunter_LieDownAgainStep` | File 1: Action 4, step 3: lies in a second lying motion until its wait is over (or, with no wait, until its enemy set's timer is off), then gets up in action 4, step 4. File 2: Action 4, step 3: lies on the ground (motion 0x2F) until its wait ends, then gets up through action 4, step 4; sub-step 5 starts the motion again. |
| 4 (0x4) | `GammaHunter_GetUpStep` | same | Action 4, step 4: gets up with its second get-up motion, refilling its health if it had none; when the motion ends it chooses its next action. |
| 5 (0x5) | `GammaHunter_DieStep` | `f2_func_00581A00` | Action 4, step 5: dies: sets its health to 0, plays the fall, then lies still (action 4, step 3). (File 2: no C yet) |
| 6 (0x6) | `GammaHunter_LieDownLastStep` | `GammaHunter_LieDownLastStep` | File 1: Action 4, step 6: lies in a third lying motion until its wait is over (or its enemy set's timer is off), then gets up in action 4, step 7. File 2: Action 4, step 6: lies face down (motion 0x32, turned round when it fell in motion 0x28) until its wait ends, then gets up through action 4, step 7; sub-step 5 starts the motion again. |
| 7 (0x7) | `GammaHunter_GetUpLastStep` | same | Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when the motion ends it chooses its next action. |
| 8 (0x8) | `GammaHunter_DieInWaterStep` | `func_00581D90` | Action 4, step 8: dies as in step 5 but with the other fall motion (the one used in water), then lies still (action 4, step 6). (File 2: no C yet) |

## Still to find out

- `AlphaHunter_AppearAfterDelay` says "Action 10, step 2", but it is row 2 of action 5's table (hidden) in both games.
- `AlphaHunter_FadeOutAndRelocate` has only "Action 4, step 4." as its comment.
- `GammaHunter_GrabSwallowFront` has no opening comment yet.
