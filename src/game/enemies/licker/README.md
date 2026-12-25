# Licker

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **licker**

**This folder:** Licker (type 0).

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
| `Licker_BackAwayStep` | Action 1, step 11: the licker backs away from its target, keeping its back to it, until timer1 runs out, then picks its next move |
| `Licker_WalkOntoCeilingStep` | Action 1, step 17: the licker walks (motion 7) until it clings to the ceiling (posture 2), then picks an idle step |
| `Licker_RecoilStep` | Action 3, step 1: the licker reels back from a hit (motion 0x22) |
| `Licker_RecoilFallStep` | Action 3, step 2: the licker reels back and falls (motion 0x23) |
| `Licker_LieStep` | Action 4, step 3: the licker lies on the floor (motion 0x2C) |
| `Licker_LieDownStep` | Action 4, step 4: the licker settles on the floor (motion 0x2D) |
| `Licker_LieOtherSideStep` | Action 4, step 7: as Licker_LieStep, lying on its other side (motion 0x30); it gets up by step 5 |
| `Licker_HideStep` | Action 5, step 5: the licker is hidden and out of play: not drawn, not hit, not stopped by walls, not put on the floor, and its animation does not move it |
| `Licker_ChooseLieStepByHealth` | After the licker falls down (action 4, step 0 or 4): with no health left it collapses dead (step 2 after step 0, step 6 after step 4); otherwise it lies there ... |
| `Licker_PickResponseAction` | Picks how the licker answers its target |
| `Licker_PickStepVariant` | Picks the variant of the step the licker is starting (act[3]) |
| `Licker_SetStepTimers` | Sets how long the step the licker is starting lasts (timer1), then picks the step's variant |
| `Licker_SnapToSurface` | Keeps the licker stuck to its floor, wall or ceiling |
| `Licker_StartFall` | Starts the licker falling (for example dropping from the ceiling) |
| `Licker_TickBlendedMotion` | Moves the licker's animation on by one frame with two layers mixed: it runs the motion's events (sounds, effects), moves both layers on, mixes layer 0 in by ... |
| `Licker_StartFirstMotion` | Starts the first motion of a licker that has just been set up: a licker set up lying down (action 4) lies in motion 0x2C (step 3) or 0x30 (other steps); any ... |

### [licker_align_and_move_f1.c](licker_align_and_move_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_AlignAndMove` | The licker's update wrapper: in action 1, step 15 it remembers its position, then rebuilds its up-direction alignment and builds its matrix and moves it |

### [licker_change_surface_f2.c](licker_change_surface_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_ChangeSurfaceStep` | Goes over to another surface: the motion by the one it had, and then the step it was told, on the new surface |

### [licker_choose_and_start.c](licker_choose_and_start.c)

| Function | What it does |
|---|---|
| `Licker_ChooseNextAction` | Picks the next action toward its target when a step has finished, unless (File 1 only) scenario 2 wants it elsewhere |
| `Licker_ChangeAction` | Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells the others |
| `Licker_SetMotion` | Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few motions); a motion that is playing already plays ... |
| `Licker_LeaveRestingPoseStep` | Stages 10 to 13 of act[2] that several steps share: motion 0x15 leaves the resting crouch, and motion 0x16 (0x17 on the ceiling) takes it up again, then the ... |
| `Licker_PickIdleStep` | Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), leaving its resting crouch first, then sets the step's ... |
| `Licker_ClearLookHistory` | Clears the numbers the look-around step keeps between frames |
| `Licker_AfterHitStep` | Goes on after a hit |

### [licker_choose_close_attack.c](licker_choose_close_attack.c)

