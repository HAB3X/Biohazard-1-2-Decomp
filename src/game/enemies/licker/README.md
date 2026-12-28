# Licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **licker**

**This folder:** The licker (enemy type 0): how it clings to floors, walls and ceilings, moves between them and attacks.

## How it works

- **In the game:** the skinless crawler that clings to floors, walls and ceilings, moves from one to another, and lashes out with its tongue.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Much of its moving about is changing from one surface to another and lining up with a wall before it climbs.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/licker.md](../../../../docs/enemies/licker.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [actions_f1.c](actions_f1.c)

**File 1 only.**

### [bearing.c](bearing.c)

### [goal_vectors.c](goal_vectors.c)

### [licker.c](licker.c)

| Function | What it does |
|---|---|
| `Licker_RunMovingAction` | Action 1, moving: what the licker does each frame while it is not attacking, hurt, down or hidden |
| `Licker_BackAwayStep` | Action 1, step 11: the licker backs away from its target, keeping its back to it, for 1 to 2 seconds (timer1), then picks its next move |
| `Licker_WalkOntoCeilingStep` | Action 1, step 17: the licker walks (its walking motion, 7) until it clings to the ceiling (posture 2), then picks an idle step |
| `Licker_RecoilStep` | Action 3, step 1: the licker reels back from a hit (its recoil motion, 0x22); you see it rock back |
| `Licker_RecoilFallStep` | Action 3, step 2: the licker reels back and falls (its recoil-and-fall motion, 0x23); you see it topple |
| `Licker_LieStep` | Action 4, step 3: the licker lies on the floor (its lying motion, 0x2C) |
| `Licker_LieDownStep` | Action 4, step 4: the licker settles on the floor (its settling motion, 0x2D) |
| `Licker_LieOtherSideStep` | Action 4, step 7: as Licker_LieStep, lying on its other side (its other lying motion, 0x30); it gets up by step 5 |
| `Licker_HideStep` | Action 5, step 5: the licker is hidden and out of play: not drawn, not hit, not stopped by walls, not put on the floor, and its animation does not move it |
| `Licker_ChooseLieStepByHealth` | After the licker falls down (action 4, step 0 or 4): with no health left it collapses dead (step 2 after step 0, step 6 after step 4); otherwise it lies there ... |
| `Licker_PickResponseAction` | Picks how the licker answers its target |
| `Licker_PickStepVariant` | Picks the variant of the step the licker is starting (act[3]) |
| `Licker_SetStepTimers` | Sets how long the step the licker is starting lasts (timer1), then picks the step's variant |
| `Licker_SnapToSurface` | Keeps the licker stuck to its floor, wall or ceiling |
| `Licker_StartFall` | Starts the licker falling (for example dropping from the ceiling) |
| `Licker_TickBlendedMotion` | Moves the licker's animation on by one frame with two animation layers mixed (one layer is its main motion, the other the reach it is making): it runs the ... |
| `Licker_StartFirstMotion` | Starts the first motion of a licker that has just been set up: a licker set up lying down (action 4) lies in its lying motion 0x2C (step 3) or 0x30 (other ... |

### [licker_align_and_move_f1.c](licker_align_and_move_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_AlignAndMove` | Lines the licker's body up with the surface it clings to and moves it there, after a message from another player's machine moved it (online) |

### [licker_change_surface_f2.c](licker_change_surface_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_ChangeSurfaceStep` | Goes over to another surface: the motion by the one it had, and then the step it was told, on the new surface |

### [licker_choose_and_start.c](licker_choose_and_start.c)

| Function | What it does |
|---|---|
| `Licker_ChooseNextAction` | Picks the licker's next action toward its target when a step has finished |
| `Licker_ChangeAction` | Starts an action at a step: remembers the old action, clears the step's piece and variant (act[2] and act[3]), sets the step's timers and sends its state online |
| `Licker_SetMotion` | Starts one of the licker's motions (animations) from a start frame |
| `Licker_LeaveRestingPoseStep` | Pieces 10 to 13 that several steps share, for its resting crouch: 10 starts the motion that leaves the crouch (0x15) and 11 waits for it to end; 12 starts the ... |
| `Licker_PickIdleStep` | Starts an idle step of action 1 |
| `Licker_ClearLookHistory` | Clears the numbers the look-around step (action 1, step 2) keeps between frames: six 16-bit numbers and one byte of the licker's record (at 0xD33 to 0xD41 in ... |
| `Licker_AfterHitStep` | Goes on after a flinch or recoil |

### [licker_choose_close_attack.c](licker_choose_close_attack.c)

| Function | What it does |
|---|---|
| `Licker_PitchToSlope` | Tilts the licker's body (its pitch, rot[0]) to the slope of the floor ahead while it walks on the floor, so it lies along a slope |
| `Licker_ChooseCloseAttack` | Chooses the licker's attack when its target is close (answer 4 of the reaction test), by where it clings: It crouches and waits (action 1, step 13; File 2 step ... |

### [licker_crouch_wait.c](licker_crouch_wait.c)

| Function | What it does |
|---|---|
| `Licker_CrouchWaitStep` | Action 1, step 13 (File 2: step 10): the licker crouches (motion 4, or 5 on the ceiling) until its wait (1 to 2 seconds) ends, then picks its next action |

### [licker_dispatch_and_idle_steps.c](licker_dispatch_and_idle_steps.c)

| Function | What it does |
|---|---|
| `Licker_RunAttackAction` | Action 2 (attacking): shows the licker at full colour on its first frame (red, green, blue and opacity all 0xFF, the most) and runs the attack step in act[1] |
| `Licker_RunDownAction` | Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor (posture 0), then runs the down step in act[1] |
| `Licker_RunHurtAction` | Action 3 (hurt): marks its enemy set as hurt this frame, on the first frame shows it at full colour, then runs the hurt step in act[1] |
| `Licker_RunHiddenAction` | Action 5 (hidden): nothing can hit it (noHitTimer 0xFF), it is not put on the floor, nobody aims at it (enemy flags 0x301: players' aim 1, partners 0x200, and ... |
| `Licker_MeleeAttackStep` | Action 2, step 0: the licker's close attack: one of two swipes, by the variant in act[3] (motion 0x18 with sound 4, or 0x19 with sound 5) |
| `Licker_FallDownStep` | Action 4, step 0: the licker drops to the ground: it is put at the height of the floor below it, turned half round first when it fell in its recoil-and-fall ... |
| `Licker_WaitToComeOutStep` | Action 5, step 0: the licker waits in its idle motion (the ceiling idle, 1, on the ceiling) until its enemy set is released (gEnemySets[].released: the room's ... |
| `Licker_Flinch` | Action 3, step 0: the licker flinches with one of its reaction motions: 0x1F plus the variant Licker_PickStepVariant chose (act[3]); then it goes on by its ... |
| `Licker_IdleThenChooseStep` | Action 1, step 8: the licker plays its idle motion once (the ceiling idle, 1, on the ceiling), then picks its next action |
| `Licker_SideStepOppositeStep` | Action 1, step 9: the licker side-steps, to the side its variant says (act[3]: not 0 motion 0xB, 0 motion 0xA; which is left is not known yet), until its wait ... |
| `Licker_IdleStep` | Action 1, step 0: the licker idles (the ceiling idle, 1, on the ceiling) |
| `Licker_SideStepTurnStep` | Step 7 of the Licker's "moving about" action (action 1): it side-steps while turning to face its target |
| `Licker_TurnToFaceTargetStep` | Action 1, step 4: the licker turns on the spot toward its target (motion 0xD when the target is to one side, 0xC the other), at most 585 a 60th of a second ... |

### [licker_fall_from_surface.c](licker_fall_from_surface.c)

| Function | What it does |
|---|---|
| `Licker_FallFromSurfaceStep` | Action 3, step 4: the licker falls from the surface it was knocked off |
| `Licker_KnockedOffSurfaceStep` | Action 3 (hurt), step 3: a hit knocks the licker off the wall or ceiling it holds on to |

### [licker_follow_surface.c](licker_follow_surface.c)

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the licker was doing (its step and motion) and starts turning onto another surface (action 1, step 15 in File 1, 12 in File 2: TURN_STEP), at ... |
| `face_along` | Turns the licker to face along the line between two points; when it crawls sideways it faces a quarter turn off that line (0x4000), so it keeps crawling ... |
| `Licker_FollowSurfaceEdge` | Keeps a clinging licker on its surface as it crawls: it follows the surface round a corner, or, with nothing to hold on to, goes back to where it was and idles |

### [licker_goal_and_heading_f1.c](licker_goal_and_heading_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged; it does nothing in the game |
| `IsBitSet` | Tells whether bit number "bit" (0 to 31) of a 32-bit word is on: here, whether one of the game's event flags is up |
| `Licker_ReachForGoalStep` | Action 1, step 20: in scenario 2 (Hellfire), room 0x23, the licker reaches for one of three fixed goal points (D_006DBCB0, picked by the event flag 0x85, 0x86 ... |
| `Licker_ApplyMotionMovement` | Moves the licker by the movement its animation gives this frame (root motion: unk4E4, the animation's own move), turned to its heading and tilt (unk90 and ... |
| `Licker_GetFacingAngle` | Returns which way the licker faces, as a heading (0x10000 a full turn): its heading (yaw); on the ceiling, its forward direction (D_006DBDA0, straight ahead) ... |

### [licker_hidden_and_react_f2.c](licker_hidden_and_react_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_HiddenSignalStep` | Action 5 (hidden), step 4: a licker that waits out of sight for a signal |
| `Licker_PickIdleStep` | Starts one of the licker's idle steps of action 1 (moving about) |
| `Licker_ReactToTarget` | The licker picks its next move toward its target |

### [licker_hit_and_wall_step_f1.c](licker_hit_and_wall_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_TakeHit` | Answers a hit on a licker |
| `Licker_StepOntoWallAhead` | Lets a moving licker step onto a wall it runs into |

### [licker_hold_target_step.c](licker_hold_target_step.c)

| Function | What it does |
|---|---|
| `Licker_HoldTargetStep` | Action 2 (attacking), step 3: the licker holds the character it caught |

### [licker_init_f1.c](licker_init_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_Init` | Action 0 of the Licker: initializes its ceiling height, surface alignment, timers, and starting action |

### [licker_jump_down.c](licker_jump_down.c)

| Function | What it does |
|---|---|
| `Licker_JumpDownStep` | Action 1 (moving about), step 14 (File 2: step 11): the licker jumps down from the ceiling to the floor |

### [licker_look_around.c](licker_look_around.c)

| Function | What it does |
|---|---|
| `Licker_LookAroundStep` | Action 1 (moving about), step 2: the licker stands still and turns its head to look around |

### [licker_motion_and_heading_f2.c](licker_motion_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_SetMotionF2` | Starts one of the licker's motions (animations) from a given frame |
| `Licker_GetHeadingToPoint` | Returns the direction (0x10000 is a full turn) from the licker to a point, as the licker sees it on the surface it clings to |

### [licker_move_and_heading_f2.c](licker_move_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `FlagTest` | Answers whether flag n is set in a bank of flags (yes/no marks the game keeps, 32 to a number) |
| `Licker_RunMovingAction` | Action 1 (moving about): runs every frame the licker is not attacking, hurt, down or hidden, and runs its step |
| `Licker_ChaseWalkStep` | Action 1 (moving about), step 5: the licker walks after its target |
| `Licker_ChaseRunStep` | Action 1 (moving about), step 6: the licker runs after its target |
| `Licker_RecoilStep` | Action 3 (hurt), step 1: runs every frame of the step after a middling hit |
| `Licker_ApplyMotionMovement` | Moves the licker by the distance its animation moves it this frame (rootMove: each motion carries its own movement, as a crawl carries the body forward) |
| `Licker_SnapToSurface` | Keeps the licker stuck to its floor, wall or ceiling |
| `Licker_PitchToSlopeF2` | Tilts the licker nose up or nose down (its pitch, rot[0]) to match the slope of the floor just ahead, so it crawls flat on stairs and ramps |
| `Licker_HideInFlaggedRooms` | Hides the licker in the Showdown 1 to 3 scenarios (0x15 to 0x17) while the story's event flag (flag bank 6) whose number is the room's number is set |
| `Licker_GetFacingAngle` | Returns which way the licker faces, as a turn (0x10000 a full turn) |

### [licker_pounce.c](licker_pounce.c)

| Function | What it does |
|---|---|
| `Licker_PounceStep` | Action 2 (attacking), step 2: the licker leaps at its target |

### [licker_primary_motion_ticks_f1.c](licker_primary_motion_ticks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_ReviveA` | Action 4 (down), step 1: the licker gets back up after lying on the floor (step 3) |
| `Licker_ReviveB` | Action 4 (down), step 5: as Licker_ReviveA, for a licker lying on its other side (step 7): its getting-up motion is 0x2E. Name: worked out from what it does |
| `Licker_CollapseA` | Action 4 (down), step 2: the licker collapses dead (it fell with no health left) |
| `Licker_CollapseB` | Action 4 (down), step 6: as Licker_CollapseA, for a licker falling on its other side: its dying motion is 0x2F, and a licker that does not come back lies on ... |
| `Licker_ChaseWithMotion6` | Action 1 (moving about), step 5: the licker walks after its target |
| `Licker_ChaseWithMotion7` | Action 1 (moving about), step 6: the licker runs after its target |

### [licker_probe_surfaces_f1.c](licker_probe_surfaces_f1.c)

**File 1 only.**

### [licker_reach_for_target.c](licker_reach_for_target.c)

| Function | What it does |
|---|---|
| `Licker_ReachForTargetStep` | Action 2 (attacking), step 1: the licker lashes out at its target from where it is |

### [licker_revive_and_surfaces_f2.c](licker_revive_and_surfaces_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_ReviveStep` | Action 4 (down), step 1: the licker gets back up after lying on the floor (step 3) |
| `Licker_ReviveOtherSideStep` | Action 4 (down), step 5: as Licker_ReviveStep, for a licker lying on its other side (step 7): you see it rise in its other getting-up motion (0x2E) |
| `Licker_StartActionSavingOld` | Starts the licker on a new action and step (File 2's Licker_ChangeAction) |
| `Licker_ApplyTiltAndMove` | Lines the licker up with the floor, wall or ceiling it holds on to and moves it for this frame, so you see it cling flat to the surface |

### [licker_sent_pose_f1.c](licker_sent_pose_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_GlideToSentPose` | Action 1 (moving about), step 21: online, the licker glides to the place and heading another player's console sent for it, so it looks the same on every screen |
| `Licker_StartEventAction` | In Hellfire (scenario 2), room 0x23 only: when the story sets event flag 0x85, 0x86 or 0x87, the licker walks to that flag's goal point (action 1, step 18, ... |

### [licker_start_and_recoil_f2.c](licker_start_and_recoil_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_WalkOntoCeilingStep` | Action 1 (moving about), step 14: the licker crawls up onto the ceiling |
| `Licker_RecoilFallStep` | Action 3 (hurt), step 2: after a hard hit on the floor |
| `Licker_LieDownStep` | Action 4 (down), step 4: runs every frame while the licker settles on the floor (motion 0x2D) |
| `Licker_AfterHitStep` | Goes on after a hit, when the flinch or recoil animation ends (Licker_Flinch, Licker_RecoilStep call it) |
| `Licker_StartFirstMotion` | Starts the first animation of a licker the room has just placed, so you see it in the right pose: one placed down (action 4) lies in motion 0x2C (lying, step ... |
| `Licker_RestoreStepMotion` | After the licker has crawled onto another surface, starts again the animation of the step it was in (kind, an action 1 step), so you see it carry on as before |

### [licker_start_and_update_f2.c](licker_start_and_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_InitF2` | Sets it up: the surface it hangs on, its health, and its first action by its set |
| `Licker_UpdateF2` | Runs the licker for one frame, in this order: its target's distance and direction; a hit it took; the step it is in; its movement, unless the step placed it ... |

### [licker_start_reach_f1.c](licker_start_reach_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_StartReach` | Starts the licker's leap toward `goal`: the farther the goal, the faster (up to 600 game units) |

### [licker_start_reach_f2.c](licker_start_reach_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_StartReach` | Starts the reach with its tongue: which motion, or a mix of two, by how steep the way to the target is, and how fast by how far |

### [licker_steer_off_surface_f1.c](licker_steer_off_surface_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_SteerOffSurface` | Turns the licker square to the edge it is about to cross, by at most its turn speed, so that it steps straight onto the next surface |

### [licker_steps_f1.c](licker_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Answers whether one yes/no mark (bit number `bit`, 0 to 31) of a number holding 32 such marks (word) is set |
| `Licker_ChangeSurfaceStep` | Action 1 (moving about), step 15 (File 2: step 12): the licker crawls from one surface onto another without stopping, so you see it climb from floor to wall, ... |
| `Licker_WalkToGoalStep` | Action 1 (moving about), step 18: in one Hellfire room the story's event flags 0x85 to 0x87 each send the licker to a goal point (Licker_StartEventAction) |
| `Licker_RestWhileFlagStep` | Action 1 (moving about), step 19: the licker rests in its crouch (motion 4, or 5 on the ceiling) at the goal the story sent it to |
| `Licker_ReturnFromHidingStep` | Action 5 (hidden), step 1: a licker that died and comes back later |
| `Licker_DropInStep` | Action 5 (hidden), step 2: the licker comes back by dropping from the ceiling |
| `Licker_BuildMatrixAndMove` | Places and turns the licker for drawing each frame, so you see it where it is, turned the right way and flat on its wall or ceiling |
| `Licker_RestoreStepMotion` | After the licker has crawled onto another surface, starts again the animation of the step it was in (kind, an action 1 step), so you see it carry on as before: ... |
| `Licker_GetHeadingToPoint` | Returns the direction (0x10000 a full turn) from the licker to a point, as the licker sees it on the surface it holds on to, so it can turn toward where it is ... |
| `Licker_ReactToTarget` | The licker picks its next move toward its target, unless the Hellfire event (Licker_StartEventAction) sends it to a goal first |

### [licker_steps_f2.c](licker_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_SideStepTurnStep` | Action 1 (moving about), step 7: the licker side-steps round its target |
| `Licker_SideStepTurnRepeatStep` | Action 1 (moving about), step 9 in File 2's table (File 1's copy is its step 12): the licker side-steps round its target again |
| `Licker_GlideToSavedPointStep` | Action 1 (moving about), step 15: online, the licker glides to the place and heading another player's console sent for it (the message stored them in its slide ... |
| `Licker_RunAttackAction` | Action 2 (attacking): runs every frame the licker attacks, and runs its attack step (act[1]) |
| `Licker_MeleeAttackStep` | Action 2 (attacking), step 0: the licker slashes at a target in reach |
| `Licker_RunHurtAction` | Action 3 (hurt): runs every frame the licker reacts to a hit, and runs its hurt step (act[1]) |
| `Licker_Flinch` | Action 3 (hurt), step 0: after a light hit |
| `Licker_RunDownAction` | Action 4 (down or dead): runs every frame the licker is down, and runs its down step (act[1]) |
| `Licker_FallDownStep` | Action 4 (down), step 0: the licker hits the floor |
| `Licker_LieStep` | Action 4 (down), step 3: the licker lies on the floor, forgetting whom it was after; nothing can hit or aim at it |
| `Licker_LieOtherSideStep` | Action 4 (down), step 7: as Licker_LieStep, lying on its other side (motion 0x30); it gets up by step 5 |
| `Licker_FadeOutStep` | Action 4 (down), step 8: a dead licker that comes back later fades away |
| `Licker_RunHiddenAction` | Action 5 (hidden): runs every frame the licker is out of play (waiting to appear, or dead and waiting to come back), and runs its hidden step (act[1]) |
| `Licker_HiddenStepEmpty` | Action 5, step 0 (File 2): does nothing |
| `Licker_HiddenStepEmptyOne` | Action 5, step 1 (File 2): does nothing |
| `Licker_HiddenStepEmptyTwo` | Action 5, step 2 (File 2): does nothing |
| `Licker_HiddenStepEmptyThree` | Action 5, step 3 (File 2): does nothing |
| `Licker_HideStep` | Action 5 (hidden), step 5: the licker is hidden and out of play for good: not drawn and not hit |
| `Licker_BuildMatrixAndMove` | Places and turns the licker for drawing each frame, so you see it where it is, turned the right way and flat on its wall or ceiling |

### [licker_take_hit_f2.c](licker_take_hit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_TakeHitF2` | Takes a hit: the damage, and which step it goes to by its surface and how strong the hit was |

### [licker_turn_and_hidden_steps.c](licker_turn_and_hidden_steps.c)

| Function | What it does |
|---|---|
| `Licker_WalkInStep` | Action 5 (hidden), step 3: a licker that died comes back by walking in at the room's respawn point (Licker_ReturnFromHidingStep picks this step) |
| `Licker_SideStepTurnRepeatStep` | Action 1 (moving about), step 12: the licker side-steps round its target |
| `Licker_TurnAwayStep` | Action 1 (moving about), step 10: the licker turns its back on its target |
| `tick_spin_in_place` | Action 1 (moving about), step 3: one of the licker's idle steps |
| `Licker_FadeOutStep` | Action 4 (down), step 8: a dead licker that comes back later fades away |
| `Licker_HiddenSignalStep` | Action 5 (hidden), step 4: a licker that waits out of sight for a signal |

### [licker_turn_onto_surface_f2.c](licker_turn_onto_surface_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `face_along` | Turns it to look from one place to another |
| `Licker_TurnOntoSurface` | Goes over to the wall, floor or ceiling that is right before it |

### [licker_update_f1.c](licker_update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_Update` | Runs the licker for one frame, in this order: its target's distance and direction; a hit it took; the step it is in; its movement, unless the step placed it ... |

### [licker_walk_route.c](licker_walk_route.c)

| Function | What it does |
|---|---|
| `Licker_WalkRouteStep` | Action 1 (moving about), step 1: one of the licker's idle steps |

### [probe_surfaces.c](probe_surfaces.c)

| Function | What it does |
|---|---|
| `Licker_ProbeSurfaces` | Looks for a wall near the licker to climb, when it turns to a surface (Licker_TurnToSurface calls it) |

### [reactions.c](reactions.c)

| Function | What it does |
|---|---|
| `Licker_TurnToSurface` | The Licker turns on the spot until it is square to a wall, then goes on to climb it |
| `Licker_RecoilAndFall` | The Licker is knocked off a wall or ceiling: it is pushed away from whoever hit it and drops to the floor |
| `Licker_StepHeadTrack` | The Licker's head turns a little further towards where it wants to look |
| `Licker_StepRandomHeadTrack` | The Licker looks about at random |

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface_vectors_f1.c](surface_vectors_f1.c)

**File 1 only.**

### [surface_vectors_f2.c](surface_vectors_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
