# Alpha hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **alpha hunter**

**This folder:** Alpha hunter, MA-124 (type 22).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data_f2.c](action_data_f2.c)

**File 2 only.**

### [aim_joints.c](aim_joints.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StepAimJoints` | Turns the Hunter's upper body a little further towards where it wants to aim |

### [alpha_hunter.c](alpha_hunter.c)

| Function | What it does |
|---|---|
| `AlphaHunter_IdleWatchForTarget` | Part of idling: the alpha hunter plays its idle motion and watches for a target |
| `AlphaHunter_BackAwayStep` | Action 1, step 8: the alpha hunter backs away from its target, five units a frame, turning to keep facing it, and drips blood as it goes |
| `AlphaHunter_TurnInPlaceStep` | Action 1, step 12: the alpha hunter stands still for 30 frames, turns round (motion 0x1C), and starts over, so it keeps looking about |
| `AlphaHunter_RunAttackAction` | Action 2, attacking: runs the attack step the alpha hunter is in (gAlphaHunterAttackSteps) |
| `AlphaHunter_AttackWeakTarget` | Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a quarter of its health or less; also 1 time in 4 ... |
| `AlphaHunter_RunHurtAction` | Action 3, hurt: marks its enemy set as hit (bit 0x10 of the set's dead byte) and runs its current step (gAlphaHunterHurtSteps) |
| `AlphaHunter_Flinch` | Action 3, step 0: the alpha hunter flinches from a hit, then goes for a target within 250 game units or goes back to idling or roaming |
| `AlphaHunter_FallAfterHit` | Action 3, step 4: the alpha hunter falls from a hit (motion 0xC, or 0xD by where the hit landed), then is down |
| `AlphaHunter_FallAfterStrongHit` | Action 3, step 6: the alpha hunter falls from a strong hit (motion 0x1E, or 0x1D by where the hit landed); players do not aim at it |
| `AlphaHunter_RunDownAction` | Action 4, down: runs its current step (gAlphaHunterDownSteps) |
| `AlphaHunter_LieDownPosture2` | Action 4, step 0: the alpha hunter lies on the floor in pose 2 (motion 0xF, held on its first frame) |
| `AlphaHunter_LieDownPosture1` | Action 4, step 2: as AlphaHunter_LieDownPosture2, lying in pose 1 (motion 0xE); it gets up by step 3 |
| `AlphaHunter_RunHiddenAction` | Action 5, hidden: runs its current step (gAlphaHunterHiddenSteps) |
| `AlphaHunter_Hide` | Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor, and nothing can hit it |
| `AlphaHunter_RunEntranceAction` | Action 7, coming into the room: runs its current step (gAlphaHunterEntranceSteps) |
| `AlphaHunter_RunResetAction` | Action 10, reset: runs its current step |

### [alpha_hunter_f1.c](alpha_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Whether flag `bit` of a word is set |
| `AlphaHunter_Roam` | Action 1, step 1 |
| `AlphaHunter_ChaseTarget` | Action 1, step 3 |
| `AlphaHunter_MidRangeAttack` | Action 2 (attack), step 1, one of the 150-range attacks AlphaHunter_TryStartAttack picks: turns to its target, with a half turn (motion 0x1C) first when the ... |
| `AlphaHunter_AttackUnarmedTarget` | Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands |
| `AlphaHunter_CloseAttack` | Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of its health; also 2 times in 4 at 150 game ... |
| `AlphaHunter_RecoverFromHit` | Action 3, step 2 |
| `AlphaHunter_HopFromHit` | Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind (hitWhere), and hops away from them at 5 game ... |
| `AlphaHunter_HopFromHitThenKnockDown` | Step 7 of the hurt action: the same hop, kept from being hit again (enemyFlags bit 0), ending in step 5 of the hurt action (AlphaHunter_KnockedDown) |
| `AlphaHunter_FadeOutAndRelocate` | Action 4, step 4 |
| `AlphaHunter_WaitForEventFlag` | Action 10, step 3 |

### [alpha_hunter_f2.c](alpha_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_InitF2` | Sets the alpha hunter up in File 2: as File 1's AlphaHunter_Init, but it starts off the floor and settles on it only when it starts idling, sets two more bytes ... |
| `AlphaHunter_Roam` | Roaming step handler: step 0 starts motion 1 and picks a route goal |
| `AlphaHunter_StandAndAimF2` | File 2's copy of AlphaHunter_StandAndAim: stands and aims at its target, and picks its next action when its timer runs out |
| `AlphaHunter_ChaseTarget` | Action 1, step 3 |
| `AlphaHunter_RunAttackActionF2` | Action 2 (attack), File 2: sets the unknown state byte to 1 (unknowns.tsv) and runs the current step |
| `AlphaHunter_AttackWeakTargetF2` | Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a quarter of its health or less |
| `AlphaHunter_MidRangeAttack` | Action 2, step 1: one of the attacks the alpha hunter picks at 150 game units, at a target holding something (1 time in 4) |
| `AlphaHunter_TrackingAttackF2` | Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health |
| `AlphaHunter_AttackUnarmedTarget` | Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands |
| `AlphaHunter_CloseAttack` | Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of its health; also 2 times in 4 at 150 game ... |
| `AlphaHunter_RunHurtActionF2` | Marks its enemy set as hit, clears the state byte and runs the current step |
| `AlphaHunter_FlinchF2` | Plays motion 9 when a flag is set, else one of motions 6 to 8 at random; when it ends, picks the next action, or idles or roams when it has no target |
| `AlphaHunter_KnockedDownF2` | Step handler: step 0 starts motion 0x1D; step 1 does a per-frame check after frame 100 while its aiming is on and starts motion 0x22 when the animation ends; ... |
| `AlphaHunter_LieDownPosture2F2` | Lying step with posture 2: step 0 plays motion 0xF; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and ... |
| `AlphaHunter_GetUpPosture2F2` | Step handler: step 0 sets its posture to 2, switches off its set's timer in gEnemySetTimer and starts motion 0xF, then 0x10 over it; step 1 returns to action 1 ... |
| `AlphaHunter_LieDownPosture1F2` | Lying step with posture 1: step 0 plays motion 0xE; step 1 holds it until the enemy set's timer reads 0xFF, then refills its health from the set's maximum and ... |
| `AlphaHunter_GetUpPosture1F2` | The same step handler with posture 1 and motions 0xE and 0x11 |
| `AlphaHunter_FadeOutAndRelocate` | Action 4, step 4 |
| `AlphaHunter_RunHiddenActionF2` | Clears the state byte and runs the current step |
| `AlphaHunter_HideF2` | Hides the actor and sets its flags |
| `AlphaHunter_WaitForSetThenIdle` | Waiting action with four steps: starts motion 0x20, waits for the flag of its enemy set, counts down the set's delay in seconds, then plays out the animation ... |
| `AlphaHunter_RunResetActionF2` | Action 10 (reset): clears the actor's state byte (what it records is unknown, see unknowns.tsv) and runs the current step |
| `AlphaHunter_ResetStep` | One-shot entry state: hides the actor, copies three bytes of its enemy set into its own fields, restarts its motion, looks up its route node and switches to ... |
| `AlphaHunter_SetMotion` | Starts motion `motion` with a 10 frame blend (none when going from action 5 step 5 to motion 4) unless it is already the actor's motion, in which case it only ... |

### [alpha_hunter_approach.c](alpha_hunter_approach.c)

| Function | What it does |
|---|---|
| `AlphaHunter_ApproachTarget` | Action 1, step 4 |
| `AlphaHunter_AppearAfterDelay` | Action 5 (hidden), step 2, in both games' tables: waits until its set starts and then as many seconds as the set says, plays animation 0x19 and then 0x18 while ... |

### [alpha_hunter_choose_action_f2.c](alpha_hunter_choose_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChooseNextAction` | Picks the next action when the character has a target: an idle or roaming step while its score for the target is below 250, else a new target step |

### [alpha_hunter_choose_and_aim.c](alpha_hunter_choose_and_aim.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StartIdleOrRoam` | Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players |
| `AlphaHunter_ChooseNextAction` | With a target: idles or roams when its interest in the target is under 250; else, unless something else starts first, goes for it (action 1, step 3) |
| `AlphaHunter_ChangeMotion` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `AlphaHunter_ChangeAction` | Starts action act at step, keeps the old pair and tells the other players (event 0x20 for action 10, else 1) |
| `AlphaHunter_ChangeMotionNoBlend` | Starts motion with no blend (straight into the new pose); the same motion just runs on |
| `AlphaHunter_ClearAim` | Clears the work block: not running, and all its angles 0 |
| `AlphaHunter_AimBodyAtTarget` | Aims t's work block at its target when it has one near (under 2000) and ahead (within 0x6000), else straight; starts the aiming (state 8) when it is not running |
| `AlphaHunter_TurnTowardPoint` | Turns t toward the point `to` by at most step |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 |
| `AlphaHunter_StartStrongHurt` | Starts action 3 for a strong hit: step 7 in the air, else step 5, 6 or 2 by the kind of hit |
| `AlphaHunter_IsInStrongHurt` | Whether t is in action 3 at step 2, 4, 5, 6 or 7 |
| `AlphaHunter_IsDead` | Whether t is in action 4 at step 0 or 2, the steps it takes when it has no health left |
| `AlphaHunter_IsGettingUpLate` | Whether t, in action 4, is past frame 56 of motion 0x10 (step 1) or frame 50 of motion 0x11 (step 3) |

### [alpha_hunter_door_f2.c](alpha_hunter_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ComeThroughDoor` | Written this way so it rebuilds the original exactly; the game plays the same |
| `AlphaHunter_ComeThroughDoorB` | As AlphaHunter_ComeThroughDoor, for a door that is always one of this room |
| `AlphaHunter_RunEntryAction` | The action in which it comes into the room: runs the step, without a glide |

### [alpha_hunter_door_and_stagger.c](alpha_hunter_door_and_stagger.c)

| Function | What it does |
|---|---|
| `AlphaHunter_AppearAtStoredPlace` | Appears at its stored place and heading, plays motion 1 for 30 frames, then idles or roams |
| `AlphaHunter_StaggerFromHit` | Staggers back or forward from a hit (motion 0xB or 0xA), noting whether a wall is within 150 that way, then picks the next action |
| `AlphaHunter_HopFromHit` | Step 3 of the hurt action: turns to face whoever hit it (partner), or away from them when the hit landed behind (hitWhere), and hops away from them at 5 game ... |

### [alpha_hunter_event_flag_wait_f2.c](alpha_hunter_event_flag_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Whether flag `bit` of a word is set |
| `AlphaHunter_WaitForEventFlag` | Action 10, step 3 |
| `AlphaHunter_RiseAndDropIn` | Waits for its enemy set to trigger and its start delay to expire, rises upward while playing motion 4, leaps forward along its facing direction, and lands with ... |

### [alpha_hunter_hop_forward.c](alpha_hunter_hop_forward.c)

| Function | What it does |
|---|---|
| `AlphaHunter_HopForward` | Action 1, step 6 |

### [alpha_hunter_knock_back_step_f2.c](alpha_hunter_knock_back_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_KnockBackStepF2` | Is thrown on its back or its front, with dust where it comes down, leans with the floor, and then gets up or lies dead |

### [alpha_hunter_lean_f2.c](alpha_hunter_lean_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_LeanWithFloor` | Leans two parts of it with the floor under them, some way each frame, or at once with `snap`; `from` tells which way it lies |

### [alpha_hunter_motion_f2.c](alpha_hunter_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChangeMotionNoBlendF2` | Starts the motion without blending, or steps the animation when the actor is already in it |
| `AlphaHunter_TryStartAttackF2` | Starts an attack on its target when it may: by how far that one is, how much health it has left and which attack still has to wait; a leap from its run when it ... |

### [alpha_hunter_move_action.c](alpha_hunter_move_action.c)

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveAction` | Action 1: looks for its target and runs the step |
| `AlphaHunter_StandAndAim` | Action 1, step 2 |
| `AlphaHunter_ResumeChase` | Action 3, step 9 |
| `AlphaHunter_EntranceStep2` | Action 7, step 2 |
| `AlphaHunter_SetStepTimers` | Sets the timers a step starts with: steps 0 to 4 of action 1 last a while, and the last three also wait a second |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach of o, yawOffset to the side of its heading |
| `AlphaHunter_CountDownCooldowns` | Counts down the alpha hunter's two cooldowns |
| `AlphaHunter_UnusedAction` | Actions 6, 8 and 9 |

### [alpha_hunter_step_door_f1.c](alpha_hunter_step_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_StepDoor` | Action 7, step 0: the alpha hunter stands at its door and comes in when the door allows |

### [alpha_hunter_step_linked_door_f1.c](alpha_hunter_step_linked_door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_StepLinkedDoor` | Action 7, step 3: the alpha hunter comes in by a linked door |

### [alpha_hunter_steps.c](alpha_hunter_steps.c)

| Function | What it does |
|---|---|
| `AlphaHunter_WaitAndWatch` | Step 10 of action 1: starts motion 0x18, then runs the actor's idle animation, its delayed reaction to a target and its effect timer |
| `AlphaHunter_RunAfterTarget` | Starts motion 2 while keeping the actor's chase goal on its target, and keeps it up each frame |
| `AlphaHunter_PlayMotion6ThenChoose` | Step 9 of action 1: plays motion 6, then chooses its next action when the motion ends |
| `AlphaHunter_TrackingAttack` | Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health |
| `AlphaHunter_RecoilThenRecoverOrDie` | Action 3 (hurt), the step after the stagger: plays the recoil motion 0xA or 0xB that AlphaHunter_StaggerFromHit picked, then goes to action 4 if dead and back ... |
| `AlphaHunter_GetUpPosture2` | Plays motions 0xF and 0x10 (the second replaces the first at once) with the counters cleared, then returns the actor to action 1, step 0 |
| `AlphaHunter_GetUpPosture1` | The same with motions 0xE and 0x11, with posture 1 instead of 2 |
| `AlphaHunter_KnockedDown` | Starts motion 0x1D, then goes to action 4: step 4 when a flag byte of its enemy set is 1, else step 2 |
| `AlphaHunter_StartHurt` | Puts the actor in action 3: step 3 when it is in the air, else the kind of hit |
| `AlphaHunter_StartDown` | Puts the actor in action 4 and picks its substate from its health and its saved state |
| `AlphaHunter_Idle` | Sets a wait and starts one of two idle motions at random |

### [alpha_hunter_steps_f2.c](alpha_hunter_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveActionF2` | Action 1: looks for its target and runs the step |
| `AlphaHunter_IdleF2` | Action 1, step 0 |
| `AlphaHunter_RunAfterTargetF2` | Action 1, step 5 |
| `AlphaHunter_BackAwayStep` | Action 1, step 8 |
| `AlphaHunter_GetTurnToTarget` | How far a must turn to face target (0 without one) |
| `AlphaHunter_RecoilThenRecoverOrDie` | A step of action 3 |
| `AlphaHunter_ResumeChaseF2` | Goes back to its target: action 1 step 3 (AlphaHunter_ChaseTarget) |
| `AlphaHunter_RunDownActionF2` | Action 4 (down): clears its state byte and runs the step |
| `AlphaHunter_EntranceStep2F2` | Empty function |
| `AlphaHunter_AppearStep` | Shows the enemy and lets it walk on the spot for a time picked by its set from a table, then chooses to idle or roam |
| `AlphaHunter_StartHurtF2` | Starts action 3: by the kind of hit step 0, 1 or 2, or in the air step 3 or 7 |
| `AlphaHunter_IsStrongerHit` | Whether a new hit is stronger than the one it is answering: the kind of hit against its step, 0 or 1, of action 3 |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 |
| `AlphaHunter_ChangeMotionF2` | Starts motion: blend 10 (0 when idle, 5 for action 1) per game frame; the same motion just runs on |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach of a, yawOffset to the side of its heading |
| `AlphaHunter_UnusedActionF2` | Actions 6, 8 and 9 |
| `AlphaHunter_SendHiddenStep` | Clears the hidden step the enemy and its set keep and tells the other players: event 0x32, or with flag its nearest route point and event 0x1E. Called by ... |
| `AlphaHunter_ApplyAimTurns` | Turns the model nodes of the work block's two turns, and clears both unless the floor is of kind 1 |
| `AlphaHunter_EaseAimBack` | Brings the first angle of both turns back toward 0, by 0x200 a frame |

### [glide.c](glide.c)

| Function | What it does |
|---|---|
| `AlphaHunter_GlideToSentPose` | Glides the actor to its stored position and yaw over 20 frames with motion 1 or 3, then restores its saved action and timers |

### [hops.c](hops.c)

| Function | What it does |
|---|---|
| `AlphaHunter_Update` | Runs the alpha hunter for one frame: points gHunterWork at its work block, remembers where it was, answers a hit, sets its collision sphere, runs its action ... |
| `AlphaHunter_Init` | Written this way so it rebuilds the original exactly; the game plays the same |
| `AlphaHunter_BackHop` | Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the floor, plays landing motion 5, and chooses ... |
| `AlphaHunter_TurnAndPounce` | Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and motion finish, plays recovery motion 0x17, and picks its ... |
| `AlphaHunter_RiseAndDropIn` | Waits for its enemy set to trigger and its start delay to expire, rises upward while playing motion 4, leaps forward along its facing direction, and lands with ... |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [target_attack_f1.c](target_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_TryStartAttack` | Checks whether the hunter owns the room and can attack its target, choosing a close slash (fatal when the target is at a quarter health or below), a mid-range ... |

Made by `tools/signs.py`.
