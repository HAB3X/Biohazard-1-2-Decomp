# Rooms

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **rooms**

**This folder:** Rooms: collision, objects, lighting, door slot motion, enemy sets walking between rooms, room sound tasks.

## How it works

- **In the game:** the rooms themselves: their walls and floors, the objects you push, the lights, doors that move as you pass, the routes enemies walk between rooms, and the room's sounds.
- **Data:** enemies walk the routes of the scenario's `rSS.rtp` file (points in each room, and routes from room to room; a route whose two rooms are the same is a loop inside the room). They come back at the points of its `rSS.epp` file: through a door, a wall, over an obstacle or out of a vent (from caprado's notes, not checked against our code; [FORMATS.md](../../../docs/FORMATS.md)).
- **How:** characters find their way across a room by the room's route nodes (`rooms.c`). Files with two digits use the last two digits of the scenario's number, so scenario 006 loads `r06.rtp`.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [collision/](collision) | Floor heights, walls and triangles of the room | 26 |
| [lights/](lights) | The room's lighting and fog | 59 |
| [objects/](objects) | Objects in the room, the grid they stand on, and pushing them | 125 |

## Files here

### [ask_and_answer_jobs_f2.c](ask_and_answer_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskWhenTwoFlagsAreUp` | Asks once event flag 35 and one of two more are set; before that it only says that nothing happens |
| `Job_AskWhenFlag35IsUp` | Asks once event flag 35 is set; before that it shows line 37 |
| `Job_AskWhenFlag35IsUpB` | Asks once event flag 35 is set; before that it shows line 27 |
| `Job_AskWhenFlag35IsUpC` | Asks once event flag 35 is set; before that it shows line 12 |
| `Job_AskThenTryToOpen` | Asks, then waits a second and sets its flag, or only says no while flag 4 of the player is not set |
| `Job_AskThenSetFlagWithSound` | Asks, and for yes sets its flag with a sound |
| `Job_OfferOneOfFourItems` | Asks whether to use the first of four items that the character has and that was not used yet, uses it up and sets its flag |
| `Job_OfferItemLeftAtSpot` | Asks whether to use an item that our character left at a spot, uses it up and sets a flag |

### [ask_to_use_item_jobs_f2.c](ask_to_use_item_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskToUseItemHere` | Asks a player who has item 0x2D1E whether to use it here, and for a yes uses it up and sets its flags; one without it is told what is missing |
| `Job_AskThenSetFlag` | Asks the player in front of a camera, and for a yes sets its event flag with a sound |

### [blink_lamp_job_f2.c](blink_lamp_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_BlinkLampForCharacter` | When its flag is set, lets a lamp of the room come on, go dim and come on again, with a sound and a word from the character |

### [bone_tree_setup_f2.c](bone_tree_setup_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Nav_NearestVisibleNode` | The route node nearest pos (in group, unless negative) that can be seen from pos: Nav_NearestNodeFiltered with choice mark 2 ("must be in sight") |
| `Nav_NearestNodeFacing` | The route node nearest pos (in group, unless negative), preferring one within 45 degrees of heading ang (0x10000 is a full turn): Nav_NearestNodeFiltered with ... |

### [climb_and_press_jobs_f2.c](climb_and_press_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RunClimb` | Has the player climb at a zone that no one else has claimed: he goes to the spot, climbs, and the zone's flag is set |
| `Job_RunPressAlong` | Shows lines one after another, with a sound for each, and waits for the button after every one; then it sets its flag |
| `Job_AskToResetSetCounter` | Shows how many are left of what an enemy set counts and asks whether to count one off |
| `Job_RunStandAtSpot` | Has the player stand at a zone that no one else has claimed; Mark says no, as he is too big for it |

### [create_type84_proxy_f2.c](create_type84_proxy_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `create_type84_proxy` | Turns the corners of the zone with its model, and works out the lines between them |

### [door_damage_and_zone_test_f2.c](door_damage_and_zone_test_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Flags_HasBit` | Whether a bit of a word is set |
| `Door_TakeDamage` | Takes damage off a door, or off one of the other things that can break: a door that is through opens, with its effect, when it is in the room that is shown |
| `Zone_ContainsCharacter` | Whether a zone has a point in it for this character: each kind of zone has a test of its own, such as whom it is for, whether its door is closed, or what is ... |
| `Zone_GetCentre` | Where the lines between the opposite corners of a zone cross, at the zone's height |

### [door_first_pose_f2.c](door_first_pose_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `F32_Sum` | The sum, the first one first |
| `set_door_slot_pose_from_first_key` | Puts the model of a door where the first two keys of its curve have it, turned, moved along either side, or raised |

### [door_init_slot_program.c](door_init_slot_program.c)