| Function | What it does |
|---|---|
| `Licker_PitchToSlope` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Licker_ChooseCloseAttack` | Selects the licker's attack or reposition step from its posture (floor, wall, ceiling), bearing, and vertical gap |

### [licker_crouch_wait.c](licker_crouch_wait.c)

| Function | What it does |
|---|---|
| `Licker_CrouchWaitStep` | Action 1, step 13 (File 2: step 10) |

### [licker_dispatch_and_idle_steps.c](licker_dispatch_and_idle_steps.c)

| Function | What it does |
|---|---|
| `Licker_RunAttackAction` | Action 2 (attacking): shows the licker at full colour on its first frame and runs the step in act[1] |
| `Licker_RunDownAction` | Action 4 (down or dead): on its first frame shows it at full colour and sets it to hold on to the floor, then runs the step in act[1] |
| `Licker_RunHurtAction` | Action 3 (hurt): marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step in act[1] |
| `Licker_RunHiddenAction` | Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour, then runs the step in act[1] |
| `Licker_MeleeAttackStep` | Action 2, step 0 |
| `Licker_FallDownStep` | Action 4, step 0 |
| `Licker_WaitToComeOutStep` | Waits in its idle motion until its set record is released (gEnemySetsReleased), then, on the console that owns the room, tells the others and starts idling |
| `Licker_Flinch` | Action 3, step 0 |
| `Licker_IdleThenChooseStep` | Action 1, step 8 |
| `Licker_SideStepOppositeStep` | Action 1, step 9 |
| `Licker_IdleStep` | Action 1, step 0 |
| `Licker_SideStepTurnStep` | Step 7 of the Licker's "moving about" action (action 1): it side-steps while turning to face its target |
| `Licker_TurnToFaceTargetStep` | Action 1, step 4 |

### [licker_fall_from_surface.c](licker_fall_from_surface.c)

| Function | What it does |
|---|---|
| `Licker_FallFromSurfaceStep` | Action 3, step 4 |
| `Licker_KnockedOffSurfaceStep` | Action 3, step 3 |

### [licker_follow_surface.c](licker_follow_surface.c)

| Function | What it does |
|---|---|
| `start_surface_turn` | Remembers what the licker was doing and starts turning onto another surface, at the given piece |
| `face_along` | Turns the licker along the line between two points; when it crawls sideways, a quarter turn off it |
| `Licker_FollowSurfaceEdge` | Written this way so it rebuilds the original exactly; the game plays the same |

### [licker_goal_and_heading_f1.c](licker_goal_and_heading_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `IsBitSet` | Whether bit `bit` of a word is set (it only tests the bit) |
| `Licker_ReachForGoalStep` | Action 1, step 20 |
| `Licker_ApplyMotionMovement` | Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or ceiling it holds on to |
| `Licker_GetFacingAngle` | Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt |

### [licker_hidden_and_react_f2.c](licker_hidden_and_react_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_HiddenSignalStep` | Action 5, step 4 |
| `Licker_PickIdleStep` | Starts an idle step of action 1: from the plain idle it picks at random one of four idle steps (0 to 3), then sets the step's timers and tells the others |
| `Licker_ReactToTarget` | The licker picks its next action toward its target, idling when the target interests it too little and turning to face it first when it is well to the side |

### [licker_hit_and_wall_step_f1.c](licker_hit_and_wall_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_TakeHit` | Answers a hit on a licker |
| `Licker_StepOntoWallAhead` | Lets a moving licker step onto a wall it runs into |

### [licker_hold_target_step.c](licker_hold_target_step.c)

| Function | What it does |
|---|---|
| `Licker_HoldTargetStep` | Action 2, step 3 |

### [licker_jump_down.c](licker_jump_down.c)

| Function | What it does |
|---|---|
| `Licker_JumpDownStep` | Action 1, step 14 (File 2: step 11) |

### [licker_look_around.c](licker_look_around.c)

| Function | What it does |
|---|---|
| `Licker_LookAroundStep` | Action 1, step 2 |

### [licker_motion_and_heading_f2.c](licker_motion_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_SetMotionF2` | Starts a motion from a frame, blending -6 into motions 0x15 to 0x17 and 10 frames in action 1 (not from a few motions); a motion that is playing already plays ... |
| `Licker_GetHeadingToPoint` | Returns the heading from the actor to a point, by what it stands on (byte 0xBBB): the ordinary heading for 0, or for 1 and 2 the heading in a frame turned by ... |

