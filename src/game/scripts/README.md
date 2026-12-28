# Scripts

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **scripts**

**This folder:** The scripts that run a room's events: what happens, and when, as players move through it.

## How it works

- **In the game:** everything a room does on its own: doors that open, items that appear, cutscenes, enemies that start moving.
- **Data:** each scenario's scripts are its `rSSS.evb` file: a header of 32 offsets, then instructions. An instruction's first word holds its number (the opcode) and its length; the words after are its arguments ([FORMATS.md](../../../docs/FORMATS.md)).
- **How:** six scripts run side by side (`ScriptVM.pc[6]`); the loader starts script 0 and script 4. `scripts.c` has one function per opcode, from the table `gScriptOpHandlers`. Enemies start when the script names their group and number (from caprado's notes, not checked against our code).
- **Read more:** every opcode, its arguments and its handler: [SCRIPT_OPCODES.md](../../../docs/SCRIPT_OPCODES.md).

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_step_sequence.c](camera_step_sequence.c)

| Function | What it does |
|---|---|
| `Actor_StepCameraSequence` | Runs a scripted actor's three-shot camera move, once a frame: modes 1 to 3 each wait out a countdown, then ask for the next camera jolt and go on to the next ... |

### [enemy_zone.c](enemy_zone.c)

| Function | What it does |
|---|---|
| `Scr_SetFlagWhenEnemiesInZone` | Room script instruction 0x167 (359): sets a flag when enemies are inside a zone |

### [find_player_behind_actor_f1.c](find_player_behind_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_FindPlayerBehind` | Finds the first of the four players behind actor t: one t would notice if it faced the other way, within 500 game units and a 0x5550 angle (a third of a turn; ... |

### [job_fade_room_parts_f2.c](job_fade_room_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Job_FadeRoomParts` | Fades up to four models of the room in while an event flag is set, and out while it is not |

### [motion_step_floor_effects.c](motion_step_floor_effects.c)

| Function | What it does |
|---|---|
| `RaiseDustUnderBone` | Raises dust on the floor under one bone of his model |
| `Scr_MotionStepSpawningFloorEffects` | The scripted Thanatos's third attack: partway through its motion dust rises under two of his bones and the camera shakes |

### [room_model_turn.c](room_model_turn.c)

| Function | What it does |
|---|---|
| `RoomCounter` | Gives countdown number index of the current room |
| `RoomEventSet` | Whether event flag n is set (not 0: set) |
| `Scr_TriggerRoomModelTurn` | Room script instruction 0x95 (149): the player swings one of the room's models round with them (a door): it starts a task that ties the model to the player's ... |
| `script_op_start_actor_callback` | Room script instruction 0x95 (149) in the per-player table (gScriptOpHandlersPerPlayer, used in single play): the same model swing as Scr_TriggerRoomModelTurn, ... |

### [room_script_instructions.c](room_script_instructions.c)

