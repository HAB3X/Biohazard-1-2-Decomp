# Giant bee

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **giant bee**

**This folder:** Giant bee (type 6).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [flight.c](flight.c)

| Function | What it does |
|---|---|
| `GiantBee_SwoopAndBob` | Action 1, step 15: the bee swoops past its target |
| `GiantBee_GlideStopAndGo` | Action 1, step 16: the bee glides to a stop |
| `GiantBee_StingDive` | Action 2, step 1: the sting dive |

### [giant_bee.c](giant_bee.c)

| Function | What it does |
|---|---|
| `GiantBee_IdleStep` | Action 1, step 0: the bee idles in place |
| `GiantBee_WalkAboutStep` | Action 1, step 1: the bee walks about on its surface and turns away from edges and walls |
| `GiantBee_TakeOffStep` | Action 1, step 2: the bee takes off from the floor |
| `GiantBee_TakeOffFromWallStep` | Action 1, step 3: the bee lets go of a wall |
| `adjust_pursuit_height` | Moves a chasing bee up or down 10 or 5 units a frame |
| `GiantBee_ChaseTarget` | Action 1, step 4: the bee flies after its target, turning toward them and bobbing up and down |
| `descend_to_floor` | Lowers the bee 5 units, never below the lowest height it may go to (the floor) |
| `GiantBee_Descend` | Action 1, step 5: the bee flies forward while sinking |
| `GiantBee_EmergeOntoWallStep` | Action 1, step 6: the bee lands on a wall |
| `GiantBee_TurnInPlaceStep` | Action 1, step 8: the bee walks on the spot and turns about 1.4 degrees a frame (0x100), to the left or the right by timer0 |
| `GiantBee_WaitUnhittableStep` | Action 1, step 9: the bee hangs still in the air and nothing can hit it |
| `GiantBee_StandStep` | Action 1, step 10: the bee stands in its idle motion and counts down its wait |
| `GiantBee_FlyToPointHeightStep` | Action 1, step 13: the bee flies straight up or down, 8 units a frame, to 150 units above the point that bees of kind 1 stay near |
| `GiantBee_HoverNearPointStep` | Action 1, step 14: a bee of kind 1 hovers near its point (gGiantBeeHoverPoint) |
| `GiantBee_Attack` | Action 2, attacking: runs the attack step the bee is in (0 the dart, 1 the sting dive) |
| `GiantBee_Hurt` | Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (what it is for is not known yet) and runs the hurt step it is in |
| `GiantBee_FallAndLandStep` | Action 3, step 0: the bee is knocked down |
| `GiantBee_FallAndLandStepCopy` | Action 3, steps 1 and 2: the same as GiantBee_FallAndLandStep, line for line; the original has two copies |
| `GiantBee_FlinchInAirStep` | Action 3, step 3: the bee flinches in the air (motion 0xE) and flies on after its target (action 1, step 4) |
| `GiantBee_StaggerStep` | Action 3, step 6: the bee staggers (motion 0x15), then flies after its target again (action 1, step 4) |
| `GiantBee_Down` | Action 4, down or dead: nothing can hit the bee and players' aim skips it; runs the step it is in |
| `GiantBee_FadeAwayStep` | Action 4, step 0: the dead bee fades away |
| `GiantBee_Respawn` | Action 4, step 2: a dead bee that comes back |
| `GiantBee_WaitToAppearStep` | Action 5, step 2: the bee stays hidden until its enemy set is released |
| `GiantBee_Respawned` | Action 10, respawned: runs the step the respawn point gave the bee |
| `GiantBee_ReturnFromAboveStep` | A respawned bee comes back from above: shown at full colour, 400 units above the point bees of kind 1 stay near, then flies down to it (action 1, step 13) |
| `GiantBee_ChooseIdle` | Remembers the step the bee was in and picks its next idle step, by its kind (t->unk4): kind 0 uses GiantBee_PickNextMove, kind 1 GiantBee_StartHover |
| `GiantBee_PickNextMove` | Picks the next idle step of a bee of kind 0 |
| `GiantBee_StartHover` | The next idle step of a bee of kind 1: hover near its point (action 1, step 14), with its timers; tells the other players |
| `GiantBee_PlayMotionNoBlend` | Starts a motion at once (no blend from the last one) when it is not already playing, then moves the animation on one frame |
| `GiantBee_SteerOffSurface` | Turns a walking bee away from trouble |
| `save_surface_turn` | Remembers the bee's step and motion and starts action 1, step 7 (moving onto another surface); act[3] keeps the step to go back to |
| `start_surface_turn` | As save_surface_turn, starting step 7 at the given piece |
| `GiantBee_FollowSurfaceEdge` | Keeps a clinging bee on its surface as it walks |
| `turn_onto_wall` | Puts the bee on the wall it touched and starts action 1, step 7 (piece 2 from the floor, else piece 3) |
| `GiantBee_TurnOntoWall` | Looks 73 units ahead along the bee's movement and, when a surface it can hold on to is there, puts it on that wall (turn_onto_wall) |
| `GiantBee_FindWall` | Looks for the nearest wall around the bee |
| `surface_rotation` | Builds the bee's turn matrix m (a grid of numbers that holds a rotation): first its heading, then its line-up with the surface it holds on to |
| `Identity_F32` | Returns v as it is |
| `apply_root_motion` | Moves the bee by its animation's own movement (the root motion), turned by m |
| `GiantBee_MoveByMotion` | Moves the bee by the movement its animation gives this frame, tilted to the surface it clings to |
| `GiantBee_GetYawToPoint` | Returns the heading from the bee to a point |