### [licker_move_and_heading_f2.c](licker_move_and_heading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `FlagTest` | Is event flag n set? (The word is read into a local first: that is the original's operand order.) Name: worked out from what it does |
| `Licker_RunMovingAction` | Action 1 (moving): looks for players and enemies (all round when it is on the ceiling), picks a target in steps 4 to 11, shows the licker on a step's first ... |
| `Licker_ChaseWalkStep` | Action 1, step 5 |
| `Licker_ChaseRunStep` | Action 1, step 6 |
| `Licker_RecoilStep` | Action 3, step 1 |
| `Licker_ApplyMotionMovement` | Moves the licker by its motion's movement this frame, turned and scaled as the licker is, and tilted with the wall or ceiling it holds on to |
| `Licker_SnapToSurface` | Keeps the licker on its surface: looks 50 game units out from it and 100 into it and moves the licker onto the point hit, when that is a floor, wall or ceiling ... |
| `Licker_PitchToSlopeF2` | Pitches rot[0] to match the floor slope ahead while walking on the ground |
| `Licker_HideInFlaggedRooms` | Hides the licker in scenarios 0x15 to 0x17 while the event flag with the number of the room we see is set |
| `Licker_GetFacingAngle` | Returns which way it faces: its yaw, or on the ceiling a fixed direction turned by its yaw and its tilt |

### [licker_pounce.c](licker_pounce.c)

| Function | What it does |
|---|---|
| `Licker_PounceStep` | Action 2, step 2 |

### [licker_primary_motion_ticks_f1.c](licker_primary_motion_ticks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_ReviveA` | Starts motion 0x2A and clears the actor's counters, then picks its next action when the animation ends |
| `Licker_ReviveB` | Starts motion 0x2E and clears the actor's counters, then picks its next action when the animation ends |
| `Licker_CollapseA` | Starts motion 0x2B, then moves the actor to action 4, substate 8 or 3 by a saved flag when the animation ends |
| `Licker_CollapseB` | Starts motion 0x2F, then moves the actor to action 4, substate 8 or 7 by a saved flag when the animation ends |
| `Licker_ChaseWithMotion6` | Starts motion 6 and chases the target while its wait runs, steering away from walls, then chooses its next action |
| `Licker_ChaseWithMotion7` | Starts motion 7 and chases the target while its wait runs, steering away from walls, then chooses its next action |

### [licker_probe_surfaces_f1.c](licker_probe_surfaces_f1.c)

**File 1 only.**

### [licker_reach_for_target.c](licker_reach_for_target.c)

| Function | What it does |
|---|---|
| `Licker_ReachForTargetStep` | Action 2, step 1 |

### [licker_revive_and_surfaces_f2.c](licker_revive_and_surfaces_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_ReviveStep` | Action 4, step 1 |
| `Licker_ReviveOtherSideStep` | Action 4, step 5 |
| `Licker_StartActionSavingOld` | Starts an action at a step: remembers the old action, clears act[2] and act[3], sets the step's timers and tells the others |
| `Licker_ApplyTiltAndMove` | Builds its tilt from the surface it holds on to and moves it for this frame |

### [licker_sent_pose_f1.c](licker_sent_pose_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Licker_GlideToSentPose` | Glides an enemy to the pose another player sent over 20 frames, walking with motion 6 (7 when it is more than 200 away), then takes over the action and timers ... |
| `Licker_StartEventAction` | In scenario 2, room 0x23, event flag 0x85, 0x86 or 0x87 puts an actor in action 1, substate 0x12 with the flag's number in act[3], unless it is busy (act[1] ... |