| Function | What it does |
|---|---|
| `start_door_slot_program_from_zone` | Starts a door slot's program |

### [door_slide_along_z_f2.c](door_slide_along_z_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `task_slide_door_slot_along_z` | Slides a door along its own way ahead by its keys, with its sounds, leaves it where it ends, and frees itself |

### [door_slot_motion_f1.c](door_slot_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Offset` | Adds by to base: a model's place plus this frame's slide |
| `start_door_slot_program_for_character` | Claims the slot of the door model for the character going through it and starts the program the character's door action asks for |
| `Door_EmptySlotStartHook` | Does nothing in File 1 |
| `task_slide_door_slot_along_z` | A task that slides the door's model forwards (along its own z) by the curve the character's motion group picks, playing the curve's sounds as the frames pass; ... |
| `task_swing_door_slot` | A task that swings the door's model about the up-down line by the curve the character's motion group picks, playing the curve's sounds as the frames pass |
| `set_door_slot_pose_from_first_key` | Puts a door slot's model where the first part of its curve puts it at the slot's time, without moving the slot on: the model is turned, slid or lifted by the ... |
| `task_slide_door_slot_in_two_moves` | A task that slides the door's model sideways (along x) by a curve (the second pair of the move lists), tells the task that started it when each part is done, ... |

### [door_slot_motion_f2.c](door_slot_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `start_door_slide_along_z_task` | For a player (type 0), starts the task that slides door model `model` forwards (along its own z); `set` picks the curve |
| `Offset` | Adds by to base |
| `set_door_slot_pose_from_first_key` | Puts a door slot's model where the first part of its curve puts it at the slot's time, without moving the slot on: the model is turned, slid or lifted by the ... |
| `task_swing_door_slot` | A task that swings the door's model about the up-down line by the curve the character's motion group picks, playing the curve's sounds as the frames pass |

### [door_spawn_splinters_f2.c](door_spawn_splinters_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Door_SpawnSplinters` | Lets ten splinters fly from a door that is hit, spread over its face, and a puff of dust with them |

### [enemy_action_dispatch_f2.c](enemy_action_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `run_enemy_action_handler` | Runs the handler for an enemy's action and tells the other players' machines what changed (Enemy_SendChangedMessage, with what the handler marked in ... |
| `tick_enemy_wait_step` | Counts down a zombie's wait at a stop on its route (timer0, counted once a frame at 30 a second) |

### [enemy_route_timers.c](enemy_route_timers.c)

### [enemy_set_route_steps_f2.c](enemy_set_route_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Room_FindRouteStep` | The next room on the way from one room to another in the scenario's routes, with the steps left and the door |
| `EnemySet_StartOnFixedRoute` | Starts an enemy set on the fixed route D_00753180: finds its room there and picks its first and last point; off the route when the room is not on it |

### [enemy_set_routes_f1.c](enemy_set_routes_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `run_hellfire_enemy_set_operation` | While the gate byte is 0, mode 0 chooses the enemy set's interaction step and mode 1 runs its route step; returns the step's result, or 0 |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `EnemySet_RunRouteSteps` | Runs one step of an enemy set's walk along its route of rooms, for a set that is not in our room: it waits at each point, passes doors and breaks those that ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `poll_enemy_set_two_way_door` | Checks that the route has a door to the target room in both directions |

### [enemy_set_routes_f2.c](enemy_set_routes_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EnemySet_MoveToRoomOnline` | Puts an enemy set in `room`. Only in an online session (submode 1 or 2) and for a set that is not scripted: it takes a route point for the move from its old ... |
| `search_room_route` | Searches the scenario's route graph depth first from room `from` to room `to`; D_0070E650 holds the rooms on the way, so none is entered twice |
| `get_enemy_type_route_value` | Returns the value that goes with an enemy type when it goes through a door (60 for most types) |
| `start_enemy_set_route` | Puts an enemy set on its route: finds its room in the route, moves it to the room's respawn point and on to the nearest route point and a jittered end point, ... |
| `poll_enemy_set_door_gate` | The gate of an enemy set walking along a route to room `to`: counts its wait down |
| `func_006B2B60` | The gate of an enemy set at a two-way door to room `to`: 0 when the route has no door either way; when its wait has run out, reloads the wait and puts the ... |
| `run_underbelly_enemy_set_operation` | The enemy set operation of Underbelly (scenario 10): for step 0 it starts the set's route the usual way (variant 0) or through EnemySet_RunRouteSteps (variant ... |
| `run_desperate_times_enemy_set_operation` | The enemy set operation of Desperate Times (scenario 15): for step 0 it starts the set's route the usual way (variant 0) or through EnemySet_RunRouteSteps ... |
| `Flags_HasBit` | !! Flags_HasBit |
| `Door_DamageAndTellOthers` | Damages a door when we play together, a fifth as much while it burns, and tells the others |
| `EnemySet_RunRouteSteps` | Moves a set of enemies along its route: it waits at each point, passes doors and breaks those that are shut, and when it has died or was left behind it comes ... |