### [giant_bee_f1.c](giant_bee_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_Move` | Action 1, moving about: brings up to date how interested the bee is in each player, then runs the step of action 1 it is in (the table gGiantBeeMoveSteps) |
| `GiantBee_DescendAndWatchStep` | Action 1, step 12: the bee lets itself down 10 units a frame |
| `GiantBee_SinkToFloor` | Action 3, steps 4 and 5: a hit bee drops |
| `GiantBee_FallFromWallStep` | Action 3, step 7: the bee is hit on a wall |
| `GiantBee_FallFromCeilingStep` | Action 3, step 8: the bee is hit on the ceiling |
| `GiantBee_DieOnFloorStep` | Action 3, step 9: the bee dies on the floor |
| `GiantBee_GetUpStep` | Action 4, step 1: the bee gets up (motion 0x15) and picks an idle step |
| `GiantBee_Hidden` | Action 5, hidden until its enemy set lets it appear: runs the hidden step it is in (the table gGiantBeeHiddenSteps), then sets enemy flag 0x100 (what it does ... |
| `GiantBee_StayHidden` | Action 5, steps 0 and 1: the bee stays hidden and out of play |
| `GiantBee_AppearOnWallNowStep` | Action 5, step 3: the bee stays hidden until its enemy set is released, then appears at once |
| `GiantBee_AppearOnWallStep` | Action 5, step 4: the bee stays hidden until its enemy set is released and the set's start delay has passed |
| `GiantBee_StartApproach` | The bee sets off toward its target: from a wall it pushes off (action 1, step 3), elsewhere it takes off (step 2) |
| `GiantBee_PickAttackOrMove` | A bee of kind 0 picks its next move at the end of a chase |
| `GiantBee_ReadStepOnly` | Does nothing in the game |
| `GiantBee_StartHitReaction` | Starts the hurt action (action 3) for a hit the bee lives through |

### [giant_bee_f2.c](giant_bee_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_DescendAndWatchStep` | Action 1, step 12: the bee lets itself down 10 units a frame |
| `GiantBee_SinkToFloor` | Action 3, steps 4 and 5: a hit bee drops |
| `GiantBee_NoteWaterBelow` | Looks for water below a falling bee: it probes for a water floor from 500 units above the bee and keeps its height |
| `GiantBee_PlaySplashSound` | Plays the splash (sound 0xD of bank 12, at the bee) once, when the falling bee reaches the water that GiantBee_NoteWaterBelow found |
| `GiantBee_DieOnFloorStep` | Action 3, step 9: the bee dies on the floor |
| `GiantBee_GetUpStep` | Action 4, step 1: the bee gets up (motion 0x15) and picks an idle step |
| `GiantBee_Hidden` | Action 5, hidden until its enemy set lets it appear: runs the hidden step it is in (the table gGiantBeeHiddenStepsF2), then sets enemy flag 0x100 (what it does ... |
| `GiantBee_StayHidden` | Action 5, steps 0 and 1: the bee stays hidden and out of play |
| `GiantBee_AppearOnWallStep` | Action 5, step 4: the bee stays hidden until its enemy set is released and the set's start delay has passed |
| `GiantBee_StartApproach` | The bee sets off toward its target: from a wall it pushes off (action 1, step 3), elsewhere it takes off (step 2) |
| `GiantBee_PickAttackOrMove` | A bee of kind 0 picks its next move at the end of a chase |
| `GiantBee_ReadStepOnly` | Does nothing in the game |
| `GiantBee_ApplyTiltAndMove` | Lines the bee's body up with the surface it holds on to and settles its move for this frame |

### [giant_bee_actions.c](giant_bee_actions.c)

| Function | What it does |
|---|---|
| `GiantBee_PlayMotion` | Starts one of the bee's animations (motions), blending in from the last one over 10 frames |
| `GiantBee_PickAttackNearPoint` | A bee of kind 1 (the kind that stays near one point) picks its next move |
| `GiantBee_StartAction` | Starts an action at a step: remembers the step it was in, sets the new step's timers and tells the other players (message 0x20, with its place and health, for ... |
| `GiantBee_TurnTowardTarget` | Turns the bee toward the point it stays near (a bee of kind 1) or toward its target (kind 0), by GiantBee_TurnBy |
| `GiantBee_TurnBy` | Turns the bee by the given angle, at most 18 degrees (0xCCD) a frame |
| `GiantBee_ChooseHitStep` | Starts the hurt action (action 3) for a hit that kills the bee, at the step for where it is: step 9 (die on the floor) on the floor, 7 (fall from the wall) on ... |
| `GiantBee_ChooseAttack` | Remembers the step the bee was in and picks its move toward its target, by its kind (t->unk4): kind 0 uses GiantBee_PickAttackOrMove, kind 1 ... |
| `GiantBee_FlyOn` | The bee flies on after an attack: a bee of kind 1 hovers near its point (action 1, step 14), kind 0 chases (action 1, step 4) |

Drafts that do not match the game yet: `GiantBee_SetStepTimers`.

### [giant_bee_dart_and_swoop_f1.c](giant_bee_dart_and_swoop_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_ApplyTiltAndMove` | Lines the bee's body up with the surface it holds on to and settles its move for this frame |
| `GiantBee_MoveInSwoop` | Moves the bee one frame along its flight heading (turnStep) in a swoop |
| `GiantBee_DartAttackStep` | Action 2, step 0: the bee's dart |

### [giant_bee_dart_and_swoop_f2.c](giant_bee_dart_and_swoop_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_DartAttackStep` | Action 2, step 0: the bee's dart |
| `GiantBee_MoveInSwoop` | Moves the bee one frame along its flight heading (turnStep) in a swoop |

### [giant_bee_move_f2.c](giant_bee_move_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_Move` | Action 1, moving about: brings up to date how interested the bee is in each player, then runs the step of action 1 it is in (the table gGiantBeeMoveStepsF2) |
| `GiantBee_CommitMovement` | Settles the bee's move for this frame |
| `GiantBee_FindWallAhead` | Looks for a wall the bee could hold on to, along a line len units ahead (turned yawOffset from its heading, and tilted with its pitch) |

Drafts that do not match the game yet: `GiantBee_SetStepTimers`.

### [giant_bee_steering_f1.c](giant_bee_steering_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v as it is |
| `GiantBee_CommitMovement` | Settles the bee's move for this frame |
| `GiantBee_FindWallAhead` | Looks for a wall the bee could hold on to, along a line len units ahead (turned yawOffset from its heading, and tilted with its pitch) |
| `GiantBee_SteerTowardPoint` | Flies the bee forward 20 units (gGiantBeeForwardStep) along its flight heading (turnStep) and turns that heading toward a point, by at most about 5.4 degrees ... |
| `GiantBee_Bob` | Bobs the bee up and down in the air |

### [giant_bee_steering_f2.c](giant_bee_steering_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v as it is |
| `GiantBee_SteerTowardPoint` | Flies the bee forward 20 units (gGiantBeeForwardStep) along its flight heading (turnStep) and turns that heading toward a point, by at most about 5.4 degrees ... |
| `GiantBee_Bob` | Bobs the bee up and down in the air |

### [giant_bee_update.c](giant_bee_update.c)

| Function | What it does |
|---|---|
| `GiantBee_Update` | Runs one frame of the giant bee |

### [giant_bee_wall_falls_f2.c](giant_bee_wall_falls_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `GiantBee_FallFromWallStep` | Action 3, step 7: the bee is hit on a wall |
| `GiantBee_FallFromCeilingStep` | Action 3, step 8: the bee is hit on the ceiling |
| `GiantBee_AppearOnWallNowStep` | Action 5, step 3: the bee stays hidden until its enemy set is released, then appears at once |
| `GiantBee_StartHitReaction` | Starts the hurt action (action 3) for a hit the bee lives through |

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [surface_vectors.c](surface_vectors.c)

### [turn_surface.c](turn_surface.c)

| Function | What it does |
|---|---|
| `GiantBee_ChangeSurfaceStep` | Action 1, step 7: the bee moves onto another surface round a corner, or between the floor, a wall and the ceiling |

### [update_f1.c](update_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `GiantBee_Init` | Places the giant bee in the room: sets its collision sphere, floor and ceiling bounds, posture alignment on walls or ceilings, or dead/hidden state from its ... |

### [wander_in_air.c](wander_in_air.c)

| Function | What it does |
|---|---|
| `GiantBee_WanderInAir` | Action 1, step 11: the bee wanders in the air |
| `GiantBee_DieInAir` | Action 3, step 10: a bee killed in the air falls (motion 0x10), lands on the floor (motion 0x13), plays its death motion (0x16) and goes to action 4: step 2 ... |
| `GiantBee_TakeHit` | The bee answers a hit |

Made by `tools/signs.py`.
