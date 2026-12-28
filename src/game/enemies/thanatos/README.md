# Thanatos

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [enemies](..) > **thanatos**

**This folder:** The Thanatos Tyrant (enemy type 43): it chases its target, strikes, and follows players from room to room.

## How it works

- **In the game:** Thanatos Tyrant, the huge tyrant that hunts the players: it chases its target, strikes, and follows players from room to room.
- **How:** Like every enemy, it keeps its action in `act[0]` and the step of that action in `act[1]`; once a frame (30 frames a second in play) its update runs the step it is in, and the step decides when to move on. Unlike most enemies it has actions for heading to the next room (8) and coming into one (9), and it knows which level of a room a point is on.
- **Data:** It comes into the room from a 96-byte record of the scenario's `.emd` file: its type, place, group, health row and how far it sees (from caprado's notes, not checked against our code; [FORMATS.md](../../../../docs/FORMATS.md)). Its hit points come from a table by type and difficulty (`game/weapons/damage_tables_f1.c`, `_f2.c`).
- **Read more:** [docs/enemies/thanatos.md](../../../../docs/enemies/thanatos.md), [FOLLOW_ONE_ENEMY.md](../../../../docs/FOLLOW_ONE_ENEMY.md), the enemy types in [VALUES.md](../../../../docs/VALUES.md), the enemy record in [FIELDS.md](../../../../docs/FIELDS.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [action_data.c](action_data.c)

### [door_f1.c](door_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthrough` | Action 9, step 0: Thanatos comes into the room |

### [hit_shapes.c](hit_shapes.c)

### [scripted_steps_f1.c](scripted_steps_f1.c)

**File 1 only.**

### [step_tables_f1.c](step_tables_f1.c)

**File 1 only.**

### [step_tables_f2.c](step_tables_f2.c)

**File 2 only.**

### [thanatos.c](thanatos.c)

| Function | What it does |
|---|---|
| `count_frames_in_same_cell` | Counts how many frames in a row Thanatos has been pushing against a wall without leaving one square of the floor, 8 by 8 game units: so how long it has been ... |
| `Thanatos_StepRampValue` | Moves a number of Thanatos's step by step towards its limit, and stops there |
| `Thanatos_IsInStrikeFrames` | Tells whether Thanatos's blow can land now: whether the animation it plays (its first layer: an enemy can play several animations at once, blended, and the ... |
| `Thanatos_Hurt` | Action 3, hurt: runs the hurt step Thanatos is in (the table jtbl_00707B20: a flinch, a bigger reaction or a stagger) |
| `Thanatos_Flinch` | Hurt steps 0 and 5: Thanatos flinches |
| `Thanatos_ReactToHit` | Hurt steps 1 and 2: Thanatos reacts to a harder hit |
| `Thanatos_ShowModelParts` | Every five seconds, turns Thanatos's first four model parts back on (its model is drawn in parts, and each part can be shown or hidden), or only the first ... |
| `Thanatos_StartAction4Or7` | Online: starts Thanatos's slide to the place another machine sent |
| `Thanatos_StaggerAndHold` | Hurt step 4: Thanatos staggers after a heavy blow |

### [thanatos_f1.c](thanatos_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Hands back the number it is given |
| `Thanatos_SetUp` | Action 0, setting up: runs its set-up step (the table D_0023B298: step 0 Thanatos_Init, still in machine code, which sets it up as it is placed; step 1 ... |
| `Thanatos_Init` | Action 0, step 0: sets it up when it appears |
| `Thanatos_Hidden` | Action 10, hidden: Thanatos is not drawn and nothing can touch it |
| `Thanatos_Roam` | Action 1, roaming: runs its roam step, from the table jtbl_00707AE0: 0 Thanatos_WanderStep (walking its route), 1 Thanatos_TurnAndWaitStep (turning round), 2 ... |
| `filter_kind_by_distance` | Whether an attack Thanatos picked (kind 1, 2 or 3; which swing each is has not been checked) still reaches its target: the answer is the kind, or 0 when the ... |
| `Thanatos_GoToNextRoom` | Action 8, heading for the next room: runs its step, from the table D_0023B2A0: step 0 Thanatos_WalkToDoorStep (walking to the door), step 1 ... |
| `Thanatos_ComeIntoRoom` | Action 9, coming into a room: while it comes in, nothing can hit it and the players' aim (and partners') skips it |
| `Thanatos_PlaceAtRoomEntry` | Puts Thanatos where it comes into the room, when it does not come through a door |
| `Thanatos_BurstIntoRoom` | Action 9, step 1: Thanatos bursts into room 83 or 91 (0x53 or 0x5B) the first time |
| `turn_yaw_quarter_in_frame_window` | When a new motion starts while Thanatos plays the motion named in D_0070950A, between its frames 240 and 770 (8 to about 26 seconds in): Thanatos is turned a ... |
| `forward_actor_6f18a0_one` | Online: sends the other machines this frame's news about Thanatos (tellOthers, an event number its steps set; 0 sends nothing), while a game is under way (the ... |
| `Thanatos_WaitIfNotRoomOwner` | When another player's machine runs this enemy, makes it wait (action 5, step 0) for 2, 3 or 5 seconds (at random, from D_0023B2F0) and answers 1: the machine ... |
| `func_006C4DA0` | Whether the hit that landed carries the 0x40 mark of hitFlags (what makes a hit carry it has not been checked) |
| `test_actor_6f18a0_target_class_is_one` | Online: whether the action another machine sent for Thanatos (slideAct[0]) is one it may slide into: 1 (roam), 5 (wait) or 6 (chase) |
| `Thanatos_SlideToSavedSpot` | Action 4: online, Thanatos slides to the place another machine sent, over 20 frames (two thirds of a second), moving and turning in equal parts, playing motion ... |
| `Thanatos_Update` | Thanatos's whole frame: everything it does starts here |

### [thanatos_attack_f1.c](thanatos_attack_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_WaitStep` | Action 5, steps 0 to 2: Thanatos waits, playing a standing motion (the step's number is the motion: 0, 1 or 2) |
| `Thanatos_Attack` | Action 2, attacking: runs the attack step Thanatos is in (the table D_00707B10: steps 0, 1 and 3 are Thanatos_StrikeStep, step 2 Thanatos_TurnAndWatchTarget) ... |
| `Thanatos_StrikeStep` | Action 2, steps 0, 1 and 3: Thanatos swings at its target |
| `Thanatos_IsPathToTargetBlocked` | Tells whether a wall or other solid thing stands on the straight line from Thanatos to its target (gThanatosTarget): 1 when blocked, 0 when clear |

### [thanatos_chase_run_step_f1.c](thanatos_chase_run_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ChaseRunStep` | Action 6, step 1: Thanatos runs after its target, with an attack planned (act[3]) |

### [thanatos_chase_walk_step_f1.c](thanatos_chase_walk_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ChaseWalkStep` | Action 6, step 0: Thanatos walks after its target |

### [thanatos_count_apart_frames.c](thanatos_count_apart_frames.c)

| Function | What it does |
|---|---|
| `Thanatos_Chase` | Action 6, chasing: Thanatos goes after its target |
| `Thanatos_CountTargetApartFrames` | Counts how long Thanatos and its target have stood on different levels of the room, in rooms 80 and 86 (0x50 and 0x56) only |

### [thanatos_door_breakthrough_f2.c](thanatos_door_breakthrough_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepDoorBreakthroughF2` | Thanatos comes into the room |

### [thanatos_door_floor_f2.c](thanatos_door_floor_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_CompareDoorFloor` | Whether his next door is on another floor of the room: 0 there is no way, 1 the same floor, 2 above, 3 below |

### [thanatos_get_room_floor_band.c](thanatos_get_room_floor_band.c)

| Function | What it does |
|---|---|
| `Thanatos_GetRoomFloorBand` | Which level of a room with several levels a point is on, or -1 |
| `Thanatos_TakeHit` | Thanatos takes a hit that landed this frame: the damage, the hit's effect, and what it does about it |
| `Thanatos_OpenAndCrossDoor` | Action 8, step 1: Thanatos goes through the door it walked to |

### [thanatos_hide.c](thanatos_hide.c)

| Function | What it does |
|---|---|
| `Thanatos_ChooseNext` | Thanatos chooses what to do next, afresh: it clears its "hold back" byte (unkD65, which Thanatos_PickSpottedAction sets for a wait) and unkD68 (which stops ... |
| `Thanatos_Hide` | Hides Thanatos: it starts action 10, is not drawn, has no shadow and nothing can hit it |

### [thanatos_jump_in_room_step.c](thanatos_jump_in_room_step.c)

| Function | What it does |
|---|---|
| `Thanatos_JumpInRoomStep` | Action 7, step 1: Thanatos jumps to another level of the room to reach its target |
| `Thanatos_JumpHigherInRoomStep` | As Thanatos_JumpInRoomStep with a higher jump: 45 or 55 up at first (45 when its route point is 0x16), falling 3 a frame, and it holds its pose as it lands |

### [thanatos_leap_into_room.c](thanatos_leap_into_room.c)

| Function | What it does |
|---|---|
| `Thanatos_LeapIntoRoom` | Thanatos leaps into the room |

### [thanatos_pick_calm_action.c](thanatos_pick_calm_action.c)

| Function | What it does |
|---|---|
| `Thanatos_SetTurnToPoint` | Sets Thanatos turning to face point p: its turn each frame (turnStep, the field at 0x9A: rate times gFrameStep, the way that is shorter) and how many frames ... |
| `func_006C21E0` | Where in its stride Thanatos_WanderStep should start motion 4, when Thanatos, roaming, notices a far player |
| `Thanatos_AdvanceRoute` | Thanatos leaves through a door: its enemy set moves on along its route list (when it has one), and the set's entry moves to the room the door link b leads to, ... |
| `Thanatos_SlideToSpot` | Walks Thanatos onto a spot, using its spare number (act[3]) as its own two pieces: 0  set the forward speed so the walk covers the distance to `to` in `frames` ... |
| `Caterpillar_SlideToSpot` | The caterpillar's Thanatos_SlideToSpot: goes to `to` over `frames` frames and turns to `yaw`; the root motion a frame is worked out from a quarter of the time |
| `Thanatos_PauseAfterEntryStep` | Action 9, step 2: after coming into the room, Thanatos stands for 3 seconds (0xB4, 180 sixtieths), then chooses what to do, having forgotten everyone |
| `Thanatos_PickCalmAction` | Chooses what Thanatos does when no one has caught its eye |
| `Thanatos_PickSpottedAction` | Chooses what Thanatos does when it has spotted a player |
| `Thanatos_PickAttack` | Chooses Thanatos's attack |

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
| `Thanatos_SetMotion` | Starts one of Thanatos's motions (animations) at frame `start`, blending from the last one over `blend` frames |

### [thanatos_should_leave_f1.c](thanatos_should_leave_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ShouldLeaveForTarget` | Decides whether Thanatos should jump to another level of the room |

### [thanatos_start_and_drop_in_f2.c](thanatos_start_and_drop_in_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_Init` | Action 0, step 0: sets Thanatos up as he appears: his target is the first player in play, his steps and timers are cleared, and his enemy set's hidden step ... |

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
| `Thanatos_TurnAndWaitStep` | Action 1, step 1: Thanatos turns round |
| `func_006C0840` | Starts Thanatos going for its target (action 7, at piece 0xFF so it tells the others) from the place and heading it saved (the place in the three numbers at ... |
| `Thanatos_IsRouteSetToSavedPlace` | Whether its route point (goalPos) is the place it saved (the three numbers at 0xD14, which func_006C0840 starts it from) |
| `Thanatos_IsRouteSetToDoor` | Whether its route point (goalPos) is where to stand for the door it is heading for (standPos, the three numbers at 0xABC; this function reads the second and ... |
| `Thanatos_Wait` | Action 5, waiting: Thanatos stands still |
| `Thanatos_CompareFloorWithDoor` | After a wait, should Thanatos head for a door? It finds the next door on its route (Enemy_FindNextRouteDoorPose fills in where to stand, standPos at 0xABC, and ... |
| `Thanatos_RunTargetAction` | Action 7, going for its target: runs its step (the table D_0023B290: step 0 Thanatos_JumpHigherInRoomStep, step 1 Thanatos_JumpInRoomStep) and sets player flag ... |
| `Thanatos_FindPlayerBehind` | Which of the four players Thanatos would notice behind it, within 500 game units, or -1 for none |
| `test_actor_6f18a0_cached_target_range` | Online: can Thanatos slide to the place another machine sent? Only when the action sent (slideAct[0]) is 1 (roam), 5 (wait) or 6 (chase): then it works out the ... |

### [thanatos_turn_and_watch.c](thanatos_turn_and_watch.c)

| Function | What it does |
|---|---|
| `Thanatos_TurnAndWatchTarget` | Action 2, step 2: Thanatos plays motion 0x14 (which move that is has not been checked) and watches its target |

### [thanatos_turn_head.c](thanatos_turn_head.c)

| Function | What it does |
|---|---|
| `Thanatos_TurnHeadToTarget` | Turns Thanatos's head towards its target's head, so you see it watch the player |
| `Enemy41_TurnHeadToTarget` | Enemy type 41: turns its head to its target, no more than 0x380 a frame and not when the target is hidden or behind a wall, hardly wanted, or while its motion ... |
| `Enemy41_TurnHeadToTargetB` | The second kind of enemy type 41: as Enemy41_TurnHeadToTarget |

### [thanatos_update_f2.c](thanatos_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_UpdateScripted` | Runs one frame of a Thanatos that a room script drives (one with a variant number; Thanatos_Update calls this for him): it saves where he was, measures how far ... |

### [thanatos_walk_steps_f1.c](thanatos_walk_steps_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_StepWalkAbout` | Action 1, steps 2 and 3: Thanatos walks about, from route point to route point, each time to the neighbour that lies most nearly ahead of it ... |
| `Thanatos_StepGoToSpot` | Action 1, step 4: Thanatos heads back to the place it has saved (0xD14): straight when nothing is in the way, else by the route points, over twice its usual ... |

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
| `Thanatos_WalkToDoorStep` | Action 8, step 0: Thanatos walks to the door to the next room, from route point to route point (within 100 game units of one it takes the next), and goes ... |

### [thanatos_wander_step.c](thanatos_wander_step.c)

| Function | What it does |
|---|---|
| `Thanatos_WanderStep` | Action 1, step 0: Thanatos walks its route, from route point to route point |

### [tick_actor_6f18a0_primary_three_fixed.c](tick_actor_6f18a0_primary_three_fixed.c)

| Function | What it does |
|---|---|
| `Thanatos_FlinchMotion10` | Hurt step 3: Thanatos is knocked back |

Made by `tools/signs.py`.