### [five_splashes_job_f2.c](five_splashes_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_MakeFiveSplashes` | Makes a splash with its mark on the floor at each of up to five spots, and ends |

### [guide_and_count_jobs_f2.c](guide_and_count_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `IsWorldFlagUp` | Whether flag n of all the world's flags is set |
| `OwnRow` | Which row of a table by player is ours: our number alone, 0 when we play together |
| `Job_CheckGuideStep` | Whether step `step` of what the players are guided through is done: an item, a partner, a flag or the zombies |
| `Job_WatchDoorDamage` | Watches the health of a door: makes a sound and an effect at each blow, sets a flag at half of it and another when it breaks |
| `Job_FlagPlayersLowInRooms` | Sets the flag of player 1 or 2 when he is below 30 units in one of three rooms, and ends when both are set |
| `EnemySets_CountListed` | Counts the enemy sets of the kinds that count: `all` of them and those that are `gone`. Returns 1 while one is alive |
| `Job_SetFlagsWhenListedGone` | Sets as many flags as there are players, and one more when no enemy that counts is left |
| `Job_CountTimeLeft` | Works out how many frames of the half hour are left and keeps them; the last three minutes set a flag |
| `Job_EnableZonesOfRoom` | Turns on zones of this room, one of each eight by chance, by the difficulty |
| `Task_StartRoomSounds` | Starts the sounds that go with the room, then ends |
| `Job_WalkThroughList` | Goes through the list that its argument names, and does nothing with it |
| `Job_SpawnEffectOnRoomPlayers` | Keeps effect 0x1F going at the head of every player who is in the room: each player has a countdown, and at its end the effect is made again and the countdown ... |

### [leechman_room_route_f1.c](leechman_room_route_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Leechman_MoveToNextRoom` | When the record's wait runs out, moves its leechman to another room on its list: one that is open and holds fewer than two other leechmen; with no such room it ... |

### [lock_puzzle_jobs_f2.c](lock_puzzle_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_RunThreeDigitLock` | A lock with three digits: asks, lets the player set them, and sets a flag when they are those of the counter |
| `Job_RunFourDigitLockB` | A lock with four digits: one of 16 codes, by chance, is right |
| `Job_RunLetterLock` | A lock with four signs, digits or letters: one of 16 codes, by chance, is right |
| `Job_RunSignLock` | A lock with four letters, or four digits: one of 16 codes, by chance, is right |

### [model_curve_while_room_f2.c](model_curve_while_room_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ModelTask_MoveByCurvesHere` | Moves a model of the room by the ten curves of its row in the room's file (three angles, a place and a sound), and puts it back where that is asked for |

### [model_keys_f1.c](model_keys_f1.c)

**File 1 only.**

### [model_keys_f2.c](model_keys_f2.c)

**File 2 only.**

### [pick_music_for_enemy_set_job_f2.c](pick_music_for_enemy_set_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_PickMusicForEnemySet` | Changes the music while a set of enemies is about, and back when they are gone |

### [plate_puzzle_job_f2.c](plate_puzzle_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_RunPlatePuzzle` | Lets the player move plates to the one free place, along the ways that a table allows, until each is in its own |

### [player_zone_actions_f2.c](player_zone_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `handle_zone_action_phase` | The control check of steps 0x90 and 0x91 of action 1 in File 2 (the character holds at a door for a minute, Char_EndInteractionAndHoldF2) |
| `check_player_zones_and_idle` | File 2's control check (the test run each frame beside a step) for steps 0x21, 0x22, 0x25, 0x2F, 0x31, 0x38 and others of action 1: for a player (type 0) it ... |

### [push_zone.c](push_zone.c)

| Function | What it does |
|---|---|
| `Count_PushContact` | Each frame a player stands in an object's push zone facing it (within 45 degrees, an eighth of a turn) from a side it can be pushed from, counts the frames ... |
| `Zone_MarkTouchingCharacter` | Offers the character in an object's side area a climb onto it: it asks for action kind 1 (actionAskedKind; the action button then starts step 0x36, climbing ... |
| `Char_TurnToGridExitSide` | Offers the character on top of an object a climb down: it finds the side of the object the character faces (Zone_FindFacedBoxSide: one of four marks), and when ... |

### [question_and_hold_camera_jobs_f2.c](question_and_hold_camera_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_AskThenShowTwoCameras` | Asks the player; for a yes sets a flag, shows a camera for a second and another for two |
| `Job_HoldPlayerWithCamera` | Keeps the player where it is for a second with a camera of the room on, and a prompt until its flag is set |

