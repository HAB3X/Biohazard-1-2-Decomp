# Thanatos

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **thanatos**

**This folder:** Thanatos Tyrant (type 43).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data.c](action_data.c)

### [door_f1.c](door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthrough` | Places Thanatos at its room-entry door or spawn spot, waits out the door interaction timer, plays breakthrough motion 0x12, and resets its room entry state ... |

### [hit_shapes.c](hit_shapes.c)

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [thanatos.c](thanatos.c)

| Function | What it does |
|---|---|
| `count_frames_in_same_cell` | Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not tracked or when it steps into another cell, ... |
| `Thanatos_StepRampValue` | Steps the value at 0x1B4 toward its limit and stops there |
| `Thanatos_IsInStrikeFrames` | Tests whether the first motion layer is inside the strike window of one of four motions (the frame range where the blow lands) |
| `Thanatos_Hurt` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `Thanatos_Flinch` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `Thanatos_ReactToHit` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `Thanatos_ShowModelParts` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Thanatos_StartAction4Or7` | Puts the actor in action 7 or 4 (0xB in File 2) by its definition |
| `Thanatos_StaggerAndHold` | Plays stagger motions 0xC and 0x13, holds motion 0x19 for a difficulty-scaled duration, and recovers in 0x18 |

### [thanatos_f1.c](thanatos_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Thanatos_SetUp` | Action 0, setting up: runs the function of its current step |
| `Thanatos_Hidden` | Action 10: hides it and takes it out of play |
| `Thanatos_Roam` | Action 1, walking its route: runs the function of its current step |
| `filter_kind_by_distance` | Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or 200 |
| `Thanatos_GoToNextRoom` | Action 8, heading for the next room: runs the function of its current step |
| `Thanatos_ComeIntoRoom` | Action 9, coming into a room: takes it out of play and runs the function of its current step |
| `Thanatos_PlaceAtRoomEntry` | Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in 0x53 and 0x5B while event flag 0x3E or ... |
| `Thanatos_BurstIntoRoom` | Action 9, step 1: comes into room 0x53 or 91 |
| `turn_yaw_quarter_in_frame_window` | Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1 |
| `forward_actor_6f18a0_one` | Online, tells the others about this frame's event (unkC36) |
| `Thanatos_WaitIfNotRoomOwner` | When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns 0 |
| `func_006C4DA0` | Whether bit 0x40 of byte 0x143 is set |
| `test_actor_6f18a0_target_class_is_one` | Written this way so it rebuilds the original exactly; the game plays the same |
| `Thanatos_SlideToSavedSpot` | Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and in motion 4 when it is far, then goes back ... |
| `Thanatos_Update` | Written this way so it rebuilds the original exactly; the game plays the same |

### [thanatos_attack_f1.c](thanatos_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_WaitStep` | Plays the actor's current motion, waits out its timer and the end of the animation, then branches on the result of Thanatos_CompareFloorWithDoor: starts the ... |
| `Thanatos_Attack` | Runs the handler for the actor's sub-action and sets player flag 0x50 |
| `Thanatos_StrikeStep` | Action 2, steps 0, 1 and 3: strikes at its target with the step's motion (D_0023B2C0), turned toward it first when it is out of view, setting its two strike ... |
| `Thanatos_IsPathToTargetBlocked` | Tells whether something blocks the line from the actor to its current target (gThanatosTarget) |

### [thanatos_count_apart_frames.c](thanatos_count_apart_frames.c)

| Function | What it does |
|---|---|
| `Thanatos_Chase` | Copies the target's position into the actor and runs the handler for its substate; calls the exit step when it has no target |
| `Thanatos_CountTargetApartFrames` | Counts up how long the two sides have stood in different zones of the room (rooms 0x50 and 0x56 only) and clamps the count to three seconds |

### [thanatos_door_breakthrough_f2.c](thanatos_door_breakthrough_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthroughF2` | Thanatos comes into the room |

### [thanatos_get_room_floor_band.c](thanatos_get_room_floor_band.c)

| Function | What it does |
|---|---|
| `Thanatos_GetRoomFloorBand` | Which floor of a two- or three-floor room a point is on, or -1 |
| `Thanatos_TakeHit` | Takes a hit: damage, the hit effect, death, and the response to the hit |
| `Thanatos_OpenAndCrossDoor` | Opens or enters the target door in motions 0x17, 0x12, and 3 while sliding toward saved |