| Function | What it does |
|---|---|
| `refresh_session_flag` | A scenario job: every frame it clears one of our player's flags (the job's second number), then sets it again while our player is Mark, playing motion 0x16, ... |
| `ScriptJob_SpinModelWithSound` | A scenario job that keeps one of the room's models turning: it starts a task that turns the model (the job's third number) round its up-down line along a fixed ... |
| `RoomJob_RunByKind` | Runs a scenario job for one frame: it picks the job's function by the job's kind from the scenario's list of job functions |
| `Zones_ClearKind11Bits` | For each zone of kind 11 (a box in the room) whose setting asks for it (a setting of 1), switches off its "timer running" flag: one of the row of on/off flags ... |
| `Zone_FindDoor` | Finds the door zone (a zone of kind 0 or 2) with the given number; NULL when none |
| `Zone_FindDoorSub` | As Zone_FindDoor, but a door zone of kind 2 must also have a second number that matches sub (kind 2 zones carry one; what it stands for is not known yet) |
| `Player_IsBusy` | Answers 1 when our player is busy and cannot take a question, else 0 |
| `Player_IsBusyOrFlagged` | Answers 1 when Player_IsBusy does, or our player's status (its set of on/off marks) has bit 0x20000 (what that bit marks is not known yet); else 0 |
| `Job_WaitIfPlayerBusy` | When our player is busy (as Player_IsBusyOrFlagged tests): sends job j to step v, the job's way out (for a yes/no job, the step that ends it as a "no"), and ... |
| `admit_flag68_timer_callback` | A zone job that shows a countdown timer on screen: while the scene flag given as the job's third number is set, and no item notice or menu is up, it hands the ... |
| `Hud_DrawSmallPic` | Draws one small picture (a digit or sign of the on-screen timer) at column col, 24 pixels from the top of the screen, in color |
| `Job_Clear` | Ends a job: takes its draw hook away if it has one (a draw hook is one of two slots that run a drawing function, such as a question box, each frame) and clears ... |
| `Job_Hook` | Gives job j draw hook a (0 or 1) and starts the drawing function fn running each frame for it (the question box, the cursor, a timer) |
| `Job_Unhook` | Stops draw hook a's (0 or 1) drawing and clears the hook |
| `Job_StepPromptWait` | A zone job that asks the player a question: it switches to one of the room's cameras (the job's third number; 0xFF: keep the camera), shows a message (the ... |

### [scr_pick_range_action.c](scr_pick_range_action.c)

| Function | What it does |
|---|---|
| `Scr_PickRangeAction` | Picks enemy e's next action: three action numbers from a fixed table in the game, by the enemy's kind, whether its target is near or far (more than 120 game ... |
| `Scr_RemapAbsentChars` | Room script instruction 0x84 (132) |

### [script_op_select_npc_item_f1.c](script_op_select_npc_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_select_npc_item` | Room script instruction 0x3D (61): the first NPC (a person the game runs) of the model the script names that carries the item the script names (in one of its ... |

### [script_op_select_resource.c](script_op_select_resource.c)

| Function | What it does |
|---|---|
| `Scr_SelectItemById` | Room script instruction 0x3B (59): the player the script names (0 to 3) takes in hand the item the script names, when they carry it |
| `Scr_SelectItemByType` | Room script instruction 0x3C (60): every player playing the character the script names (0 to 7) takes in hand the item the script names when they carry it, ... |

### [script_op_set_resource_flag10_f1.c](script_op_set_resource_flag10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_resource_flag10` | Room script instruction 0xC5 (197): the room object the script names (its script number, 0 to 31) gets flag 0x10 (what that flag does to the object is not ... |

### [script_ops_pair_flag_and_room_pick_f1.c](script_ops_pair_flag_and_room_pick_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_flag_on_actor_pair_match` | Room script instruction 0xEB (235): sets an event flag (the script's third number) when some player was last hit by a character of the kind the script names ... |
| `ScriptOp_MoveEnemySetToPlayer` | Room script instruction 0x169 (361), in The Hive only (scenario 28): moves the leech-man enemy set the script names into the room of a living player, when the ... |

### [script_remove_npc_f2.c](script_remove_npc_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Game_SetPlaceMark` | Sets one of the marks a place has in the state of the game: a bit of its own byte, places counted from 1 |
| `Script_RemoveNpc` | Script step: takes an NPC out of the room and out of the list |

### [script_update_f2.c](script_update_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_Update` | Each frame: the delayed flags, thread 0, Room_ClearTextureAnimations, thread 1, then the zones of kind 11 |

### [scripts.c](scripts.c)

| Function | What it does |
|---|---|
| `Scr_Nop` | Room script op 0x00, and every unused op code: does nothing |
| `Scr_LoopStart` | Room script op 0x01: marks the next instruction as the place a loop goes back to |
| `Scr_LoopBack` | Room script op 0x02: jumps back to the loop start op 0x01 marked |
| `Scr_Skip` | Room script op 0x03: jumps forward args[0] instructions |
| `Scr_Sleep` | Room script op 0x04: this script waits args[0] frames (30 a second) before its next instruction |
| `Scr_StartTimer` | Room script op 0x05: starts our player's script timer args[0] to count args[1] frames (30 a second), with args[2] kept beside it (what the game does with that ... |
| `Scr_StopTimer` | Room script op 0x06: stops our player's script timer args[0] |
| `Scr_NextRoutine` | Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next |
| `Scr_IfEventFlag` | Room script op 0x08, an if: passes when event flag args[0] (a story switch, such as "this door was opened") is set and args[1] is 1, or is clear and args[1] is ... |
| `Scr_LoopBackAndYield` | Room script op 0x0A: jumps back to the loop start, as op 0x02 does; the interpreter stops this script for the frame |
| `Scr_FlagOp` | Room script op 0x0B: sets (args[2] 1) or clears (0) flag args[1] |
| `Scr_SetFlag` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `Scr_NextRoutineAndYield` | Room script op 0x0D: jumps to the start of the next routine, as op 0x07 does; the interpreter stops this script for the frame |
| `Scr_CameraOn` | Room script op 0x10: lets room camera args[0] be used (its "on" mark set to 1): the view can now cut to it when you walk into its area |
| `Scr_CameraOff` | Room script op 0x11: stops room camera args[0] being used |
| `Scr_AllCamerasOn` | Room script op 0x12: lets every room camera be used |
| `Scr_ForceCamera` | Room script op 0x13: cuts the view to room camera args[0] and holds it for args[1] frames (30 a second; 0xFFFF holds it until the script lets go) |
| `Scr_ReleaseCamera` | Room script op 0x15: when room camera args[0] is the one in use, lets go of it (its hold cleared) and switches it off, so the normal camera choice takes over ... |
| `Scr_IfCameraKind4` | Room script op 0x14, an if: asks whether a camera is being held by force (its override kind is 4, set when a script or job cuts to a camera, as op 0x13 does) |
| `Scr_CameraView` | Room script op 0x16: shakes the camera: it asks for the room camera's kind 5 view, a short up-and-down move of the camera's height along one of the game's ... |
| `Scr_IfCamera` | Room script op 0x17, an if: passes when room camera args[0] is the one in use and args[1] is 1, or is not and args[1] is 0 |
| `Scr_SelectLightSet` | Room script op 0x20: switches the room to light set args[0] (RoomLightSet_Select) |
| `Scr_LightOn` | Room script op 0x23: turns on light args[0] of the room's light set |
| `Scr_LightOff` | Room script op 0x24: turns off light args[0] of the room's light set |
| `Scr_AllLightsOn` | Room script op 0x25: turns on all 32 lights of the room's light set |
| `Scr_RestoreItem` | Room script op 0x30: puts the item back at item place args[0] (ItemPlace_Restore) |
| `Scr_TakeItem` | Room script op 0x31: takes away the item at item place args[0], as if picked up |
| `Scr_ShowItem` | Room script op 0x32: makes the item at item place args[0] show |
| `Scr_PlaceItemAgain` | Room script op 0x33: places the item at item place args[0] again; lying in this room, it gets its pick-up area back (ItemSlot_PlaceAgain) |
| `Scr_IfItemTaken` | Room script op 0x34, an if: passes when the item at item place args[0] has been taken |
| `Scr_ItemTakeFromHolder` | Room script op 0x35: takes item args[0] from whoever holds it (Item_TakeFromHolder) |
| `Scr_IfItemCount` | Room script op 0x36, an if: compares the count of the carried item with id args[0] (how many it holds, such as the bullets in a gun) with args[1] |
| `Scr_ItemPlaceGlint` | Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off (args[1]) |
| `Scr_GiveCharExtraItem` | Room script op 0x38: makes item args[1] (args[2] items of it, such as rounds in a gun) for player args[0] and puts it in their first empty place: ids 400 to ... |
| `Scr_GiveKindExtraItem` | Room script op 0x39: as op 0x38, for the first active player whose character is args[0] (args[2]: how many); it makes the item only once it has found such a ... |
| `Scr_GiveEnemyExtraItem` | Room script op 0x3A: makes item args[1] (args[2] items of it) for the first NPC (a person the game runs) of model args[0] and puts it in that NPC's first empty ... |
| `Scr_Message` | Room script op 0x62: shows a story message on screen (args[0] to args[4]: which text, and four numbers for how it shows) |
| `Scr_SetFlagByZone` | Room script op 0xE7: sets our event flag args[0] when the area (zone) of kind 3 with that id holds every player (args[1] 0; players out of the game count as ... |
| `Scr_SetFlagWhenInZone` | Room script op 0x157: switches on zone args[0] of kind 12 (an area of the room this op watches) and, when one player stands in it, sets flag args[2] (our event ... |
| `Scr_IfKindInGame` | Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and args[1] is 0 |
| `Scr_Else` | Room script op 0xE4, the else: reached at the end of a passed if's block, it skips to the matching endif |
| `Scr_IfOurKind` | Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and args[1] is 0 |
| `Scr_IfPlayerTest` | Room script op 0x156, an if that asks one question about one player |
| `Scr_IfPlayerInRoom` | Room script op 0x150, an if: passes when player args[0] (4 is ours) is in the game and in room args[1] and args[2] is not 0, or is out of the game or elsewhere ... |
| `Scr_EndIf` | Room script op 0xE5, the endif that closes an if block |
| `Scr_IfFlagB` | Room script op 0xE6, an if: passes when flag args[0] of the game-wide flags is set and args[1] is 1, or is clear and args[1] is 0 |
| `FlagTest` | Tests flag n of a list of flags; not 0 when it is set |
| `Scr_IfFlagAB` | Room script op 0xEC, an if: passes when event flag args[0] is set while the game-wide flag of the same number is clear, and args[1] is 1; with args[1] 0 it ... |
| `Scr_IfDifficulty` | Room script op 0xEE, an if: compares the difficulty (gGame.difficulty) with args[0] |
| `Scr_SetCounterByDifficulty` | Room script op 0xF2: sets countdown args[1] of room args[0] (a room countdown holds frames left, 30 a second; such as a time limit) to a value picked by the ... |
| `Scr_StartEvent` | Room script op 0xD0: starts job args[1] (a small task that runs every frame beside the script) of kind args[0], running this scenario's job runner (the game ... |
| `Scr_SetupEvent` | Room script op 0xD1: as op 0xD0, but the job's function comes from the kind args[0]: from the game's list of job functions for the first player's list, or from ... |
| `script_op_set_strided_halfword_bank` | Room script op 0xF4: in room args[0]'s saved door state, sets door or switch args[1]'s mark in the sixth column of marks (one mark per door or switch, 0 to 15) |
| `Scr_FlagWordSet` | Room script op 0x40: in room args[0]'s saved door state, sets door args[1]'s mark in the first column of marks (one mark per door or switch, 0 to 15; this ... |
| `Scr_FlagWordClear` | Room script op 0x41: clears what op 0x40 sets: door args[1]'s mark in the first column of room args[0]'s saved door state |
| `Scr_FlagWordSetTold` | Room script op 0x42: as op 0x40 (sets door args[1]'s mark in room args[0]'s first column), and tells the other players' games, so the door opens for them too |
| `Scr_FlagWordClearTold` | Room script op 0x43: as op 0x41 (clears door args[1]'s mark in room args[0]'s first column), and tells the other players' games |
| `script_op_condition_strided_halfword` | Room script op 0xB8, an if: passes when door args[1]'s mark in the first column of room args[0]'s saved door state (what ops 0x40 to 0x43 change) is set and ... |
| `Scr_SetOption` | Room script op 0x45: fills place args[2] of the script's eight value places: its setting becomes args[1] (with the mark 0x8000 added when args[0] is not 0) and ... |
| `script_op_queue_actor_type_control` | Room script op 0x68: for each player playing character args[0], sets where they go next in the world state: room args[1], start point args[2] (one of that ... |
| `Scr_GiveCindyExtraItems` | Room script op 0x173: gives Cindy's player args[1] herbs of kind args[0] (green, blue or red: item ids 300 to 302) for her herb case |
| `Scr_AddRoomPair` | Room script op 0x85: adds a person to room args[0]: it puts the pair of numbers args[1], args[2] (the first is a person's model number) in the first empty one ... |
| `script_op_raise_global_request_4bae30` | Room script op 0x6B: sets one byte of the game's state to 1 |
| `Scr_NpcAction` | Room script op 0x82: hands the person with id args[0] to a function that is not turned into C yet (func_00652820), so what the person does is not known yet |
| `Scr_SetNpcPosition` | Room script op 0x89: sets where person args[0] (200 and up: one of the room's own) will appear: the point args[2], args[3], args[4] (game units), for a record ... |
| `Scr_NpcFindA` | Room script op 0x8A: finds the first record of person args[0] (200 and up: one of the room's own) that is not placed yet and hands it args[1] and the setting ... |
| `Scr_NpcFindB` | Room script op 0x8B: as op 0x8A, with -1 in place of args[1] (fans' notes: no set place) and the setting 0x40000008 |
| `Scr_NpcFindC` | Room script op 0x8C: as op 0x8B, with the setting 0x10 plus 0x80000000 when args[1] is not 0, or plus 0x40000000 when it is 0 |
| `script_op_store_indexed_byte_4b9da0` | Room script op 0x83: stores args[1] in place args[0] of a table of bytes in the world state (File 2's notes: the table that follows the room variants) |
| `Scr_SetVar` | Room script op 0x110: sets script variable args[0] (a number the script keeps for itself) to args[1]; a number past the last variable is ignored |
| `Scr_ClearVars` | Room script op 0x114: sets every script variable to 0 |
| `Scr_TimerOn` | Room script op 0x120: starts timer args[0]: it switches on that timer's "running" flag (set_or_clear_auxiliary_spk_bit, a name from a fan's list that does not ... |
| `Scr_TimerOff` | Room script op 0x121: stops timer args[0]: it switches that timer's "running" flag off |
| `script_op_change_global_byte` | Room script op 0x122: picks which row of the room script's speech table is in use (args[0]) |
| `Scr_SetZoneFlags` | Room script op 0x4A: for every door zone (an invisible area of the room, kind 0 or 2) with id args[0], switches on one of its marks and stores in it one number ... |
| `Scr_SetDoorLock` | Room script op 0x5F: sets the lock value of every door zone (kind 0 or 2) with id args[0] to args[1] |
| `Scr_SetZoneSwitchValue` | Room script op 0xB5: sets the direction value of every door zone of kind 0 with id args[0] to args[1] and puts its switch (the moving door) in place ... |
| `Scr_ArmZoneRandom` | Room script op 0x135: puts a file (one of the documents you can find and read) in a spot you can check: it switches on the kind 5 zone with id args[0] and ... |
| `Scr_ArmZoneEffect` | Room script op 0x131: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it three numbers (args[1] to args[3]), and starts an ... |
| `Scr_ArmZoneA` | Room script op 0x136: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it the number args[1] (what checking it then gives; ... |
| `Scr_SetExamine` | Room script op 0x55: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], with two numbers for what checking it does ... |
| `Scr_ArmZoneSlot` | Room script op 0x130: resets and switches on every spot you can check (kind 5 zone) with id args[0], gives it the number args[1], and also puts args[1] in one ... |
| `Scr_PlaceNpc` | Room script op 0x88: places the person of model args[0] (200 and up: one of the room's own) at the point args[1], args[2], args[3] (game units) |
| `Scr_SetEnemyGroupGone` | Room script op 0x164: in File 1, switches enemy group args[0] on: it sets the group's mark in the world state's list of switched-on enemy groups ... |
| `script_op_three_byte_adapter_5a8f40` | Room script op 0x166: hands its three numbers to set_first_matching_record2e_and_emit, a function not turned into C yet: from its fan-given name, it changes ... |
| `Scr_IfAllPlayersInRoom` | Room script op 0x151, an if: passes when every player still in the game is in room args[0] (args[1] 1), or none of them is (args[1] 0) |
| `Scr_IfRoomOwner` | Room script op 0x158, an if: passes when we are the room's first owner (the player whose game runs this room, so only one game runs its events) and args[0] is ... |
| `Scr_IfOffline` | Room script op 0x180, an if: passes when the game is offline (args[0] 0) or online (args[0] 1) |
| `script_op_file1_return_only` | Room script op 0x190: calls an empty function of the main program (func_001B2C70), which does nothing in this release |
| `script_op_call_1b3c40` | Room script op 0x191: calls a second empty function of the main program (func_001B2C80), which does nothing in this release either |
| `script_op_set_global_mask_all` | Room script op 0xA2: switches every mark of the script's global mask back on (the mask is a row of on/off marks that ops 0xA0 and 0xA1 change one at a time; ... |
| `Scr_PlayMusic` | Room script op 0x70: starts music track args[0] |
| `Scr_HideRoomPart` | Room script op 0xB1: hides the room part (a piece of the room's scenery) of model args[0]: it switches on that part's "hidden" mark (0x80) |
| `Hud_DrawTimerDigit` | Draws one digit of the on-screen countdown: picture pic (a digit or sign, from a fixed table of picture places) at column col (its x from a fixed table of ... |
| `script_op_condition_mapped_resource_type` | Room script op 0xC2, an if: passes when room object args[0] (a moving piece of the room, such as a door or a lift; a fixed table turns the script's number into ... |
| `Scr_ResetExamine` | Room script op 0x56: resets every spot you can check (kind 5 zone) with id args[0], switching it off: checking it gives nothing any more |
| `Scr_ClearSceneSlots` | Room script op 0x6A: sets each of the four players' "placed" mark to 0xFF. That mark is 0 while a player waits to be put on a start point (the spot where a ... |

### [scripts_f1.c](scripts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_matching_resource_triplet` | Room script op 0x3E: finds the pick-up spot (a zone of kind 0x80: the patch of floor where you can pick up an item) of the live item with key args[0], and sets ... |
| `script_op_set_matching_resource_two` | Room script op 0x3F: the same as op 0x3E above, but it sets the item's pick-up spot to mode 2 (the code that reads the mode is not found yet, so how mode 2 ... |
| `script_op_flag_value_adapter` | Room script op 0x44: sets flag args[0] of the flag bank (FlagBank_Set) |
| `script_op_condition_byte_flag_bank` | Room script op 0x49, an if: passes when flag args[0] of the flag bank (the 128 once-only marks of op 0x44) is set and args[1] is not 0, or is clear and args[1] ... |
| `Script_ShowMapLevel` | Room script op 0x4C: adds floor args[0] (0 to 15) to the map, as when you find a floor map (Map_ShowLevel) |
| `Script_SetRoomVariant` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] |
| `Script_ForcePlayerDead` | Room script op 0x61: makes player args[0] dead (Player_ForceDead) |
| `script_op_sound_with_optional_position` | Room script op 0x73: plays sound args[0] |
| `script_op_call_scene_parameter_577ab0` | Room script op 0xA6: starts room effect set args[0] (Room_StartEffectSet): 0 makes the scrolling effects of scenario 1's room 23, 1 the following effects of ... |
| `script_op_call_scene_parameter_577b00` | Room script op 0xA7: makes every room effect marked to end (the value 0x20000 in its flags) go away (Effects_EndFlaggedEffects) |
| `script_op_condition_strided_plus4` | Room script op 0xB7, an if: each room keeps 16 marks for its switches (room args[0]'s entry in the room switch table, gRoomState's third column; ... |
| `Script_EnableGrid` | Room script op 0xC0: puts room object args[0] (a box or other thing you can push or stand on) back in the room and rebuilds the room's walls, the shapes that ... |
| `Script_DisableGrid` | Room script op 0xC1: switches off room object args[0] |
| `script_op_clear_resource_flag10` | Room script op 0xC6: unlocks the room object with id args[0] (0 to 31): it clears the value 0x10 in its flags, which stops any push (Grid_ClassifyPush), so you ... |
| `script_op_set_resource_flag20` | Room script op 0xC7: adds the value 0x20 to the flags of the room object with id args[0] (0 to 31) |
| `script_op_word_adapter_5dcb60` | Room script op 0xF0: turns off room switch args[0] of the four kept in the room word D_003938E8 (switches 28 to 31 of its 32; the jobs that slide pairs of ... |
| `script_op_word_adapter_5dcb90` | Room script op 0xF1: turns on room switch args[0] of the same four as op 0xF0 above |
| `script_op_store_global_halfword_49f788` | Room script op 0xF7: sets the lock states of the room's doors to args[0] (D_00470928: two bits per door, a state of 0 to 3 each) |
| `script_op_store_actor_byte54d` | Room script op 0x103: sets which of its models player args[0] uses (its form) to args[1] |
| `script_op_set_actor_target_transform` | Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2], args[3] (game units), and the way they ... |
| `script_op_set_selected_actor_flag400` | Room script op 0x108: closes the game's menus before a scene: adds the value 0x400 to our character's flags (what that does is not known yet), adds the values ... |
| `script_op_set_bounded_actor_flag80000` | Room script op 0x10B: adds the value 0x80000 to the flags of player args[0] (4 is ours; a number above 3 after that is ignored) |
| `script_op_condition_selected_actor` | Room script op 0x159, an if: with args[0] 0 it fails when our character's status has the value 0x80 (in no state to act); any other args[0] always passes |
| `Scr_ArmType33Enemies` | Room script op 0x160: arms the enemies of type 0x33 (51; which enemy this is has not been identified yet, see docs/VALUES.md) that the room script gave id ... |
| `script_op_set_armed_type33_toggle` | Room script op 0x162: switches the armed type 0x33 enemies (see op 0x160) with id args[0] on (args[1] odd) or off (even), in the enemy set records and on those ... |
| `script_op_resource_signed_byte_adapter` | Room script op 0x171: stops (args[1] 1) or lets (args[1] 0) the item at place args[0] sparkle (ItemPlace_SetNoGlint; the sparkle shows an item you can pick up) |
| `script_op_secondary_noop_192` | Room script op 0x192: does nothing |
| `Script_InvalidateRegistryOwnership` | Room script op 0x193: online, tells the other players' machines that we are leaving the game (invalidate_local_registry_ownership), as when a player ends their ... |
| `script_op_warp_partner_to_room` | Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it afresh standing still, and sets it walking the ... |
| `script_op_set_partner_action` | Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] (a short scripted move it plays) and heading args[2] (0x1000 is a full turn), ... |
| `func_006D1150` | Action 5 (waiting) of Thanatos while the room script runs it (entry 5 of its action table D_00709210): you see it stand and look about |
| `func_006D20F0` | Action 6 (chasing) of Thanatos while the room script runs it (entry 6 of its action table D_00709210): you see it follow a player |
| `func_006D3A80` | Picks the next action of Thanatos while the room script runs it |

### [scripts_f2.c](scripts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SetAreaFlag` | Turns on mark number `bit` (0 to 15) of a set of 16 on/off marks kept in one number |
| `Script_ResetThreads` | Resets File 2's room script machine (the part that reads a room's script and runs its ops) before a room's script starts, so nothing from the last room carries ... |
| `Script_LoadSceneTables` | Copies the lists of a room script into gWorldState: the area each room is in, then for three groups of enemies the type, the kind and the areas, and the models ... |
| `Script_StartRoomScript` | Starts a room's script: threads 0 and 4 begin at its routines 0 and 4, the sound slots are cleared, the offsets in its head become addresses, and its tables ... |
| `Scr_NopF2` | Room script op 0x00, and every unused op code: does nothing, as Scr_Nop does in File 1 |
| `func_0066C950` | Room script op 0x16: starts a camera move (func_00595390, File 2's form of Camera_AskForKind5View: the task behind the camera shakes and scripted camera steps) ... |
| `func_0066CA50` | Room script op 0x18: the same camera move as op 0x16 (func_0066C950, above), in mode 1 |
| `Scr_SelectLightSetF2` | Room script op 0x20: switches the room to light set args[0] |
| `Scr_LightOnF2` | Room script op 0x23: turns on light args[0] of the room's light set |
| `Scr_LightOffF2` | Room script op 0x24: turns off light args[0] of the room's light set |
| `Scr_RestoreItemF2` | Room script op 0x30: puts the item back at item place args[0] |
| `Scr_TakeItemF2` | Room script op 0x31: takes away the item at item place args[0], as if picked up |
| `Scr_ShowItemF2` | Room script op 0x32: makes the item at item place args[0] show |
| `Script_SetItemGlint` | Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off (args[1]) |
| `Scr_GiveItemToPlayer` | Room script op 0x38: gives player args[0] item args[1] (count args[2]): you see it appear in their items |
| `Scr_GiveItemToCharacter` | Room script op 0x39: as op 0x38, for every active player whose character is args[0]; each gets one |
| `Scr_GiveItemToNpc` | Room script op 0x3A: gives an NPC (a computer-run person who is not a player) item args[1] (count args[2]) |
| `Script_SetRoomBit` | Room script op 0x4E: turns on mark args[0] (0 to 15) of the room the player is in: the second of the six words the room-state table keeps for each room ... |
| `script_op_restart_kind5_zone` | Room script op 0x57: resets and switches on every message spot (a kind 5 zone: a spot the player can check to get a message) with id args[0] |
| `Script_KillPlayer` | Room script op 0x61: kills our own player (kill_player_actor; the first player offline): you see them fall dead |
| `Script_SetPlayerRow` | Room script op 0x68: for each player playing character args[0], sets their entry (row) in the world state's player list, which says where they go next: room ... |
| `Scr_PlaySound` | Room script op 0x73: plays sound args[0] |
| `Scr_NewModelCallbackTask` | Room script op 0x93: starts a task (a small job the game runs every frame until it ends) that moves one of the room's models along a set path ... |
| `func_0066FC30` | Room script op 0xA9: starts an effect named by the op's own five numbers (Effect_SpawnFromRequest reads them): args[0] the kind (0 an effect group that lasts ... |
| `Script_ClearGridFlag10` | Room script op 0xC6: unlocks the room object (a box, shelf or other movable thing) with id args[0] (0 to 15): it clears the value 0x10 in its flags, which ... |
| `Script_ClearGridFlag40` | Room script op 0xC9: frees the room object with id args[0] (0 to 15): it clears the value 0x40 in its flags, which holds it still so no one can climb onto it ... |
| `script_op_condition_use_counter` | Room script op 0xE9, an if on a use counter (gSessionCounters: numbers the scenario's scripts count down, such as how many more times something may be used; ... |
| `Scr_IfFlagPair` | Room script op 0xED, an if on two on/off flags with the same number args[0] |
| `f2_func_00671430` | Room script op 0xF1: turns on room switch args[0] of the four kept in the room word D_003938E8 (switches 28 to 31 of its 32; the jobs that slide pairs of doors ... |
| `Scr_SetCounterByDifficulty` | Room script op 0xF2: sets one of the room counters (D_004776E0: 32-number rows; row args[0], number args[1]) to a value that depends on the difficulty: args[2] ... |
| `Scr_SetDoorStandPoint` | Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2], args[3] (game units), and the way they ... |
| `Scr_IfTimerRunning` | Room script op 0x123, an if on mark args[0] of the 512 marks that trigger zones turn on and off when someone walks into them (gTimerRunningBits; the names say ... |
| `Script_StartRandomContactZone` | Room script op 0x131: switches on every message spot (kind 5 zone, see op 0x57) with id args[0] |
| `Scr_RestartKind5ZoneFull` | Room script op 0x134: resets and switches on every message spot (kind 5 zone, see op 0x57) with id args[0], and fills five of its fields: args[1] at 0x74 (in ... |
| `Scr_IfPlayerCount` | Room script op 0x153, an if on how many players carry the mark args[0] (a number each player keeps, at 0x1E2; what sets it in the game is not known yet) |
| `Scr_IfNpcAnswer` | Room script op 0x15A, an if on the NPC record (the game's list of the 64 computer-run people) with number args[0] and kind args[1], as the room data numbers ... |
| `Scr_MoveEnemy` | Room script op 0x160: moves an enemy already in the room: the first active one whose two numbers from the room's enemy list (the set it was placed from, and ... |
| `Script_SetBit` | Room script op 0x164: turns on mark args[0] of the world state's set flags (gWorldState.setFlags: on/off marks kept 32 to a number; what each marks depends on ... |
| `func_00673B40` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_00673B70` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_update_record_transform` | Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group number args[1] to the point args[2], ... |
| `Script_SetItemCount` | Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the item's full count |
| `Script_SetItemNoGlint` | Room script op 0x171: stops (args[1] 1) or lets (args[1] 0) the item at place args[0] sparkle (ItemPlace_SetNoGlint; the sparkle shows an item you can pick up) |
| `func_00674190` | Room script op 0x177: does nothing in this release |
| `func_00674360` | Room script op 0x190: does nothing in this release: it calls an empty function in the main program (func_001B3800) |
| `func_00674380` | Room script op 0x191: does nothing in this release either: it calls another empty function in the main program (func_001B3810) |
| `func_006CECE0` | Action 0 (setting up) of Thanatos (the large monster, type 43) in File 2: it runs every frame while Thanatos is in action 0 (entry 0 of its action table ... |
| `Thanatos_Hidden` | The Thanatos (the large monster) while hidden: not drawn, cannot move (move flags 0xF) and nothing can hit it |
| `func_006CF640` | Action 1 (roaming) of Thanatos in File 2: it runs every frame while Thanatos is in action 1 (entry 1 of its action table D_0074C830), and runs the function of ... |
| `func_006D2F00` | Action 8 (going to the next room) of Thanatos in File 2: it runs every frame while Thanatos is in action 8 (entry 8 of its action table D_0074C830), and runs ... |
| `Thanatos_ChooseNext` | Gets Thanatos ready for its next action after a hit, a door break or a spotted action ends (Thanatos_ReactToHit, Thanatos_Flinch, Thanatos_StepDoorBreakthrough ... |
| `Enemy_IsRunHere` | Answers 1 when this game runs the enemy (online, one player's game runs each room's enemies), else 0 |
| `func_006C4DA0` | Answers 1 when the enemy's hit flags (set by the hit it takes) hold the value 0x40, else 0 |
| `func_006D6AD0` | Action 2 of enemy type 60 (not identified yet; see docs/VALUES.md): it runs every frame while the enemy is in action 2 (entry 2 of gEnemy60Actions), and runs ... |
| `func_006D6CB0` | Action 3 of enemy type 60 (entry 3 of gEnemy60Actions): does nothing, so an enemy in this action stands still |
| `func_006D6CC0` | Action 4 of enemy type 60 (entry 4 of gEnemy60Actions): does nothing, so an enemy in this action stands still |
| `Enemy60_UnusedStepRead` | For enemy type 60 (not identified yet): looks at its step when it has a target, and does nothing with it |
| `Enemy60_SetStepTimers` | Sets the timers of enemy type 60 (not identified yet) when it starts an action (Enemy60_Init and Enemy60_StartAction call it) |
| `func_006DA2B0` | Action 0 (setting up) of Thanatos while the room script runs it, in File 2 (entry 0 of its scripted action table D_0074DA60): it runs every frame in that ... |
| `func_006DE5A0` | Answers 1 when this game runs the enemy, as Enemy_IsRunHere does, else 0 |
| `func_006DEF60` | The check for a character's action 1, step 0xE1 (row 225 of the step-check table gActionOneStepChecks, run every frame a character is in that step): it has ... |
| `Scr_GiveCindyExtraItems` | Script op: gives the character who plays Cindy (character 7) as many of item args[0] (300 to 302) as args[1], up to three in all, if she carries item 0x19D. ... |

### [scripts_2.c](scripts_2.c)

| Function | What it does |
|---|---|
| `Script_ClaimRequestOrRelease` | Room script op 0x46: asks for or gives back timed claim args[0] (a numbered place one player at a time may hold for a while; Claim_RequestOrRelease, args[1] ... |
| `script_op_condition_predicate_nonzero` | Room script op 0x47, an if: passes when we hold timed claim args[0] and args[1] is not 0, or do not and args[1] is 0 |
| `script_op_condition_predicate_equals_one` | Room script op 0x48, an if: passes when timed claim args[0] is held by someone else (state 1) and args[1] is not 0, or is not and args[1] is 0 |
| `script_op_set_type_one_packed_parameter` | Room script op 0x4B: on every kind 1 zone (one sort of the room's invisible areas; what the player does in it is not known yet) with id args[0], switches on ... |
| `Script_IfGlobalMaskBit` | Room script op 0x4D, an if: passes when floor args[0] of the map has been shown (the map screen keeps one on/off mark per floor) and args[1] is not 0, or has ... |
| `Script_SetDoorValue` | Room script op 0x50: sets one value of every door zone (kind 0) with id args[0] to args[1], clearing one of its marks, and the same value of every kind 2 door ... |
| `Script_SetZone1Value` | Room script op 0x51: sets one value of every kind 1 zone (one sort of the room's invisible areas; what the player does in it is not known yet) with id args[0] ... |
| `Script_EnableZonesGroupA` | Room script op 0x52: switches on a group of the room's invisible areas: every kind 3 zone (a plain area; scripts test who stands in it) with id args[0] whose ... |
| `Script_DisableZonesGroupA` | Room script op 0x53: switches off the same zones op 0x52 switches on (the kind 3 zones with second number 0 or 2 and the kind 4 zones with setting 0, of id ... |
| `Script_SetDoorValueAndByte` | Room script op 0x54: as op 0x50 for door zones of kind 0, but sets the mark op 0x50 clears to args[2] (and leaves kind 2 doors alone): the door's value becomes ... |
| `script_op_enable_type_three_four_odd` | Room script op 0x58: as op 0x52 for the odd numbers: switches on every kind 3 zone (a plain area) with id args[0] whose second kind number is 1 or 3 (those ... |
| `script_op_disable_type_three_four_odd` | Room script op 0x59: switches off the same zones op 0x58 switches on (the kind 3 zones with second number 1 or 3 and the kind 4 zones with setting 1, of id ... |
| `Script_EnableZone1` | Room script op 0x5B: switches on every kind 1 zone (one sort of the room's invisible areas; what the player does in it is not known yet) with id args[0] |
| `Script_DisableZone1` | Room script op 0x5C: switches off every kind 1 zone (see op 0x5B) with id args[0] |
| `func_0065CE50` | Room script op 0x5D: switches on every door zone (kinds 0 and 2) with id args[0], so the door reacts when a player comes to it |
| `func_0065CED0` | Room script op 0x5E: switches off every door zone (kinds 0 and 2) with id args[0], so the door no longer reacts when a player comes to it |
| `script_op_select_paired_control_action` | Room script op 0x63: with args[0] not 0, sets a game byte that makes the item-text job end early (set_control_gate_4bae8d); with 0, marks the item messages, ... |
| `script_op_store_global_byte_4b9d17` | Room script op 0x65: stores args[0] in one byte of the world state (at address 0x48AEA7; what reads it is not known yet, so what the player sees is not known ... |
| `script_op_call_1ae190_zero` | Room script op 0x71: stops the music (stream channel 0) |
| `Script_EnableZone9` | Room script op 0x72: switches on every kind 9 zone (one sort of the room's invisible areas; what it does is not known yet) with id args[0] and sets its second ... |
| `Script_PlaySoundAtPosition` | Room script op 0x74: starts a task (a small job the game runs each frame) that plays sound args[0] from the point args[1], args[2], args[3] (game units), ... |
| `script_op_set_record32_flag1` | Room script op 0x7E: sets mark 1 of sound source args[0] (one of the room's 32 places that give off sound) when it is in use |
| `script_op_clear_record32_flag1` | Room script op 0x7F: clears mark 1 of sound source args[0] (see op 0x7E) when it is in use |
| `Script_PlaceNpc` | Room script op 0x80: places the person of model args[0] (200 and up: one of the room's own) at the room's point 0, 0, 0 (game units); the code gives no other ... |
| `script_op_object_release_and_notify` | Room script op 0x81: takes the person of model args[0] (200 and up: one of the room's own) out of the room and removes them from the room's list of things in ... |
| `script_op_remove_object_pairs_all_rows` | Room script op 0x86: takes person model args[0] out of every room's list of four NPC places (the same places op 0x85, Scr_AddRoomPair, fills; 0xFFFF is empty) |
| `script_op_remove_object_pairs_row` | Room script op 0x87: takes person model args[1] out of room args[0]'s list of four NPC places (see op 0x86), so that person no longer turns up in that room |
| `Script_StartColorFade` | Room script op 0x90: starts a colour fade of the screen (Task_StepColorFade): args[0] picks which of the game's stored fades (lists of colours against time) ... |
| `script_op_store_global_word_49f784` | Room script op 0x91: sets the screen's tint colour (the colour the fade of op 0x90 writes) to args[0] at once |
| `script_op_create_linked_task_type_five` | Room script op 0x94: starts a task (a small job the game runs each frame; this is kind 5 of them) that runs function args[0] of the scenario's own list of ... |
| `Script_SetGlobalMaskBit` | Room script op 0xA0: switches on mark args[0] of the scene's script mask (a row of on/off marks; the scene's drawing tests it each frame; what each mark shows ... |
| `Script_ClearGlobalMaskBit` | Room script op 0xA1: switches off mark args[0] of the scene's script mask (see op 0xA0) |
| `script_op_clear_global_mask_all` | Room script op 0xA3: switches off every mark of the scene's script mask (see op 0xA0) |
| `script_op_clear_extended_flag_bit` | Room script op 0xA5: switches off mark args[0] of the "extended flags" (File 1: one mark per room; op 0xA4 switches it on) |
| `script_op_set_scaled_parameters` | Room script op 0xA8: with args[0] 1, switches on the scene's tint (effect flag 1), sets its four values from args[1] to args[4] given in thousandths (1000 is ... |
| `script_op_store_session_counter` | Room script op 0xE8: sets use counter args[0] to args[1]: a number the script counts down, for example how many times something may still happen (op 0xE9 tests ... |
| `Script_SetDoorValueBySub` | Room script op 0xF3: sets one value of the door zone with id args[0] to args[1]; a kind 2 door has two zones and both get it |
| `Script_EnableZoneD` | Room script op 0xF6: switches on every kind 13 zone (one sort of the room's invisible areas; what it does is not known yet) whose second number is args[0] and ... |
| `Script_EnableZoneByIds` | Room script op 0x101: switches on every zone with id args[0] and second number args[1] (some zone kinds carry a second number beside their id) |
| `Script_SetSharedControlByte` | Room script op 0x102: stores args[0] in place args[0] of a table of control bytes (set_shared_control_byte): it passes the same number as both the place and ... |
| `Script_SetZone4Value` | Room script op 0x107: sets one value of every kind 4 zone (one sort of the room's invisible areas; what it does is not known yet) whose second number is ... |
| `script_op_set_global_byte_4bae89_bit1` | Room script op 0x10A: switches on the lowest mark (bit 0, value 1) of one game byte (at address 0x48C019; File 2's job runner sets the same byte to 3 for a ... |
| `Script_ShowTimedText` | Room script op 0x132: shows text message args[0] on screen for 60 frames (2 seconds) |
| `script_op_store_banked_halfword_4ba420` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `Scr_ReleaseEnemyGroup` | Room script op 0x165: switches enemy group args[0] off: it clears the group's mark in the world state's list of switched-on enemy groups (gWorldState.setFlags; ... |
| `Script_PutBackItem` | Room script op 0x174: puts the item back at item place args[0] (a spot in the room where an item lies), with args[1] handed on to ItemPlace_PutBack (what that ... |
| `Script_SetRoomVariantAndRefresh` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1], then sets the rooms up again from the room script (func_00825E30 ... |
| `func_006D0360` | Action 1 of the room script's Thanatos: sends his scenario message once (a message to the other players, sent the first time only), then runs this frame's ... |
| `Enemy_StepTurnToPoint` | A step of the room script's Thanatos (action 1): turns him toward his goal point (motion 7 to turn one way, 8 the other, whichever is shorter) until the point ... |
| `Enemy_RunActionWithTimer` | Action 2 of the room script's Thanatos: runs this frame's sub-step from his list of action-2 steps (by act[1]; his attacks) and counts down a timer of his ... |
| `Enemy_IsTargetClose` | Tells whether the room script Thanatos's target is close enough to strike: within 200 game units when the target's condition (its health state) is 2 or 3, or a ... |
| `Enemy_StartRandomAttack` | Picks a random row (0 to 15) for the next action pick, keeping it in the shared place Scr_PickRangeAction reads, and puts the room script's Thanatos in action ... |
| `Enemy_ClassifyMotion` | Sorts the motion the room script's Thanatos is playing, for his hit step (Thanatos_TakeHitB): it looks at two particular motions (the first entries of two ... |
| `MotionActor_PlayFrameSounds` | The animation events of Thanatos's motions (File 1's copy; Thanatos_PlayMotionEvents hands them here): plays the sounds and starts the attacks tied to frames ... |
| `ScriptOp_DrawTickTimer` | Room script op 0x133: draws the on-screen countdown as MM:SS:CC (minutes, seconds, hundredths) from timer args[2] (one of the script's eight value places, ... |

### [scripts_6.c](scripts_6.c)

| Function | What it does |
|---|---|
| `script_op_condition_flag_bank` | A room script if (op 0x1AC, 428, found only in the per-player table used in single play): tests flag args[1] of flag group args[0] (0 to 2: the world state's ... |
| `Enemy_StepToWaypoint` | Puts the room script's Thanatos on the next place of its route: step 0 is its target's place; steps 1 to 16 take the route nodes of a fixed list of 16 in turn, ... |
| `func_006D3320` | Action 3 (reacting to a hit) of the room script's Thanatos (Thanatos_UpdateScripted runs its actions): it puts mark 0x10 on Thanatos's enemy set (what that ... |
| `Enemy_StepHitReaction` | The hit-reaction sub-step of the room script's Thanatos (one of the steps func_006D3320 runs): reacts to a hit with a motion picked by where the hit came from ... |
| `Enemy_StartMotionsFromTable` | Starts a motion (by its row in a fixed table of motion numbers) on every animation layer (one part of the body's animation) of the enemy whose motion bank ... |

### [scripts_10.c](scripts_10.c)

| Function | What it does |
|---|---|
| `Enemy_StartMotionForSet` | Starts a motion (an animation, by its number) on enemy t from frame start of the motion, blending in from the old motion over blend frames |

### [scripts_11_f1.c](scripts_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Equal` | Answers 1 when a equals b |
| `script_op_queue_actor_control` | Room script op 0x69 (105): sends player args[0] (4 is ours) on |
| `script_op_queue_actor_control_with_mode` | Room script op 0x6C (108): as op 0x69 above, but first it gives the player reaction args[3] (a reaction is a short action the character plays, by its number) |
| `script_op_create_actor_callback_task` | Room script op 0x92: starts a task (a small job the game runs each frame) that turns one of the room's models: args[0] picks the model from the room script's ... |
| `script_op_set_extended_flag_bit` | Room script op 0xA4: switches on room args[0]'s mark in a list of one mark per room (the "extended flags") |
| `script_op_clear_actor_mapping_flag80` | Room script op 0xB0: shows the room part (a piece of the room's scenery) that the room script's list of 32 models gives for args[0]: it switches off that ... |
| `script_op_clear_alternate_actor_mapping` | Room script op 0xB2: shows the room part that a second list gives for args[0]: the room data's list of 16 models (Room_ModelOfTableEntry), not the room ... |
| `script_op_set_alternate_actor_mapping` | Room script op 0xB3: hides the room part that the room data's list of 16 models gives for args[0] (the opposite of op 0xB2) |
| `script_op_adjust_actor_matrix` | Room script op 0xB4 (180): turns room model args[0] (a piece of the room, such as a shelf or a gate) by entry args[1] of a fixed table (three angles per entry, ... |
| `script_op_set_grid_object_pos` | Room script op 0xC4 (196): moves room object args[0] (0 to 31; a thing you can push or stand on) to square args[1], args[2] of the room's floor grid (the ... |
| `script_op_if_counter_unsigned_compare` | Room script op 0x113, an if: compares script counter args[0] (0 to 3; a number the room's script keeps for itself, such as how many times something happened) ... |
| `script_op_disarm_type33_records` | Room script op 0x161: switches off the enemies of type 51 (0x33; which enemy that is is not known yet) that belong to owner args[0] (a number the enemy and its ... |
| `script_op_arm_type35_records` | Room script op 0x163: switches on every enemy of type 53 (0x35; which enemy that is is not known yet) that belongs to owner args[0] (the group number the enemy ... |
| `Scr_SetPlayerStatusBit` | Room script op 0x1AD (429, found only in the per-player table used in single play): for player args[0] (0 to 2) when in the game, sets one of the player's ... |
| `func_006D0C00` | A step of the room script's Thanatos: plays motion 10 (0xA, the turn-round animation); when it ends it waits 2 sixtieths of a second (one frame in normal ... |
| `func_006D11C0` | A step of the room script's Thanatos: plays the motion his action names (act[1], blended over 20 motion frames), then waits for his second timer (frames, ... |
| `func_006D2B30` | The number the room script's Thanatos's walk gives this frame: 0 when he is within 300 game units of his target; else 1 when his walk motion (motion 200, 0xC8) ... |
| `func_006D34D0` | In an online session (session sub-mode 1 or 2), sends the other players the room script Thanatos's latest change (his message number, tellOthers), so their ... |
| `func_006D3510` | A step of the room script's Thanatos when he is struck and held: nothing can hit him and players' aim skips him |
| `func_006D3800` | Called by Enemy_StartMotionForSet each time the room script's Thanatos starts a new motion |

### [scripts_11_f2.c](scripts_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_LoopBackF2` | Room script op 0x02: jumps back to the loop start op 0x01 marked, as File 1's Scr_LoopBack does |
| `Scr_LoopBackAndYieldF2` | Room script op 0x0A: the same body as Scr_LoopBackF2; the interpreter stops this script for the frame after op 0x0A. Returns 1 |
| `Scr_PlaceItemAgainF2` | Room script op 0x33: places the item at item place args[0] again; lying in this room, it gets its pick-up area back (ItemSlot_PlaceAgain), as File 1's ... |
| `Scr_NpcHoldItem` | Room script op 0x3D: each NPC (a person the game runs) of model args[0] with second number args[2] (a number its record carries; what it stands for is not ... |
| `Script_SetFlag` | Room script op 0x44: sets flag args[0] of the bank of 128 once-only flags (the flags zones and story items use so they happen only once; FlagBank_Set) |
| `Scr_ShowMapLevel` | Room script op 0x4C: shows floor args[0] of the map (Map_ShowLevel) |
| `Scr_SetRoomVariant` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] |
| `Script_SendOutLocalPlayer` | Room script op 0x60: unless our character is out of the game, sets two marks of the game's state that say they are away (two bytes; which code reads them is ... |
| `Script_SetAllPlayersForm` | Room script op 0x64: sets every player's "form" number to args[0] (which version of the character's body and moves the game uses; what each number picks is not ... |
| `func_0066E730` | Room script op 0x67: sets player args[0]'s "placed" mark in the world state to 0xFF, unless it is 0 |
| `func_0066E940` | Room script op 0x6A: as op 0x67 for all four players: each "placed" mark that is not 0 becomes 0xFF (0: waiting to be put on a start point; 1: put there) |
| `Scr_FadeOutStream` | Room script op 0x75: fades the music (the stream of sound read from the disc, on channel 0) out to silence over args[0] frames (30 a second) |
| `Scr_FadeInStream` | Room script op 0x76: fades the music (stream channel 0) up to full loudness (127, 0x7F, the top of its scale) over args[0] frames (30 a second) |
| `func_0066EF40` | Room script op 0x8D: hands person args[0] (200 and up: one of the room's own) and the number args[1] to a function not turned into C yet ... |
| `func_0066F2A0` | Room script op 0x83: stores args[1] in place args[0] of a table of bytes in the world state, the one that follows the room variants |
| `Scr_StartEffect` | Room script op 0xA6: starts scene effect set args[0] (Room_StartEffectSet knows two: the moving effects of one room of scenario 1 and the following effects of ... |
| `Scr_EndEffects` | Room script op 0xA7: ends the visual effects that carry effect flag 0x20000 (which effects carry it is not known yet) |
| `func_0066FC50` | Room script op 0xB0: shows the room part (a piece of the room's scenery) that the room script's list of 32 models gives for args[0]: it switches off that ... |
| `func_0066FC90` | Room script op 0xB1: hides that room part: it switches on its "hidden" mark (0x80), as File 1's Scr_HideRoomPart |
| `func_0066FCD0` | Room script op 0xB2: shows the room part that a second list gives for args[0]: the room data's list of 16 models, not the room script's list of 32 that op 0xB0 ... |
| `func_0066FD10` | Room script op 0xB3: hides the room part that the room data's list of 16 models gives for args[0] (the opposite of op 0xB2) |
| `Scr_EnableGridPart` | Room script op 0xC0: switches on room object args[0] (a thing you can push or stand on) and rebuilds the room's collision |
| `Scr_DisableGridPart` | Room script op 0xC1: switches off room object args[0] |
| `Scr_FlagIfCharacterIn` | Room script op 0xEB: sets our event flag args[2] when some player was last hit by a character of kind args[0] whose record holds args[1] as its second number ... |
| `func_00671410` | Room script op 0xF0: switches off mark args[0] of the upper row of the drawing marks (a row of on/off marks that picks which room parts are drawn; door-sliding ... |
| `func_00671690` | Room script op 0xF7: stores args[0] in one 16-bit number of the room's work area (at address 0x475078; what reads it is not known yet) |
| `Scr_SetDoorZone` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `Scr_MakeCharacterReact` | Room script op 0x100: our character plays reaction args[0] (a reaction is a short action the character plays, such as a flinch, by its number), with no number ... |
| `func_00671810` | Room script op 0x103: sets one byte of player args[0]'s record to args[1] (what that byte does is not known yet) |
| `Scr_CloseMenus` | Room script op 0x108: gives our character flag 0x400 (what it does is not known yet), stops the map and the status screen opening (two marks of the game's ... |
| `Script_SetPlayerFlag80000` | Room script op 0x10B: gives player args[0] (4 is ours) flag 0x80000 (what it does to the player is not known yet) |
| `Scr_ClearFacts` | Room script op 0x117: sets the four counts of uses of the counted item (one count per player) back to 0 |
| `Scr_SetLastPickedItem` | Room script op 0x118: picks the item whose uses the game counts (the counts op 0x117 clears) to be args[0] |
| `Script_EnterAlwaysTrueIf` | Room script op 0x158: an if that always passes; it only counts one more if level |
| `script_op_arm_type35_records` | Room script op 0x163: switches on every enemy of type 53 (0x35; which enemy that is is not known yet) that belongs to owner args[0] (the group number the enemy ... |
| `Scr_FlagIfHoldingItem` | Room script op 0x172: sets scene flag args[1] (a flag kept in the world state for this play-through) when our character carries item args[0], and clears it ... |
| `Thanatos_StepTurnAround` | Thanatos step: plays motion 7 (his turn-round animation); when it ends it waits 2 sixtieths of a second (one frame in normal play), then turns him half a turn ... |
| `Thanatos_StartGoHome` | Thanatos gives up and goes home: it starts action 7 (going home) and, in rooms 4, 80 and 86 (0x50, 0x56), picks its first step (0 or 1) from a small table with ... |
| `Actor_IsAtSavedPoint` | Answers 1 when the enemy's saved point is the same as the point its steps aim at (the point it walks to, or its target's place, by step), else 0 |
| `func_006D0950` | Answers 1 when the enemy's stand point (where it last stood still) is the same as the point its steps aim at (the point it walks to), else 0 |
| `Thanatos_RunAction` | One of Thanatos's actions: runs this frame's sub-step from the action's list of steps (by act[1]), then, outside the Showdown scenarios (scenarios 21 to 23, ... |
| `Thanatos_SetTurnToPoint` | Sets how Thanatos turns to face a point: frames is his turn speed (angle units per 60th of a second; 0x10000 is a full turn), so each game frame he turns ... |
| `func_006D2460` | Whether Thanatos should let go of his target: yes for a player or NPC that is out of the game, is dying (status mark 8) or has status mark 0x400 (not known ... |
| `Thanatos_CanKeepTarget` | The opposite question of func_006D2460: 1 while Thanatos may keep his target: a player or NPC that is in the game, not dying (status mark 8), without status ... |
| `func_006C21E0` | The number Thanatos's walk gives this frame: 0 while his target is within 300 game units; 1 during any motion but his walk (motion 200, 0xC8); on frames 26, ... |
| `filter_kind_by_distance` | Answers the kind of move asked for while the target is within that kind's reach, else 0 |
| `Thanatos_RunSpottedAction` | Thanatos's action once he has seen a player: notes his target in a shared place the steps read (with no target he chooses what to do next instead, ... |
| `Thanatos_RunUntouchableAction` | Thanatos's action while he cannot be hurt: it sets his movement marks (moveFlags 0xF), makes him unhittable (his no-hit timer set to "for ever"), and makes the ... |
| `func_006D4680` | One of Thanatos's actions: makes the players' aim skip him (enemy flag 1) and runs this frame's sub-step from the action's list of steps (by act[1]) |
| `func_006D47F0` | Called by Thanatos_SetMotion each time File 2's Thanatos starts a new motion |
| `func_006D4F90` | Finds the first of the four players behind Thanatos: one he would notice if he faced the other way, within 500 game units and a 0x5550 angle (a third of a ... |
| `Enemy_IsTargetBlocked` | Tells whether something stands between Thanatos and his target: a wall of the room's collision shapes on the line between them (0x20FFFF picks which kinds of ... |
| `Enemy_IsInBusyAction` | Tells whether the enemy's saved action (the action it saved before it slid away, which Enemy_StepReturnToPost takes up again) is 1, 5 or 6: the actions after ... |
| `Thanatos_PlayMotionEvents` | Thanatos's animation events (enemy type 43): the sounds and attacks tied to frames of each animation |
| `func_006D8C10` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `func_006D97F0` | Room script op 0x1A8 (424, found only in the per-player table used in single play): sets the partner mode of every computer-controlled partner to args[0] when ... |
| `Script_SetPlayerStatusFlag` | Room script op 0x1AD (429, found only in the per-player table used in single play): for player args[0] (0 to 2) when in the game, sets one of the player's ... |
| `Enemy_StepTurnAround` | A step of the room script's Thanatos (File 2's copy of func_006D0C00): plays motion 10 (0xA, his turn-round animation); when it ends it waits 2 sixtieths of a ... |
| `func_006D2B30` | The number the room script's Thanatos's walk gives this frame (File 2's copy): 0 when he is within 300 game units of his target; else 1 when his walk motion ... |
| `func_006DDD20` | File 2's copy of func_006D3800, called by Enemy_StartMotionForSet each time the room script's Thanatos starts a new motion |
| `func_006DE4B0` | Finds the first of the four players behind the room script's Thanatos: one he would notice if he faced the other way, within 500 game units and a 0x5550 angle ... |
| `Char_ResetToStart` | Puts a character back to its start: action 1 at step 225 (0xE1; what that step does is not known yet), saves where it stands as its start, and sends its state ... |

### [scripts_12_f1.c](scripts_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_restart_kind5_zone` | Room script op 0x57: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], and gives it three numbers: args[1] (its main ... |
| `script_op_publish_terminal_actor` | Room script op 0x60: unless our character is out of the game, sets two marks of the game's state that say they are away (two bytes; which code reads them is ... |
| `script_op_set_all_actor_byte54d` | Room script op 0x64: sets every player's "form" number to args[0] (which version of the character's body and moves the game uses; what each number picks is not ... |
| `Scr_NewModelCallbackTask` | Room script op 0x93: starts a task (a small job the game runs each frame) that moves one of the room script's models along a set path |
| `script_op_if_mapped_item_present` | Room script op 0xC3, an if on room object args[0] (a moving piece of the room; a fixed table turns the script's number into the object): with args[1] not 0 it ... |
| `script_op_condition_use_counter` | Room script op 0xE9, an if on a use counter: one of two numbers the script sets (op 0xE8, in scripts_2.c) and counts down, for example how many times something ... |
| `Scr_IfFlagPair` | Room script op 0xED, an if on two flags of the same number args[0]: a scene flag (kept in the world state for this play-through) and the flag of that number in ... |
| `Scr_RestartKind5ZoneFull` | Room script op 0x134: resets and switches on every kind 5 zone (a spot the player can check) with id args[0] and fills four of its values: args[3] its main ... |
| `script_op_if_any_player_out_of_game` | Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game; with 0 it passes when at least one is (the name reads as the ... |
| `Scr_IfPlayerCountInRoom` | Room script op 0x153, an if on how many players are in room args[0] |
| `script_op_update_record_transform` | Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group number args[1] to the point args[2], ... |
| `script_op_set_item_count_capped` | Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the item's full count |
| `Scr_SetFlagIfHasItem` | Room script op 0x172: sets scene flag args[1] (a flag kept in the world state for this play-through) when our character carries item args[0], and clears it ... |
| `func_006D1360` | The first two attacks of the Thanatos a room's script drives, steps 0 and 1 of his action 2 (attack): he attacks with one of two motions |
| `func_006D0150` | Sets up the room script's Thanatos as he appears: he targets the first player in play (kept in a shared place the steps read), gets his place and turn (the 4x4 ... |

### [scripts_12_f2.c](scripts_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfCoinToss` | Room script op 0x05, an if on a coin toss (args[0] picks which of the game's random-number series it draws from): passes on heads (1) when args[1] is not 0, on ... |
| `Scr_IfRandomFlag` | Room script op 0x49, an if on one flag, picked at random, of the bank of 128 once-only flags (the flags zones and story items use so they happen only once) |
| `Scr_IfRoomPart` | Room script op 0xC2, an if: passes when room object args[0] (a moving piece of the room, such as a door or a lift; a fixed table turns the script's number into ... |
| `Script_IfGridPresent` | Room script op 0xC3, an if on room object args[0] (a moving piece of the room): with args[1] not 0 it passes when the object exists; with 0 it passes when it ... |
| `Scr_IfKindInGame` | Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and args[1] is 0 |
| `func_00671D60` | Room script op 0x109: our character plays reaction args[0] (a short action, by its number), with args[1] as the number that goes with it |
| `Scr_IfAllPlayersIn` | Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game ("all players in"); with 0 it passes when at least one is |
| `Scr_IfOurKind` | Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and args[1] is 0 |
| `Script_IfPlayerStatus20` | Room script op 0x159, an if: passes when our character is dead (status mark 0x20) and args[0] is not 0, or is not and args[0] is 0 |
| `Scr_IfItemInRoom` | Room script op 0x178, an if: passes when at least one item with id args[1] lies in room args[0] and args[2] is not 0, or none does and args[2] is 0 |
| `Script_RemoveItemFromPlayer` | Room script op 0x179: takes item args[1] from player args[0] (4 is ours), as if used up |
| `Thanatos_StepMain` | File 2's Thanatos while he wanders: once his own step number (act[2]) is past its start (not 255 or 0), and a mark of his is clear (what that mark stands for ... |
| `func_006D35A0` | As Thanatos goes through a door (Thanatos_OpenAndCrossDoor), moves his enemy set (the game's record of where he is) on to the next room of its route, picks a ... |
| `Thanatos_PlaceAtRoomEntry` | Places Thanatos as he breaks through a door into one of four rooms (81, 83, 86 and 91; 0x51, 0x53, 0x56 and 0x5B) at a fixed position and heading for that room |
| `Thanatos_WaitThenChooseNext` | Thanatos waits 3 seconds, then chooses what to do next (Thanatos_ChooseNext) and forgets his targets |
| `Enemy_CheckNearSavedPoint` | When the enemy's saved action is one it slides back for (Enemy_IsInBusyAction: 1, 5 or 6), measures the way from the enemy to its saved place and the turn back ... |
| `Script_SetPlayerFlag1050` | Room script op 0x1A5 (421, found only in the per-player table used in single play): for each computer-controlled partner sets one of its settings to 1 when ... |
| `Scr_RemovePartner` | Room script op 0x1A9 (425, found only in the per-player table used in single play): takes computer-controlled partner args[0] out of the game: it sets five of ... |
| `Enemy_StepWaitThenAct` | Waits out the enemy's second timer (frames, counting down by 1 each frame at 30 a second) in its current motion, then runs Enemy_RecoverFromHit |
| `func_006DB4C0` | The room script Thanatos's version of Thanatos_StepMain: once his own step number (act[2]) is past its start, and a mark of his is clear (not known yet), he ... |
| `func_006D1360` | The first two attacks of the Thanatos a room's script drives, steps 0 and 1 of his action 2 (attack): he attacks with one of two motions |
| `func_006DCF50` | Starts motion 5 (a reaction motion, by its number; blended over 5 motion frames) on the room script's Thanatos and plays it to its end, then hands over to ... |
| `func_006DDFB0` | Picks a new action (four numbers) for the room script's Thanatos from a random row (0 to 15) of a fixed table, and starts its wait, unless another player's ... |
| `func_006D4380` | When another player's game runs this enemy (online, each enemy is run by one player's PlayStation and the others copy it), sends it to action 5 (waiting) with ... |
| `MotionActor_PlayFrameSounds` | The animation events of Thanatos variants other than 0 (enemy type 43, Thanatos's type number; Thanatos_PlayMotionEvents hands them here): the sounds and ... |
| `CodeMenu_BuildEntries` | Builds the four entries of the code menu's table: a mark that shows the selected one and a picture of a character (a glyph) for each digit |
| `EffectJob_SpawnAtPosition` | A File 2 room job (one of its scenario jobs): starts effect 3 (a visual effect, by its number; which one is not known yet) at the position chosen by the job's ... |

### [scripts_14_f2.c](scripts_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_NextRoutine` | Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next |
| `Script_TakeItem` | Room script op 0x35: takes item args[0] from whoever holds it (Item_TakeFromHolder) |
| `Scr_MessageF2` | Room script op 0x62: shows a message (args[0] to args[4]: which text and how) |
| `func_0066FFF0` | Room script op 0xB8, an if: passes when door args[1]'s mark in the first column of room args[0]'s saved door state (one mark per door or switch, 0 to 15; this ... |
| `Script_SetGridFlag10` | Room script op 0xC5: sets flag 0x10 of the room object (a thing you can push or stand on) with id args[0] (0 to 15) |
| `Script_SetGridFlag20` | Room script op 0xC7: as op 0xC5, with flag 0x20 (what it does to the object is not known yet) |
| `Script_SetGridFlag40` | Room script op 0xC8: as op 0xC5, with flag 0x40 (what it does to the object is not known yet) |
| `Scr_ArmZoneRandom` | Room script op 0x135: puts a file (one of the documents you can find and read) in a spot you can check: it switches on the kind 5 zone with id args[0], giving ... |
| `script_op_warp_partner_to_room` | Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], start point args[2] (one of the room's spots where characters appear), starts ... |
| `script_op_set_partner_action` | Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] (a short action, by its number) and the heading args[2] (which way it faces; ... |
| `script_op_give_slot_partner_item` | Room script op 373 (0x175): makes an item for the computer-controlled partner the script names by player number |
| `script_op_give_partner_item` | Room script op 374 (0x176): as op 373 (script_op_give_slot_partner_item), but names the player by character (0 to 7): it takes the first active player playing ... |

### [scripts_16_f2.c](scripts_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Equal` | Answers 1 when a equals b |
| `Raised` | Answers height plus rise |
| `func_0066D4F0` | Room script op 0x3E (62): finds the pick-up zone (zone kind 0x80, the area round an item lying in the room) of the item with key number args[0] and sets its ... |
| `func_0066D590` | Room script op 0x3F (63): as op 0x3E, but sets the item's pick-up zone to mode 2 (what mode 2 changes is not known yet) |
| `Scr_BookStartPoint` | Room script op 0x69 (105): sends player args[0] (4 is ours) on |
| `Scr_BookStartPointAndReact` | Room script op 0x6C (108): as op 0x69 (Scr_BookStartPoint above), but first it gives the player reaction args[3] (a reaction is a short action the character ... |
| `script_op_adjust_actor_matrix` | Room script op 0xB4 (180): turns room model args[0] (a piece of the room, such as a shelf or a gate) by entry args[1] of a fixed table (three angles per entry, ... |
| `script_op_set_grid_object_pos` | Room script op 0xC4 (196): moves room object args[0] (0 to 15; a thing you can push or stand on) to square args[1], args[2] of the room's floor grid (the ... |
| `script_op_if_counter_unsigned_compare` | Room script op 0x113, an if: compares script counter args[0] (0 to 7; a number the room's script keeps, such as the players' total points from op 0x116) with ... |
| `Task_StepModelRiseA` | A room model task (started by a File 2 room job, Job_RaiseModelWithCamera): ties the room model to the task's own copy of its place, so the task moves it; ... |
| `Task_StepModelRiseB` | As Task_StepModelRiseA, with sound 4 and its own list of keys; started by a File 2 room job (Job_SwapRoomModels) |
| `Task_StepModelRiseC` | As Task_StepModelRiseA, with sound 1 and its own list of keys; started by a File 2 room job (Job_RaiseModelAsEventRuns) |

### [scripts_18_f2.c](scripts_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Gives back v unchanged |
| `func_006D4B20` | Asks whether this machine runs the enemy (Enemy_IsRunHere) |
| `Enemy_StepReturnToPost` | Slides an enemy back to its saved place over 20 frames (two thirds of a second): it moves and turns a twentieth of the way each frame while one of two walk ... |
| `func_006D9760` | Room script instruction 0x1A7 (423), found only in File 2's per-player table (used in single play): when the player the script names is in the game and is a ... |
| `func_006DC4F0` | A step of the room script's Thanatos (step 6 of its step list, Thanatos_UpdateScripted) run every frame: it notes who Thanatos is after in a shared place the ... |
| `Job_StartRoomModelLift` | A room job (job 23 of File 2's scenario jobs) that lifts one of the room's models: it starts the lift task (Task_LiftRoomModelWithSound) on the room script's ... |

### [scripts_20_f2.c](scripts_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_ClearPlayerTally` | Room script op 0x115: sets the four players' points to 0 |
| `Script_SumPlayerTally` | Room script op 0x116: adds up the four players' points (their scores, see op 0x115) into script counter args[0] (a number the room's script keeps) |

### [scripts_22_f2.c](scripts_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_SetMotion` | Starts a motion (an animation, by its number) on Thanatos (the big boss) from frame start of the motion, blending in from the old motion over blend frames |

### [scripts_drafts_f2.c](scripts_drafts_f2.c)

**File 2 only.**

### [scripts_enemy_motion_change.c](scripts_enemy_motion_change.c)

| Function | What it does |
|---|---|
| `Enemy_RecoverFromHit` | Gets a scripted Thanatos back on its feet after a hit |
| `func_006D4380` | Online, only one machine decides what an enemy does |
| `func_006D4040` | Whether player p is out of enemy t's sight (Enemy_IsPlayerHidden answers; it is not about hiding in a locker) |
| `Thanatos_TakeHitB` | Takes a hit on Thanatos while the room script runs it (Thanatos_UpdateScripted; Thanatos_TakeHit is the normal one) |

### [scripts_flag_bank_conditions.c](scripts_flag_bank_conditions.c)

| Function | What it does |
|---|---|
| `Script_IfFlagMain` | Script "if": goes on only when flag n of the world's flags is as asked |
| `script_op_condition_byte_index_flag_bank` | Script "if": the same test as Script_IfFlagMain above, on flag bank 3, and with the flag's number cut to one byte (0 to 255) |
| `Script_ClearRowBit` | Script command: lets one of a room's switch timers run again |
| `Script_ArmZones` | Room script command: arms trigger zones (the spots on the floor that set something off when a character steps on them) |
| `Script_DisarmZones` | Script command: disarms trigger zones |
| `script_op_add_counter_four` | Script command: adds a number to one of the script's counters (numbers a room's script keeps for its own use, such as how many times something has happened; ... |
| `script_op_subtract_counter_four` | Script command: takes a number away from one of the script's counters (the scenario script's own numbers, as in script_op_add_counter_four above) |
| `script_op_set_zone_value` | Script command: changes the key of the doors with one id (kind-0 zones are doors) |
| `script_op_disarm_switch_zones_b` | Script command (number 0x59): disarms two sorts of switch zone with one id: kind-3 zones (flag zones) of sub-kind (their type within kind 3) 1 or 3, and kind-4 ... |
| `script_op_arm_zones_1` | Script command: arms the kind-1 trigger zones with one id, and the stored switches that match |
| `script_op_disarm_zones_1` | Script command: disarms the kind-1 trigger zones with one id, and the stored switches that match |
| `script_op_arm_zones_0_2` | Script command: arms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match |
| `script_op_disarm_zones_0_2` | Script command: disarms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match |

### [scripts_give_partner_item_f1.c](scripts_give_partner_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_give_slot_partner_item` | Room script op: gives a new item to the computer-controlled partner in player place args->player: you see it in the partner's items |
| `script_op_give_partner_item` | Room script op: as script_op_give_slot_partner_item above, but picks the partner by the character it plays (the op's first number, 0 to 7): the item id, how ... |

### [scripts_queue_requests_f1.c](scripts_queue_requests_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_queue_selected_actor_request` | Room script op: makes your own player play reaction args[0] (a short scripted move, such as a gesture; the list is D_006DDA80, and which move each number is ... |
| `script_op_queue_selected_actor_parameter` | Room script op: as script_op_queue_selected_actor_request above, with an extra value args[1] that the reaction reads (what it changes depends on the reaction) |

### [scripts_room_script_load.c](scripts_room_script_load.c)

| Function | What it does |
|---|---|
| `Script_LoadRoomScript` | Gets a newly loaded room script ready to run, when a room loads (the main program calls it; no C caller has it by name) |
| `Script_ResetRunner` | Sets up a room that has no script, when such a room loads (the main program calls it; no C caller has it by name): threads 0 and 4 run the empty script, the ... |
| `Script_LoadSceneTables` | Copies the scenario's enemy tables out of the room script when it loads (Script_LoadRoomScript calls it) |
| `Script_RunThread` | Runs script thread t for this frame: the function for each instruction (from gScriptOpHandlers) runs, and the thread steps on until it reaches an instruction ... |
| `Script_RunRoomStart` | Runs routine 0 of the room script (its start-up) on thread 0 |
| `Script_RunRoomRoutine1` | Runs routine 1 of the room script on thread 0, once, when the scenario's files have loaded (Scenario_LoadAllResources) |
| `Script_UpdateDelayedFlags` | Every frame of play (Script_Update): counts down the script's eight delayed flags (flags the script sets after a wait; in frames, 30 a second) and sets each ... |
| `Script_Update` | Every frame of play (Game_UpdateFrame): the delayed flags, thread 0, the room's texture animations, thread 1, then clears the marks of the kind-11 zones (zones ... |
| `Script_SkipInstructions` | Answers the place in the script n instructions after place pc (pc: the place a thread has reached) |
| `Script_IsIfInstruction` | Answers 1 when instruction insn opens an if-block (its command number, the opcode, is in gScriptIfOpcodes, a list that ends with -1) |
| `Script_SkipFalseIf` | When an if-instruction is false: skips forward to its matching else (0xE4; what follows it runs) or endif (0xE5), counting the ifs inside it |
| `Script_SkipElse` | At an else that is reached from a true if: skips forward to the matching endif (Scr_Else calls it) |
| `Script_StartIdleThreads` | Starts threads 1 to 3 on the built-in idle script (a script in the program that only waits) and thread 5 on the empty one when a room reloads ... |
| `Script_Load` | Copies the room script (size bytes) into the script's memory, 0x8000 bytes in, and turns the places of its 16 routines (written as distances from its start) ... |
| `Scr_StepNodeAnglePair` | Every frame Thanatos runs under the room script (Thanatos_UpdateScripted calls it), plays its two knock-back jolts: when a hit starts one ... |

### [scripts_room_script_online.c](scripts_room_script_online.c)

| Function | What it does |
|---|---|
| `WaitIsOver` | Answers 1 when a script thread has no frames left to wait (wait is 0) |
| `interpret_context_filtered_room_script` | Runs room script thread t (a thread: one of the script's parts that run side by side) until it waits or ends this frame |
| `Script_RunForAllPlayers` | Runs room script thread t (Script_RunThread calls it) |
| `query_first_context_selected_script_flag` | Answers whether story flag n of the first set is on for the character the script is running as (gScriptPlayerNo; 0 the room itself): for the room, the first ... |
| `script_op_e3_condition_first_context` | Room script op 0xE3, an if: passes when story flag args[0] of the first set (see the file top) of the player the script is running as (gScriptPlayerNo; 0 the ... |
| `script_op_ed_condition_first_flag` | Room script op 0xED, an if: with args[1] 1 it passes when story flag args[0] of the first set is on and the same flag of the second set (see the file top) off, ... |
| `script_op_ef_condition_second_context` | Room script op 0xEF, an if: passes when story flag args[0] of the second set (see the file top) of the player the script is running as (gScriptPlayerNo; 0 the ... |
| `query_second_context_selected_script` | Answers whether story flag n of the second set is on for the character the script is running as (gScriptPlayerNo; 0 the room itself): for the room, the first ... |
| `set_first_script_flag_in_selected` | Turns story flag n of the first set on for the character the script is running as (gScriptPlayerNo; 0 the room itself) |
| `set_second_script_flag_in_selected` | Turns story flag n of the second set on, as set_first_script_flag_in_selected does for the first: for the room in all three characters' banks (3, 4 and 5; ... |
| `clear_first_script_flag_in_selected` | Turns story flag n of the first set off (for the room, in all three characters' banks), the opposite of set_first_script_flag_in_selected |
| `clear_second_script_flag_in_selected` | Turns story flag n of the second set off (for the room, in all three characters' banks), the opposite of set_second_script_flag_in_selected |
| `script_op_route_global` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_route_second_context` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_1a1_set_single_actor_weight` | Room script op 0x1A1: gives a partner (a computer-run player) the behaviour profile args[2] (Partner_SetProfile): the partner in player slot args[1] (args[0] ... |
| `script_op_1a4_set_active_single_actor` | Room script op 0x1A4: stops (args[1] 1) or restarts (args[1] 0) the brain of the computer-run partner in player slot args[0]: while stopped (its byte unkFF1 is ... |
| `script_op_1a5_set_eight_active_single` | Room script op 0x1A5: with args[0] 1, every computer-run partner keeps running to the end of the way it follows (unk1034 1); with anything else it slows to a ... |
| `script_op_1a6_set_single_actor` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `script_op_1a7_clear_single_actor` | Room script op 0x1A7: ends the rule op 0x1A6 gave the partner in slot args[0] (no item, no wish), so it chooses by its normal wishes again; then it picks its ... |
| `script_op_1a8_set_eight_active_single` | Room script op 0x1A8: sets how hard the rooms are on every computer-run partner while you cannot see it: args[0] 0, 1 or 2 (any other value 0; kept in unk10A8) ... |
| `script_op_1a9_deactivate_single_actor` | Room script op 0x1A9: the partner in slot args[0] leaves play, as when a scene takes it away: its status gets the values 0x20, 0x40, 0x80, 0x100 and 0x400 ... |
| `script_op_1aa_condition_single_actor` | Room script op 0x1AA, an if: passes when the partner in slot args[0] is in room args[1] at wait place args[2] and within 30 game units of that place |
| `BitTest` | Answers whether flag n of the list of flags a is on (not 0) or off (0); flags are kept 32 to a number |
| `script_op_1ab_deactivate_selected_single` | Room script op 0x1AB: when the player the script runs as (gGame.playerNo, which Script_RunForAllPlayers sets to each character in turn) is a computer-run ... |
| `script_op_1a0_select_single_resource` | The PAL build reads the list into locals through a stepping copy of its pointer |
| `ScriptOp_SetZoneValue` | Room script op 0x50 in the per-player run: changes the key of a door: sets the item that opens it (args[1]; -2 none) on the room's door zones (a zone: an ... |
| `script_op_f3_set_scene_half_66` | Room script op 0xF3: sets how hard the door with id args[0] is to pick: the row of lock-pick limits it uses (args[1]; kept at 0x66 of the door zone) |
| `script_op_f0_clear_room_mask_byte` | Room script op 0xF0: the opposite of op 0xF1: turns off mark args[0] of the room it runs in, in the partners' map (the ways a partner may take test these ... |
| `script_op_f1_set_room_mask_byte` | Room script op 0xF1: turns on mark args[0] of the room it runs in, in the partners' map (gPartnerRooms[gScriptRoom].ids; the ways a partner may take test these ... |
| `script_op_f6_activate_category_d_scene` | Room script op 0xF6: turns on the kind 13 zones (shutters and locks you force or pick open) with id args[0] and gives them args[1] (kept at 0x62 of the zone; ... |
| `ScrOnline_ArmZones` | Room script op 0x104 in the per-player run: turns on the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; each kind keeps its id ... |
| `ScrOnline_DisarmZones` | Room script op 0x105 in the per-player run: turns off the zones op 0x104 turns on; you then set nothing off by stepping there |
| `func_006CDD80` | Room script op 0x53 in the per-player run: turns off the flag zones (kind 3) of sub-kind (type within the kind) 0 or 2 and the item zones (kind 4) whose number ... |
| `func_006CDC00` | Room script op 0x52 in the per-player run: turns on the zones op 0x53 turns off; a sub-kind 2 zone also takes args[1] as its number kept at 0x58 (what that ... |
| `func_006CDFF0` | Room script op 0x58 in the per-player run: as op 0x52 for flag zones (kind 3) of sub-kinds 1 and 3 (a sub-kind 3 zone takes args[1] as its number kept at 0x58) ... |
| `Script_StartRoomThread` | Starts script thread t at routine 8 of room room's script, and thread 5 at routine 12 (0xC), with no wait, so that room's events run for a character |
| `Script_StartPlayerThreads` | Starts each of the first three characters' script thread on the script of the room it is in |
| `Script_StartPartnerThread` | For one of the first three characters: starts its script thread on the script of its room |
| `Script_RunOwnRoomThread` | Starts the first character's script thread on room's script and runs it at once as our own player (gScriptOwner 2, player 1) |

### [start_zone_interaction.c](start_zone_interaction.c)

| Function | What it does |
|---|---|
| `Zone_StartInteractionForCharacter` | Starts what an action zone (a trigger zone of kind 7; this is the kind 7 entry of the zones' table of functions, D_006D6D00) asks of the player who touches it |

### [thanatos_leap_along_route.c](thanatos_leap_along_route.c)

| Function | What it does |
|---|---|
| `Thanatos_ScriptedLeapAlongRoute` | A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each time it comes down on the next waypoint ... |
| `Thanatos_ScriptedJumpAtTarget` | The second Thanatos leaps up out of sight and comes down where its target stands, once, then goes on |

### [thanatos_pick_action_from_table_f1.c](thanatos_pick_action_from_table_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_PickActionFromTable` | Picks the actor's next action from D_007092F0 by whether its target is past 300 units, sets its wait timer, and starts motion 4 when entering action 6, step 1 ... |

### [thanatos_scripted_chase_walk_step_f1.c](thanatos_scripted_chase_walk_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ScriptedChaseWalkStep` | A scripted Thanatos's chase walk (a step from its tables): like Thanatos_ChaseWalkStep it walks after its target, by the route map (Nav_NextPoint) while ... |

### [thanatos_scripted_jump_at_target_f1.c](thanatos_scripted_jump_at_target_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ScriptedJumpAtTarget` | A scripted Thanatos's leap onto its target: it crouches (motion 5) unless already standing in motion 4, jumps up and forward with motion 0x11 (rising at 150, ... |

### [thanatos_scripted_patrol_walk_step_f1.c](thanatos_scripted_patrol_walk_step_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ScriptedPatrolWalkStep` | A scripted Thanatos's patrol walk: it walks (motion 3) from route node to node, each time taking the neighbour most nearly ahead, steering at its own turn ... |

### [thanatos_scripted_route_run_f1.c](thanatos_scripted_route_run_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Thanatos_ScriptedRouteAheadStep` | A scripted Thanatos walks the route ahead: from route point to route point, each time to the neighbour most nearly ahead (Nav_NeighbourToward), with motion 4 |
| `Thanatos_ScriptedChaseRunStep` | A scripted Thanatos runs after its target for up to 4 seconds (then rests: action 2, step 3), steering at four times its turn speed |

### [thanatos_scripted_steps.c](thanatos_scripted_steps.c)

| Function | What it does |
|---|---|
| `Thanatos_ScriptedTryRetarget` | Decides whether Thanatos, while the room's script runs it, attacks a player now; you see it turn and go for them |

### [tick_actor_follow_target_f2.c](tick_actor_follow_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_FollowTarget` | Action 6 (chasing) of Thanatos in File 2 (entry 6 of its action table D_0074C830): runs every frame while it chases a player, and you see it follow them |

Made by `tools/signs.py`.