### [raise_model_job_f2.c](raise_model_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_RaiseModelAsEventRuns` | Raises a model of the room in front of a camera while the player is held; at once when its event was over before |

### [room_camera_and_door_jobs_f2.c](room_camera_and_door_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_HoldCameraFlag26` | Once flag 0x04000000 is set, the job holds the camera it names, then shows its line for 110 frames |
| `Job_HoldCameraFlag27` | Once flag 0x08000000 is set, the job holds the camera it names, then shows its line for 110 frames |
| `Job_HoldCameraFlag29` | Once flag 0x20000000 is set, the job holds the camera it names, then shows its line for 140 frames |
| `Task_LightFollowPlayer` | Points the room's light the way a player faces, or against it; off, it gives the room's light back and ends |
| `Door_MendAndMoveSwitch` | Mends door n of the room we are in and moves its switch to where the room's door bits say |
| `Effect_StartFiveFlares` | Starts five flares for an owner at a place: effect 0x15 at a place of kind 4, else 0x14 |
| `Char_StepLeaveGame` | Motion kind 0xA0: a character that is out of the game |

### [room_door_and_choice_jobs_f2.c](room_door_and_choice_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_ShowDoorDamage` | Shows a door being damaged: fragments and a sound at each blow, by the room, and its flag once it is broken |
| `Job_AskToSetFlag` | Asks the player and sets a flag with a sound for a yes |
| `Job_AskAndClaim` | Asks the player, and for a yes claims the thing: its flag is set, or a line says that someone else has it |
| `Job_AskWithCamera` | Asks the player with a camera of the room on, and sets a flag with a sound for a yes |
| `Job_ShowCameraUntilFlag` | Shows a camera and a prompt for a second, the player still |
| `Room_TurnModelByFlag` | Turns a model of the room one way while a flag is set and back when it is not, over 10 frames, with a sound |

### [room_flag_and_claim_jobs_f2.c](room_flag_and_claim_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_Test` | Whether event flag n is set |
| `Bank_SetFlag` | Sets flag n of a bank |
| `Job_RollThreeDigitCode` | Rolls a code of three digits, all different and none 0, and sets the scenario's flags 0x50 to 0x59 for its digits |
| `Job_RollFlagByDifficulty` | Sets one of the job's flags by chance, the first one less often when difficulty byte 0x47C8E0 is not 2, then two more |
| `Job_HoldCameraForTime` | Holds a camera of the room for so many frames, the player still; a player who is out ends it |
| `Job_SwapRoomModels` | Hides the room's model 3 and shows model 4, which rises; 8 frames later the scenario's job starts |
| `Job_ClaimSpot` | Claims a spot for our player and sets a flag when it is given; ends when the player is busy or another one has it |
| `Job_EndPlayerByScript` | Once per number: ends a player's part as the script says, by no health left, a full virus gauge or a flag of the player |

### [room_jobs_f2.c](room_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_StartCallbackAndRelease` | Starts the task that runs Task_StepModelByTwoCurves, with the picture the job names, then ends the job and lets our player go on (reaction 0) |
| `Job_RunClaimSteps` | Runs the handler of the job's step; when its player has flag 0x04000000 or is in motion kind 0x16 or 0x3B, the thing it claimed is given back and it goes to ... |
| `Job_ShowObtainedFile` | Shows the file our player has just found and marks it found: the player waits (reaction 5), then goes on |
| `Job_RollSoundAndFlag` | One chance in args[4]: sets the job's player flag and plays its sound at its place |
| `Job_StartThreeEffects` | Calls Shot_CreateAt with effect 5 at three set places, then ends the job |
| `RoomPart_TurnByTimer` | Turns a part of the room about the upright axis by its timer, and leaves it where the room has it |
| `Job_SendToListedSpot` | Gives the character the place and heading that the list has for this scenario and the job's number, and has it walk there (reaction 0x18) |
| `Job_RunFirstUnsetStep` | Runs the first of ten steps whose event flag is not set yet, and sets the flag once Job_CheckGuideStep says it is done |

