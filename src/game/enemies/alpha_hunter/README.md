# Alpha hunter

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **alpha hunter**

**This folder:** The alpha hunter, MA-124 (enemy type 22): turning to aim at a player, its attacks, and the wait before it appears.

## How it works

- **In the game:** the alpha hunter, MA-124 (the game's "Hunter"): it hops back, leaps and pounces, drops in from the ceiling, and turns its upper body to aim at its target.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Its attack, hurt, down, hidden and entrance actions each run the step it is in from a table (`alpha_hunter.c`).
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/hunters.md](../../../../docs/enemies/hunters.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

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
| `AlphaHunter_BackAwayStep` | Action 1, step 8: the alpha hunter backs away from its target, 5 game units a frame, turning to keep facing it, and drips blood as it goes |
| `AlphaHunter_TurnInPlaceStep` | Action 1, step 12: the alpha hunter stands still for 30 frames (1 second), turns round (motion 0x1C, its half-turn motion), and starts over, so it keeps ... |
| `AlphaHunter_RunAttackAction` | Action 2, attacking: runs the attack step the alpha hunter is in (gAlphaHunterAttackSteps), so the player sees it swing, slash or pounce |
| `AlphaHunter_AttackWeakTarget` | Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a quarter of its health or less; also 1 time in 4 ... |
| `AlphaHunter_RunHurtAction` | Action 3, hurt: marks its enemy set as hurt (the set's "dead" byte gets its 0x10 part, which the game sets while the set's timer runs) and runs its current ... |
| `AlphaHunter_Flinch` | Action 3, step 0: the alpha hunter flinches from a hit, then goes for a target within 250 game units or goes back to idling or roaming |
| `AlphaHunter_FallAfterHit` | Action 3, step 4: the alpha hunter falls from a hit (motion 0xC, or 0xD when the hit landed in the special place), then is down |
| `AlphaHunter_FallAfterStrongHit` | Action 3, step 6: the alpha hunter falls from a strong hit (motion 0x1E, or 0x1D when the hit landed in the special place); players do not aim at it |
| `AlphaHunter_RunDownAction` | Action 4, down: runs its current step (gAlphaHunterDownSteps); the player sees it lie on the floor, get up, or fade away to come back elsewhere |
| `AlphaHunter_LieDownPosture2` | Action 4, step 0: the alpha hunter lies on the floor in pose 2 (motion 0xF, held on its first frame) |
| `AlphaHunter_LieDownPosture1` | Action 4, step 2: as AlphaHunter_LieDownPosture2, lying in pose 1 (motion 0xE); it gets up by step 3 |
| `AlphaHunter_RunHiddenAction` | Action 5, hidden: runs its current step (gAlphaHunterHiddenSteps); the hunter is out of sight until it appears |
| `AlphaHunter_Hide` | Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor, and nothing can hit it |
| `AlphaHunter_RunEntranceAction` | Action 7, coming into the room: runs its current step (gAlphaHunterEntranceSteps); the player sees it come in |
| `AlphaHunter_RunResetAction` | Action 10, reset: runs its current step from its list of reset steps |

### [alpha_hunter_f1.c](alpha_hunter_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Answers whether one on/off switch (number bit, 0-31) of a 32-switch word is on |
| `AlphaHunter_Roam` | Action 1, step 1 |
| `AlphaHunter_ChaseTarget` | Action 1, step 3 |
| `AlphaHunter_MidRangeAttack` | Action 2, step 1: one of the attacks the alpha hunter picks at 150 game units, at a target holding something (1 time in 4) |
| `AlphaHunter_AttackUnarmedTarget` | Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands |
| `AlphaHunter_CloseAttack` | Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of its health; also 2 times in 4 at 150 game ... |
| `AlphaHunter_RecoverFromHit` | Action 3, step 2 |
| `AlphaHunter_HopFromHit` | Step 3 of the hurt action: turns to face whoever hit it (its attacker, which AlphaHunter_TakeHit keeps in the hunter's partner slot), or away from them when ... |
| `AlphaHunter_HopFromHitThenKnockDown` | Step 7 of the hurt action: a hop away from whoever hit it, as in AlphaHunter_HopFromHit (turned to face or away from the attacker, 5 game units a frame and ... |
| `AlphaHunter_FadeOutAndRelocate` | Action 4, step 4 |
| `AlphaHunter_WaitForEventFlag` | Action 5 (hidden), step 3 |

### [alpha_hunter_f2.c](alpha_hunter_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_InitF2` | Sets the alpha hunter up in File 2 as its room loads: shown at first, no motion yet, off the floor, players' aim and partners skip it, no route node yet |
| `AlphaHunter_Roam` | Action 1, step 1: the hunter walks its route |
| `AlphaHunter_StandAndAimF2` | Action 1, step 2: File 2's copy of AlphaHunter_StandAndAim |
| `AlphaHunter_ChaseTarget` | Action 1, step 3 |
| `AlphaHunter_RunAttackActionF2` | Action 2 (attack), File 2: sets a state byte of the hunter to 1 (what reads it is not known yet) and runs the current attack step, so the player sees it swing, ... |
| `AlphaHunter_AttackWeakTargetF2` | Action 2, step 0: the attack the alpha hunter picks first for a target close by (within 100 game units) with a quarter of its health or less |
| `AlphaHunter_MidRangeAttack` | Action 2, step 1: one of the attacks the alpha hunter picks at 150 game units, at a target holding something (1 time in 4) |
| `AlphaHunter_TrackingAttackF2` | Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health |
| `AlphaHunter_AttackUnarmedTarget` | Action 2, step 3: the attack the alpha hunter picks at 150 game units at a target with nothing in its hands |
| `AlphaHunter_CloseAttack` | Action 2, step 5: the alpha hunter's usual close attack (a target within 100 game units with more than a quarter of its health; also 2 times in 4 at 150 game ... |
| `AlphaHunter_RunHurtActionF2` | Action 3, hurt, File 2: marks its enemy set as hurt (the set's "dead" byte gets its 0x10 part, which the game sets while the set's timer runs), clears the ... |
| `AlphaHunter_FlinchF2` | Action 3, step 0: the hunter flinches from a hit |
| `AlphaHunter_KnockedDownF2` | Action 3, step 5: the hunter is knocked down |
| `AlphaHunter_LieDownPosture2F2` | Action 4, step 0: the hunter lies on the floor in pose 2 |
| `AlphaHunter_GetUpPosture2F2` | Action 4, step 1: the hunter gets up from pose 2 |
| `AlphaHunter_LieDownPosture1F2` | Action 4, step 2: the hunter lies on the floor in pose 1 |
| `AlphaHunter_GetUpPosture1F2` | Action 4, step 3: the hunter gets up from pose 1 |
| `AlphaHunter_FadeOutAndRelocate` | Action 4, step 4 |
| `AlphaHunter_RunHiddenActionF2` | Action 5, hidden, File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known yet) and runs the current hidden step; the ... |
| `AlphaHunter_HideF2` | Action 5, steps 0 and 1: the alpha hunter is hidden: not drawn, not put on the floor (noFloor 1), and nothing can hit it |
| `AlphaHunter_WaitForSetThenIdle` | Action 5, step 6: the hunter waits in plain view, held on the first frame of motion 0x20, until its enemy set is let go (the set's "released" value), then the ... |
| `AlphaHunter_RunResetActionF2` | Action 10, reset, File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known yet) and runs the current step from its list of ... |
| `AlphaHunter_ResetStep` | Action 10 (reset), step 0: gets the hunter ready to come into the room again |
| `AlphaHunter_SetMotion` | Starts motion `motion`, easing into it over 10 frames (a third of a second) from the motion before, unless it is already the hunter's motion, in which case it ... |

### [alpha_hunter_approach.c](alpha_hunter_approach.c)

| Function | What it does |
|---|---|
| `AlphaHunter_ApproachTarget` | Action 1, step 4 |
| `AlphaHunter_AppearAfterDelay` | Action 5 (hidden), step 2, in both games' tables: the hunter appears after a wait |

### [alpha_hunter_choose_action_f2.c](alpha_hunter_choose_action_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ChooseNextAction` | Picks the alpha hunter's next action when it has a target |

### [alpha_hunter_choose_and_aim.c](alpha_hunter_choose_and_aim.c)

| Function | What it does |
|---|---|
| `AlphaHunter_StartIdleOrRoam` | Starts action 1 at step 1 (roam) or, one time in four, step 0 (idle), and tells the other players; the player sees the hunter wander off or stand still |
| `AlphaHunter_ChooseNextAction` | With a target: idles or roams when its interest in the target (a score it keeps for each player and NPC from what it sees) is under 250; else it tries to start ... |
| `AlphaHunter_ChangeMotion` | Starts a new motion for the hunter, easing from the old one into it so the player sees a smooth change between moves; when it is already in that motion, the ... |
| `AlphaHunter_ChangeAction` | Moves the hunter to action act at step, starting at its first piece |
| `AlphaHunter_ChangeMotionNoBlend` | Starts a new motion for the hunter with no easing: it snaps straight into the new pose instead of blending from the old one; when it is already in that motion, ... |
| `AlphaHunter_ClearAim` | Clears the hunter's aiming record: aiming off, and all its angles and turns 0, so the upper body stops turning toward a target |
| `AlphaHunter_AimBodyAtTarget` | Aims the hunter's upper body at its target: what the player sees is its body turning to face them |
| `AlphaHunter_TurnTowardPoint` | Turns the hunter toward the point `to` by at most step a frame (angles: 65536 a full turn) |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 (the chase), with fresh step timers, and tells the other players' machines |
| `AlphaHunter_StartStrongHurt` | Starts the hurt action (action 3) for a strong hit |
| `AlphaHunter_IsInStrongHurt` | Answers whether the hunter is falling or down from a hit: the hurt action (action 3) at step 2 (fall then get up), 4 (fall), 5 (knocked down), 6 (fall after a ... |
| `AlphaHunter_IsDead` | Answers whether the hunter is lying down: the down action (action 4) at step 0 or 2 |
| `AlphaHunter_IsGettingUpLate` | Answers whether the hunter is nearly back on its feet: in the down action (action 4), past frame 56 of its getting-up motion 0x10 (step 1, from pose 2) or ... |

### [alpha_hunter_door_f2.c](alpha_hunter_door_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_ComeThroughDoor` | Action 7 (coming in), step 3, in File 2: the hunter comes into the room by the door of its enemy set |
| `AlphaHunter_ComeThroughDoorB` | As AlphaHunter_ComeThroughDoor, for a door that is always one of this room |
| `AlphaHunter_RunEntryAction` | The action in which it comes into the room: runs the step, without a glide |

### [alpha_hunter_door_and_stagger.c](alpha_hunter_door_and_stagger.c)

| Function | What it does |
|---|---|
| `AlphaHunter_AppearAtStoredPlace` | Action 7 (coming in), step 1: the hunter appears at a place and heading kept in its record (the place at 0xABC; what stores it there is not traced yet), plays ... |
| `AlphaHunter_StaggerFromHit` | Action 3 (hurt), step 1: the hunter staggers from a hit, then picks the next action for a target within 250 game units, or idles or roams |
| `AlphaHunter_HopFromHit` | Step 3 of the hurt action, File 2's copy (File 1's is in alpha_hunter_f1.c): turns to face whoever hit it (its attacker, kept in the hunter's partner slot), or ... |

### [alpha_hunter_event_flag_wait_f2.c](alpha_hunter_event_flag_wait_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Answers whether one on/off switch (number bit, 0-31) of a 32-switch word is on |
| `AlphaHunter_WaitForEventFlag` | Action 5 (hidden), step 3, in File 2's list of hidden steps (AlphaHunter_RunHiddenActionF2) |
| `AlphaHunter_RiseAndDropIn` | Action 5 (hidden), step 4: the hunter drops into the room from above |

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
| `AlphaHunter_ChangeMotionNoBlendF2` | File 2: starts a new motion for the hunter with no easing: it snaps straight into the new pose instead of blending from the old one; when it is already in that ... |
| `AlphaHunter_TryStartAttackF2` | Starts an attack on its target when it may: by how far that one is, how much health it has left and which attack still has to wait; a leap from its run when it ... |

### [alpha_hunter_move_action.c](alpha_hunter_move_action.c)

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveAction` | Action 1 (moving): first updates how interested the hunter is in each player and NPC, from what it sees: how far it sees, how wide its view is, and how near ... |
| `AlphaHunter_StandAndAim` | Action 1, step 2 |
| `AlphaHunter_ResumeChase` | Action 3, step 9 |
| `AlphaHunter_EntranceStep2` | Action 7, step 2 |
| `AlphaHunter_SetStepTimers` | Sets the timers a step starts with (timer1: how long the step lasts; timer0: a short wait before it may attack) |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach (game units) of o along a line yawOffset off its heading (angles: 65536 a full turn; -0x8000 looks straight behind) |
| `AlphaHunter_CountDownCooldowns` | Counts down, by one each frame, the hunter's two attack waits: the mid-range wait (after a 150-unit attack) and the second wait (after the tracking attack) |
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
| `AlphaHunter_WaitAndWatch` | Action 1, step 10: the hunter waits and watches |
| `AlphaHunter_RunAfterTarget` | Action 1, step 5: the hunter runs after its target |
| `AlphaHunter_PlayMotion6ThenChoose` | Action 1, step 9: plays motion 6 (one of its flinch motions), dripping blood now and then, and chooses its next action when the motion ends |
| `AlphaHunter_TrackingAttack` | Action 2, step 2: the attack the alpha hunter picks at 200 game units when it or its target is low on health |
| `AlphaHunter_RecoilThenRecoverOrDie` | Action 3 (hurt), step 8: the hunter recoils, then dies or goes back to the chase |
| `AlphaHunter_GetUpPosture2` | Action 4, step 1: the hunter gets up from pose 2 |
| `AlphaHunter_GetUpPosture1` | Action 4, step 3: the hunter gets up from pose 1 |
| `AlphaHunter_KnockedDown` | Action 3, step 5: the hunter is knocked down (motion 0x1D); players' aim skips it |
| `AlphaHunter_StartHurt` | Puts the hunter in the hurt action (action 3) for an ordinary hit; AlphaHunter_TakeHit calls it when a hit lands |
| `AlphaHunter_StartDown` | Puts the hunter in the down action (action 4); AlphaHunter_TakeHit calls it |
| `AlphaHunter_Idle` | Action 1, step 0: the hunter idles |

### [alpha_hunter_steps_f2.c](alpha_hunter_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_RunMoveActionF2` | Action 1 (moving), File 2: notes it has told the other players' machines (toldOthers 1), updates how interested the hunter is in each player and NPC from what ... |
| `AlphaHunter_IdleF2` | Action 1, step 0 |
| `AlphaHunter_RunAfterTargetF2` | Action 1, step 5 |
| `AlphaHunter_BackAwayStep` | Action 1, step 8 |
| `AlphaHunter_GetTurnToTarget` | How far the hunter must turn to face target (65536 a full turn; 0 without a target) |
| `AlphaHunter_RecoilThenRecoverOrDie` | Action 3 (hurt), step 8: the hunter recoils, then dies or goes back to the chase |
| `AlphaHunter_ResumeChaseF2` | Goes back to its target: action 1 step 3 (AlphaHunter_ChaseTarget) |
| `AlphaHunter_RunDownActionF2` | Action 4 (down), File 2: clears the hunter's state byte (set to 1 while it attacks; what reads it is not known yet) and runs its down step; the player sees it ... |
| `AlphaHunter_EntranceStep2F2` | Action 7 (coming in), step 2, in File 2 |
| `AlphaHunter_AppearStep` | Action 10 (reset), step 1, in File 2: the hunter appears where it stands |
| `AlphaHunter_StartHurtF2` | Puts the hunter in the hurt action (action 3) for a hit, in File 2 |
| `AlphaHunter_IsStrongerHit` | Answers whether a new hit is stronger than the one the hunter is reacting to: in the hurt action at step 0 (a flinch, strength 0) or step 1 (a stagger, ... |
| `AlphaHunter_StartChase` | Goes for its target: action 1, step 3 (the chase), with fresh step timers, and tells the other players' machines; the player sees the hunter come at them |
| `AlphaHunter_ChangeMotionF2` | Starts a new motion for the hunter, easing from the old one into it so the player sees a smooth change between moves; when it is already in that motion, the ... |
| `AlphaHunter_ProbeForWall` | Looks for a wall within reach (game units) of the hunter along a line yawOffset off its heading (-0x8000 looks straight behind) |
| `AlphaHunter_UnusedActionF2` | Actions 6, 8 and 9 |
| `AlphaHunter_SendHiddenStep` | Clears the hidden step the hunter and its enemy set keep (it is no longer waiting to make an entrance) and tells the other players' machines (online), so their ... |
| `AlphaHunter_ApplyAimTurns` | Puts the hunter's two extra joint turns on its model: the hunter's work record (gHunterWork) holds two of them (three angles and the joint each turns), and ... |
| `AlphaHunter_EaseAimBack` | Brings the first angle of both extra joint turns back toward 0, by 0x200 (about 3 degrees) a frame, so the player sees the hunter's body swing back straight as ... |

### [alpha_hunter_thrown_f2.c](alpha_hunter_thrown_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_StepThrown` | Is thrown to the front or the back by a hit, lands, and gets up or stays down |

### [glide.c](glide.c)

| Function | What it does |
|---|---|
| `AlphaHunter_GlideToSentPose` | Action 1, step 11 (online play): the hunter glides to the place and heading another player's machine sent for it, so the player sees it walk (motion 1) or run ... |

### [hops.c](hops.c)

| Function | What it does |
|---|---|
| `AlphaHunter_Update` | Runs the alpha hunter for one frame; the game's enemy update calls it every frame for each alpha hunter |
| `AlphaHunter_Init` | Action 0 of the alpha hunter: sets it up as its room loads |
| `AlphaHunter_BackHop` | Action 1, step 7: the hunter hops backward |
| `AlphaHunter_TurnAndPounce` | Action 2, step 4: the pounce |
| `AlphaHunter_RiseAndDropIn` | Action 5 (hidden), step 4, File 1's copy: the hunter drops into the room from above |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [target_attack_f1.c](target_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `AlphaHunter_TryStartAttack` | Tries to start an attack at the hunter's target; returns 1 when it started one (the player sees the hunter swing or pounce), 0 when not |

Made by `tools/signs.py`.