### [thanatos_hide.c](thanatos_hide.c)

| Function | What it does |
|---|---|
| `Thanatos_ChooseNext` | Picks its next action anew and gives it back its usual shadow and collision sphere; one that another player's console runs waits instead |
| `Thanatos_Hide` | Starts action 10: hidden, without a shadow and out of play |

### [thanatos_jump_in_room_step.c](thanatos_jump_in_room_step.c)

| Function | What it does |
|---|---|
| `Thanatos_JumpInRoomStep` | A jump step (act[2] 0xFF, 0 to 5): starts motion 0xE, and in room 0x50 or 0x56 leaps forward (15 or 8 game units a frame, 24 or 20 up, slowed by 4 or 3 a ... |
| `Thanatos_JumpHigherInRoomStep` | As Thanatos_JumpInRoomStep with a higher jump: 45 or 55 up at first (by the step of its route, 0xD88), falling 3 a frame, and it holds its pose as it lands |

### [thanatos_leap_into_room.c](thanatos_leap_into_room.c)

| Function | What it does |
|---|---|
| `Thanatos_LeapIntoRoom` | Thanatos leaps into the room |

### [thanatos_pick_calm_action.c](thanatos_pick_calm_action.c)

| Function | What it does |
|---|---|
| `Thanatos_SetTurnToPoint` | Sets the turn rate (0x9A) and the frame count (0xC) needed to face point p |
| `func_006C21E0` | Maps the frame of motion 0xC8 (low byte, bits 0x7E, so the 0x8C case never comes up) to 0x18, 0x1A, 0x28 or 0x2A; 0 for other frames or when the target is ... |
| `Thanatos_AdvanceRoute` | Advances the record route of this actor's slot, samples its first route point and updates the actor's record position from the resolved descriptor with a ... |
| `Thanatos_SlideToSpot` | One step (act[3]) of moving onto a spot over a number of frames: step 0 sets the forward speed so the walk covers the distance to the spot in `frames` frames ... |
| `Caterpillar_SlideToSpot` | The caterpillar's Thanatos_SlideToSpot: goes to `to` over `frames` frames and turns to `yaw`; the root motion a frame is worked out from a quarter of the time |
| `Thanatos_PauseAfterEntryStep` | Two-step timer tick (act[2] 0 and 1): sets a countdown, then calls Thanatos_ChooseNext and Enemy_ForgetTargets when it ends; runs the actor's animation and ... |
| `Thanatos_PickCalmAction` | Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses |
| `Thanatos_PickSpottedAction` | As Thanatos_PickCalmAction for a three-step row: also copies the row's fourth byte into the actor and clears the last step |
| `Thanatos_PickAttack` | As Thanatos_PickSpottedAction, also timing its next move from the actor's step row; for a player in danger (condition 2) step 2 becomes step 1 |

### [thanatos_pick_node_f2.c](thanatos_pick_node_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_PickRoomNode` | Picks the nav node Thanatos goes to in rooms 4, 0x50 and 0x56, by the floor it is on, once its wait is over |

### [thanatos_second_kind_steps_f2.c](thanatos_second_kind_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_PickActionFromTable` | Picks his next action from a table, by chance, by his variant and by whether his target is within 300 units |
| `Thanatos_ScriptedPatrolWalkStep` | Walks from nav point to nav point; every 30 frames he looks for a target, and picks an action when there is one |
| `Thanatos_ScriptedRouteAheadStep` | Runs from nav point to nav point until his time is up |
| `Thanatos_ScriptedChaseWalkStep` | Goes after his target, along the nav points while something is between them, and strikes in reach |
| `Thanatos_StepRunAfterTargetB` | Runs after his target for 240 frames, or until he is close to it |

### [thanatos_set_motion.c](thanatos_set_motion.c)

| Function | What it does |
|---|---|
| `Thanatos_SetMotion` | Starts motion from frame start, blending by blend, with each layer's motion bank as variation set has it |

### [thanatos_should_leave_f1.c](thanatos_should_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ShouldLeaveForTarget` | Decides whether Thanatos should jump to another level of the room |

### [thanatos_start_and_drop_in_f2.c](thanatos_start_and_drop_in_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_Init` | Starts him as his set says: in the room, waiting to drop in, to come in, or hidden |

### [thanatos_strike_and_die_f2.c](thanatos_strike_and_die_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDieB` | Dies: marks its set, plays its fall, turned round when it was in the middle of a turn, then its last motion; after a second and a half it sets the event flag ... |

### [thanatos_strike_step_f2.c](thanatos_strike_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_StrikeStepF2` | Action 2, steps 0, 1 and 3: Thanatos strikes at its target |

### [thanatos_turn_and_wait_f1.c](thanatos_turn_and_wait_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_TurnAndWaitStep` | Action 1, step 1: turns round with motion 7, then waits for a target (action 5) |
| `func_006C0840` | Starts action 7 (piece 0xFF) at the place and heading it has saved (0xD14, 0xD4C) |
| `Thanatos_IsRouteSetToSavedPlace` | Whether its route point (goalPos) is the place saved at 0xD14 |
| `Thanatos_IsRouteSetToDoor` | Whether its route point (goalPos) is where to stand for the door it is heading for (0xABC) |
| `Thanatos_Wait` | Action 5, waiting: goes for a target as soon as it has one, else runs the function of its current step |
| `Thanatos_RunTargetAction` | Action 7: runs the function of its current step, or picks another action when it has no target |
| `Thanatos_FindPlayerBehind` | Which of the four players it would notice within 500 behind it (turned half round for the test), or -1 |
| `test_actor_6f18a0_cached_target_range` | When the saved action is 1, 5 or 6, works out the way and the turn to the saved place, and whether it is more than 200 away |

Drafts that do not match the game yet: `Thanatos_CompareFloorWithDoor`.

### [thanatos_turn_and_watch.c](thanatos_turn_and_watch.c)

| Function | What it does |
|---|---|
| `Thanatos_TurnAndWatchTarget` | Plays motion 0x14 and watches the target: once it is far enough away and out of view, turns toward it until it is in view again |

### [thanatos_turn_head.c](thanatos_turn_head.c)

| Function | What it does |
|---|---|
| `Thanatos_TurnHeadToTarget` | Turns the Thanatos's head (bone 0x12) toward its target's head, 0x200 a frame on each axis |
| `Enemy41_TurnHeadToTarget` | Enemy type 41: turns its head to its target, no more than 0x380 a frame and not when the target is hidden or behind a wall, hardly wanted, or while its motion ... |
| `Enemy41_TurnHeadToTargetB` | The second kind of enemy type 41: as Enemy41_TurnHeadToTarget |

### [thanatos_update_f2.c](thanatos_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_UpdateScripted` | Runs one frame: its target and how far it is, a hit it takes, the action, its movement, its sounds and its head, and what the others are told |

### [thanatos_walk_steps_f2.c](thanatos_walk_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepWalkAbout` | Walks from nav point to nav point until his time is up, then chooses anew |
| `Thanatos_StepGoToSpot` | Goes to the spot he keeps; a player within 170 units on the way becomes his target |
| `Thanatos_StepGoAfterTarget` | Goes after his target, along the nav points while something is between them, and attacks in reach |
| `Thanatos_StepRunAfterTarget` | Runs after his target, or whoever comes near; he stops, or leaps, when his target is as far as his random number asks |

### [thanatos_walk_to_door.c](thanatos_walk_to_door.c)

| Function | What it does |
|---|---|
| `Thanatos_WalkToDoorStep` | Action 8, step 0: walks to the door to the next room, from route point to route point, and starts step 1 when it gets there |

### [thanatos_wander_step.c](thanatos_wander_step.c)

| Function | What it does |
|---|---|
| `Thanatos_WanderStep` | Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100 |

### [tick_actor_6f18a0_primary_three_fixed.c](tick_actor_6f18a0_primary_three_fixed.c)

| Function | What it does |
|---|---|
| `Thanatos_FlinchMotion10` | Plays motion 0x10 (turning the actor around when one motion had passed frame 40), then moves it on at the motion's event bit 0x40 |

Made by `tools/signs.py`.