### [room_lock_and_prompt_jobs_f2.c](room_lock_and_prompt_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `CodeMenu_TakeInput` | Takes the input of a code of four digits: up and down change a digit from 0 to max, left and right choose one, the action button goes on and the back button ... |
| `Job_RunFourDigitLock` | Runs a lock of four digits: the right code sets a flag of the scenario with a sound and a line |
| `Job_FlickerModelByFlag` | Makes a model of the room flicker with a sound every 20 frames while a flag is set |
| `Job_ShowTwoCamerasAndPrompt` | Once a flag is set, shows one camera for 40 frames, then the fourth with a prompt |
| `Job_ShowCameraAndPrompt` | Shows a camera and a prompt for a second, the player still |
| `Job_ShowCameraAndPromptB` | Job_ShowCameraAndPrompt that a second player's state ends as well |
| `Job_RollOneOfThree` | Rolls which of up to three things happens and sets its flag |
| `Job_KeepDoorWhole` | Keeps a door's health at 1000 and shakes its model at each blow, until the scenario's flag breaks it |
| `Job_UseItemAtSpot` | Uses an item at a spot: the player who claims it loses the item and sets the flags |
| `Job_FlagActionInZone` | Sets a flag when a player does action 0x2C in a zone, for 90 frames each; it clears another flag as long |
| `CodeInput_EditDigits` | Lets the player set a code of four digits: up and down change one, left and right go to the next |

### [room_model_and_choice_jobs_f2.c](room_model_and_choice_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSet` | Whether event flag n is set |
| `Job_ShowDoorBlows` | Shows the blows a door takes: a sound and dust at each one, others when it breaks, and then its flag |
| `Job_ShowDoorBlowsB` | Job_ShowDoorBlows for doors with a table of their own for the dust |
| `Job_RaiseModelWithPrompt` | Shows a camera and a prompt, raises a model of the room and waits a second |
| `Job_RaiseModelWithCamera` | Shows a camera for a second while a model of the room rises, then sets a flag of the player |
| `Job_TurnTwoModelsUntilRoll` | Turns two models of the room a step each time a flag of the scenario comes, until the number it rolled is reached; then sets its event flag |
| `Job_ShowCameraWithTwoSounds` | Shows a camera with two sounds, 20 frames apart, and three seconds later a prompt |
| `Job_ShowCameraForASecond` | Shows a camera for a second, with a prompt until its flag is set |
| `Job_AskWithCameraOnce` | Asks the player with a camera of the room on, and for a yes sets a flag that was not set, with a sound |
| `Job_AskWithCameraAndLine` | Asks the player with a camera of the room on, and for a yes sets two flags of the player, with a line or a sound |

### [room_switch_animation.c](room_switch_animation.c)

| Function | What it does |
|---|---|
| `Switch_StartFromZone` | Puts switch n at rest, done, at the start of the program that its door zone picks, and ties the zone's model to it: the player sees the door or lift standing ... |

### [room_switch_tables_f1.c](room_switch_tables_f1.c)

**File 1 only.**

### [room_switch_tables_f2.c](room_switch_tables_f2.c)

**File 2 only.**

### [room_timed_jobs_f2.c](room_timed_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_Test` | Whether event flag n is set |
| `Job_ShowFiveModelPairs` | Shows five pairs of the room's models again, a pair every 15 frames, then ends the job |
| `Job_PlayTwoChanceSounds` | Plays sound 0x68 or 0x69 by chance, twice, 32 frames apart, then sound 0x6A, and ends the job |
| `Job_AlternateTwoSounds` | Plays sounds 0x6D and 0x6E by turns, 150 and 900 frames apart |
| `Job_SendPlayerThroughDoor` | After 150 frames with the camera held, sends our player through the room's door 0 to the place the job names |
| `Job_RepeatEffectWhileFlags` | While the job's event flag and world flag are both set, starts effect 6 at our player every args[2] frames; ends when no effect can be made |
| `Job_SetFlagIfPlayerInZone` | Sets the job's flag when a player in action 1, step 0x2C stands in the zone of kind 0xC with the job's number |

### [room_variant_schedule_f2.c](room_variant_schedule_f2.c)

**File 2 only.**

### [rooms.c](rooms.c)

| Function | What it does |
|---|---|
| `Nav_ReadNodes` | Reads the route nodes out of the room's file |
| `Nav_ResetNodes` | Empties the room's route nodes: all 32 cleared, with no neighbours (-1) and a count of 0 |
| `Nav_SetUp` | Sets the room's route nodes up from f, the room file's section on nodes |
| `Nav_GetCount` | How many route nodes the room has |
| `Nav_GetNodes` | The room's route nodes |
| `Nav_GetNextNode` | Which node to walk to next, going from the start node (from) toward the goal node (to): read from the room's next-node table (0xFF: no way there) |
| `Nav_GetNodePos` | Writes route node i's spot into out |
| `Nav_CountDistinctNeighbours` | How many different neighbours route node n has |
| `Nav_NearestNode` | The route node nearest the spot pos, of any group (-1: none) |
| `flGetHierarchySI` | The route node nearest the spot pos among those of one group (any group when group is negative; -1: none) |
| `Nav_NearestNodeFiltered` | Finds the route node nearest the spot pos, with choices |
| `Nav_NeighbourToward` | Picks the next route node for a wandering character to walk to, heading roughly one way |
| `Nav_RandomNeighbour` | Picks the next route node for a wandering character to walk to, at random |
| `Nav_NextPoint` | Finds where to walk next on the way from spot b to spot a, through the room's route nodes |
| `Nav_NextPointInSight` | As Nav_NextPoint, for a character o that must have a clear line to where it walks |
| `Nav_NextPointInSightNoArg` | The same as Nav_NextPointInSight, without its unused second argument: the same steps, line for line |