### [licker_start_and_recoil_f2.c](licker_start_and_recoil_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_WalkOntoCeilingStep` | Action 1, step 14 |
| `Licker_RecoilFallStep` | Action 3, step 2 |
| `Licker_LieDownStep` | Action 4, step 4 |
| `Licker_AfterHitStep` | Goes on after a hit |
| `Licker_StartFirstMotion` | Starts the motion of a licker that has just been set up: lying down in action 4 (0x2C in step 3, else 0x30), else motion 0 |
| `Licker_RestoreStepMotion` | Goes back to the motion of the given step after the licker has changed to another surface (File 2's step numbers: File 1's 11 and 17 are 14 here, and 12 is ... |

### [licker_steps_f1.c](licker_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `IsBitSet` | Whether bit `bit` of a word is set (it only tests the bit) |
| `Licker_ChangeSurfaceStep` | Action 1, step 15 (File 2: step 12) |
| `Licker_WalkToGoalStep` | Action 1, step 18 |
| `Licker_RestWhileFlagStep` | Action 1, step 19 |
| `Licker_ReturnFromHidingStep` | Action 5, step 1 |
| `Licker_DropInStep` | Action 5, step 2 |
| `Licker_BuildMatrixAndMove` | Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own movement and the outside push stored for this ... |
| `Licker_RestoreStepMotion` | Goes back to the motion of the given step after the licker has changed to another surface |
| `Licker_GetHeadingToPoint` | Returns the heading from the licker to a point, as seen on the surface it holds on to |
| `Licker_ReactToTarget` | The licker picks its next action toward its target unless scenario 2 sends it elsewhere first, idling when the target interests it too little and turning to ... |

### [licker_steps_f2.c](licker_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Licker_SideStepTurnStep` | Action 1, step 7 |
| `Licker_SideStepTurnRepeatStep` | Action 1, step 9 in File 2's table (File 1's copy is its step 12) |
| `Licker_GlideToSavedPointStep` | Action 1, step 15 |
| `Licker_RunAttackAction` | Action 2 (attacking): on the first frame shows the licker at full colour, then runs the step in act[1] |
| `Licker_MeleeAttackStep` | Action 2, step 0 |
| `Licker_RunHurtAction` | Action 3 (hurt): marks the licker unhittable when it has no health, marks its enemy set as hurt, on the first frame shows it at full colour, then runs the step ... |
| `Licker_Flinch` | Action 3, step 0 |
| `Licker_RunDownAction` | Action 4 (down or dead): marks it unhittable when it has no health, on the first frame shows it at full colour and sets it to hold on to the floor, then runs ... |
| `Licker_FallDownStep` | Action 4, step 0 |
| `Licker_LieStep` | Action 4, step 3 |
| `Licker_LieOtherSideStep` | Action 4, step 7 |
| `Licker_FadeOutStep` | Action 4, step 8 |
| `Licker_RunHiddenAction` | Action 5 (hidden): makes it unhittable, switches its floor handling off, on the first frame restores full colour, then runs the step in act[1] |
| `Licker_HiddenStepEmpty` | Action 5, step 0 (File 2): does nothing |
| `Licker_HiddenStepEmptyOne` | Action 5, step 1 (File 2): does nothing |
| `Licker_HiddenStepEmptyTwo` | Action 5, step 2 (File 2): does nothing |
| `Licker_HiddenStepEmptyThree` | Action 5, step 3 (File 2): does nothing |
| `Licker_HideStep` | Action 5, step 5 |
| `Licker_BuildMatrixAndMove` | Builds the licker's matrix from its rotation (and the tilt of the wall or ceiling it holds), moves it by its own movement and the outside push stored for this ... |

### [licker_turn_and_hidden_steps.c](licker_turn_and_hidden_steps.c)

| Function | What it does |
|---|---|
| `Licker_WalkInStep` | Action 5, step 3 |
| `Licker_SideStepTurnRepeatStep` | Action 1, step 12 |
| `Licker_TurnAwayStep` | Action 1, step 10 |
| `tick_spin_in_place` | Action 1, step 3 |
| `Licker_FadeOutStep` | Action 4, step 8 |
| `Licker_HiddenSignalStep` | Action 5, step 4 |

### [licker_walk_route.c](licker_walk_route.c)

| Function | What it does |
|---|---|
| `Licker_WalkRouteStep` | Action 1, step 1 |

### [probe_surfaces.c](probe_surfaces.c)

| Function | What it does |
|---|---|
| `Licker_ProbeSurfaces` | Looks for a wall to hold on to: casts four lines out from the licker, one on each side along x and z, keeps the nearest wall hit, writes its normal and point ... |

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