### [rooms_2.c](rooms_2.c)

| Function | What it does |
|---|---|
| `Room_ChooseRecordStep` | Picks the next step (o's byte 0x18) for an enemy set entry that is not enabled (8), marked by bits 1 and 2 of 0x45 (0x14 to 0x16) or free to walk (its route is ... |
| `func_005A1250` | Returns 0 |
| `Record_AdvanceWorkTimer` | Counts a record's timer up and, once it passes its limit in seconds, sets the class's event flag and deactivates the record |
| `EnemySet_WriteFixedSpawnPosition` | Writes the scenario's fixed position for an enemy set entry (by its byte 0x34) into it when the entry is enabled (byte 0x2E), and marks in w whether it did; ... |
| `EnemySet_WriteFixedSpawnPositionOnce` | The same, but only the first time the entry is enabled, and without clearing the mark |
| `Enemy41_PlayMotionEvents` | The animation events of enemy type 41 (not identified yet): in two of its animations its attack starts on one frame, with a sound that depends on what it is ... |
| `initialize_and_relocate_collision_grid` | Sets up the first grid from the room's file: copies its header, empties the objects' triangles and turns the cells' offsets into pointers |
| `initialize_and_relocate_floor_grid_b` | Sets up the second grid the same way, without emptying the objects' triangles |
| `Epp_LookUpRespawnPoint` | Looks up one 0x14-byte entry in the room's enemy respawn point file (.epp): the table is rows of (room, variant, offset) ending at 0xFF |
| `route_item_to_npc_step_b6_or_b8` | Starts NPC step B6 for item 0x193 or step B8 for item 0x3201 and tells the others; returns 0 for any other item |
| `start_switch_motion_c` | Starts the animation of switch n (from 0xC, by its zone's direction; 0x18 or 0x19 for types 1 and 3) |
| `start_switch_motion_1d` | Starts the animation of switch n (from 0x1D, by its zone's direction; 0x21 or 0x22 for types 1 and 3) |
| `Scenario_PlaySoundAtPosition` | Plays a sound at a position: its number is the scenario's byte for the slot, with the extra bits added |
| `EnemySet_TakeOffRoute` | Takes an enemy set off its route and tells the other players |
| `EnemySet_PlaceOnRoute` | Starts an enemy set on its route: finds its room in the route, picks its first point and publishes its position |
| `Crow_Update` | Runs a crow/variant-E enemy's per-frame hit, floor-height, action table, displacement, and sync steps |

### [rooms_route_cursor.c](rooms_route_cursor.c)

| Function | What it does |
|---|---|
| `EnemySet_PlaceInRoom` | Puts a wandering enemy on the route points of the room it is in, when that room has any |
| `EnemySet_CanPassNode` | Answers 1 when a wandering enemy may walk on past route node n, else 0 |
| `RouteNode_PointByte` | Reads route node node's byte for the point a character has reached (its timer2 counts the points), from the game's list of route bytes (per node: how many ... |
| `EnemySet_SendIntoRoom` | Sends a wandering enemy through the door into the next room on its way to room to |
| `EnemySet_WaitThenSendIntoRoom` | A wandering enemy waits by the door, then goes through it on its way to room to |
| `EnemySet_WaitAtDoor` | A wandering enemy held up at a door on its way to room to: it pushes at the door and goes through once it is free |
| `EnemySet_RunRouteWork` | Runs an enemy set's route work, by its route kind (0 to 3) |
| `Play_DoNothingEachFrame` | Does nothing |
| `Switch_SetUpFromZone` | Gets switch n ready to move, as its door zone says: which program it plays (by the zone's type), its model, and the first move kind and curve |
| `Switch_RestartCurve` | Starts switch i moving again on the curve its program has reached (its program and step stay as they are) |
| `Switch_StartCurveNumber` | Starts switch i moving on curve v, whatever its program says (a fixed list in the game turns v into the curve) |
| `EnemySet_ArriveInRoomAndTell` | Moves a wandering enemy into room node and tells the other players |

### [rooms_route_lists.c](rooms_route_lists.c)

| Function | What it does |
|---|---|
| `EnemySet_FindRouteList` | Finds the list of rooms an enemy set walks round, for the scenario being played |
| `Route_FindRoom` | Finds where a room is on a route list |
| `Route_RoomsEitherSide` | Finds the rooms just before and just after a place on an enemy's route, so the game knows where it came from and where it goes next |
| `EnemySet_StartRouteWait` | Starts an enemy set's wait before it walks on: its own wait number (from the set) times 10 frames, so each unit is a third of a second at 30 frames a second; ... |
| `EnemySet_RouteWaitValue` | How many frames an enemy of this type waits at a closed door before it tries again: 30 (1 second at 30 frames a second) for most types, 90 (3 seconds) for ... |
| `EnemySet_Respawns` | Answers 1 when this enemy comes back after it dies (the set's respawn byte is 1), else 0 |
| `EnemySet_StartRouteWork` | Puts a wandering enemy on its route at the start: picks the route point nearest to where it stands and a point to walk to, starts its wait, and records its new ... |
| `EnemySet_InitRouteWorkPhase` | Picks the first step of an enemy set's route work, by its state |
| `EnemySet_AdvanceRouteCursor` | Moves an enemy set on to the next room of its route list (its place on the list), back to the first room after the last |
| `EnemySet_DeadRespawnsNoTimer` | Answers 1 when an enemy set is dead, comes back after it dies (its respawn byte is 1) and has no wait timer running (its timer reads 0xFF, "off"), else 0 |

### [rooms_route_search.c](rooms_route_search.c)

| Function | What it does |
|---|---|
| `Room_NextRoomOnRoute` | Finds which room to go to next on the way from one room to another, and by which door: used to send an enemy or a person on towards a room that is not next door |
| `search_room_route` | Searches the scenario's route table for a way from one room to another, trying each neighbour in turn and going deeper from it (up to 128 rooms deep) |
| `Route_FindNodeList` | Finds a room's entry in a route table |
| `Room_NodeNamesNeighbour` | Tells whether a room's route entry has a neighbour with a given door number (the second of its three bytes) |
| `Coll_CellQuarter` | Tells which quarter of its square of the room's floor grid a place is in |
| `Coll_IsOverGrid0` | Tells whether a place lies over the room's first floor grid |

### [route_points.c](route_points.c)

| Function | What it does |
|---|---|
| `Route_PickPointNearby` | Picks a spot up to 70 units round point k of the path that leads through a room from one room to another (to -1: any) |
| `Route_FindNearestPoint` | Finds which point of the path through a room, from one room to another, is nearest to a place; for a set that starts in the room, any path to that other room ... |

### [scenario_callbacks_f1.c](scenario_callbacks_f1.c)

**File 1 only.**

### [scenario_callbacks_f2.c](scenario_callbacks_f2.c)

**File 2 only.**

### [scenario_flag_jobs_f2.c](scenario_flag_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `EvFlag_IsSetU` | Whether event flag n is set |
| `Job_TurnToNextFlag` | Finds which flag of a row has changed, or turns to the next one when it is time, and starts what belongs to it |
| `Job_AskThenToggleFlag` | Asks whether to throw a switch, with a camera of the room, and turns its event flag on or off |
| `ModelTask_SwingByKeys` | Swings a model of the room by a table of keys, with a sound as it starts |

### [scenario_room_tasks_f1.c](scenario_room_tasks_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Identity_F32` | Returns v unchanged |
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `below_freezing_play_yaw_limit_sound` | Follows the model of the kind this job's variant names; when its yaw passes the variant's threshold (one way, then the other) requests a sound and waits ten ... |
| `below_freezing_play_ambient_sound` | Every 30 frames plays one of two sounds at a fixed position |
| `below_freezing_play_kind16_sound` | Follows the first model of kind 16: every 20 frames that its first parameter is not positive, requests sound 0x44 at the model's position (its anchor matrix ... |
| `below_freezing_play_low_param_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it when either of its second and third parameters is at or below the ... |
| `below_freezing_play_flag_sounds` | Task step: plays sound 0x49 when event flag 0x40000 is set; otherwise, for variant 1, reserves room sound 0x47 at a fixed spot |
| `below_freezing_play_fixed_sound` | Task step: plays sound 8 of bank 1 at a fixed position and ends the task |
| `below_freezing_reserve_side_sound` | Reserves a room sound record at the fixed spot of the side the job's variant names (0 or 1), with that side's sound number, and ends the task |
| `below_freezing_wait_for_event_sound` | Task step: waits for flag 0x100000 and then plays sound 0x20 of bank 1 and ends the task |
| `hive_play_height_sound` | Follows the model of the kind this job's variant names and requests one of two sounds from it: for variant 0 when its third parameter sits between the small ... |
| `hive_play_ambient_sound` | Every 30 frames plays one of two sounds at a second fixed position |

### [scenario_room_tasks_f2.c](scenario_room_tasks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_room_offset_from_camera` | Puts the room at the x and z offset its current camera needs, taken from a table by the camera's kind; a camera of kind 12 or more has no entry, and the room ... |
| `advance_enemy_set_route` | Sets an enemy set up for its next walk along its route, toward room `to`: steps the route cursor, picks the route points to walk to (the first, then a jittered ... |
| `start_room_scenario_sound` | Task: in rooms 0x19, 0x1D, 0x1F and 0x20 hands that room's table to Sound_StartEffectTasks, then frees its own task |

### [scenario_routes_f2.c](scenario_routes_f2.c)

**File 2 only.**

### [script_job_hooks_f2.c](script_job_hooks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_choice_cursor` | Draws the cursor box of a two-way choice (yes or no) once, on the left or the right choice |
| `EnemySet_SetReleased` | Lets a waiting enemy start, or holds it again: sets the "released" mark of the first enemy set whose scene flag is id and whose group number is variant to ... |
| `hold_flag_job_while_character_flagged` | A job step (step 3 of File 2's table of job steps, which the job runner runs each frame) |

### [sound_source_box_contains_point_f2.c](sound_source_box_contains_point_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SoundSource_BoxContainsPoint` | Tells whether a point is inside a box: behind each of its six sides, 10 units above the point |

### [switch_run_motion_f1.c](switch_run_motion_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Offset` | Runs switch i's animation: its matrix is its model's, turned or moved by the keyframed value as its kind (unkA) says, once or twice a frame (gOptions.unkC) |
| `Switch_RunMotion` | Moves one of the room's switches (a door, a lift) a frame along its curve |

### [switch_run_motion_f2.c](switch_run_motion_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Switch_RunMotion` | Moves the model of a switch by its keys: turns it, slides it to a side, up or ahead, with its sounds, until the last key |

### [switched_lamps_jobs_f2.c](switched_lamps_jobs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ModelTask_MoveWhenSwitched` | Moves or turns a model of the room by its keys each time its job is switched on, with a sound |
| `Job_SetLampPattern` | Picks one of four patterns, by the difficulty, and sets the flags of its lamps for step `k`; alone, also the variants of the rooms it changes |
| `Job_RunSwitchedLamps` | Makes the tasks of nine models, shows the lamps whose flags are set, and breaks those that are on when its flag comes |

### [table_copy.c](table_copy.c)

| Function | What it does |
|---|---|
| `RoomData_CopyThreeTables` | Copies the three tables of the room's effects file in one piece, then notes where each table starts in the copy |

### [task_step_model_by_two_curves_f2.c](task_step_model_by_two_curves_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Task_StepModelByTwoCurves` | Moves a part of the room along two curves at once, one across and one up, both as the part faces |

### [turn_two_and_move_job_f2.c](turn_two_and_move_job_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_ShowModelsTurnAndMove` | Shows two models turn, and then a third one move, through two cameras; the player is held for as long |

### [variant_yaw_tables_f1.c](variant_yaw_tables_f1.c)

**File 1 only.**

### [variant_yaw_tables_f2.c](variant_yaw_tables_f2.c)

**File 2 only.**

### [zone_admits_actor.c](zone_admits_actor.c)

| Function | What it does |
|---|---|
| `Zone_AdmitsActor` | Whether a zone of kind 1 takes the player, NPC or enemy that touches it |

### [zone_flag_and_reaction_f2.c](zone_flag_and_reaction_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_StartReactionOnTouch` | Decides how a character (a player or another character, not an enemy) that touches a room object's zone reacts; zone kinds 2, 4, 5 and 6 act, kind 3 does ... |
| `Zone_ShowMessageOnEntryF2` | Shows the zone's line when a player comes in: one of two by a flag, the character's own, or the next one each time |

### [zone_set_flag_for_item_f1.c](zone_set_flag_for_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Zone_SetFlagForItem` | Sets the zone's flag when the player has the item, or takes the item from him, and shows its line |

### [zone_set_flag_for_item_f2.c](zone_set_flag_for_item_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `PutFlag` | Sets the zone's flag: ours, or that of the player who stepped in |
| `Zone_SetFlagForItem` | Sets the zone's flag when the player has the item, or takes the item from him, and shows its line |

### [zone_start_walk_through_f2.c](zone_start_walk_through_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_StartWalkThrough` | Lets the one who stepped in walk on through the way out: the door, the place to go to and the heading |

### [zone_trigger_f2.c](zone_trigger_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Zone_Trigger` | Sets off the zone of the room that someone stands in, such as a door, a message or an item's place |

Made by `tools/signs.py`.
