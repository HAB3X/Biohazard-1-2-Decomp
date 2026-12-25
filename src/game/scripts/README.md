# Scripts

**You are in:** [start](../../README.md) > [src](../..) > [game](..) > **scripts**

**This folder:** The scripts that run a room's events.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camera_step_sequence.c](camera_step_sequence.c)

| Function | What it does |
|---|---|
| `Actor_StepCameraSequence` | Runs a scripted actor's three-shot camera move, once a frame: modes 1 to 3 each wait out a countdown (frames, from D_0023B3B0's table, divided by the frame ... |

### [enemy_zone.c](enemy_zone.c)

| Function | What it does |
|---|---|
| `Scr_SetFlagWhenEnemiesInZone` | Room script op 0x167: sets a flag when enemies are in a kind 12 zone (args: zone number, 0 event flag or 1 scene flag, the flag, the enemies' group ... |

### [find_player_behind_actor_f1.c](find_player_behind_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_FindPlayerBehind` | Finds the first of the four players behind actor t: one t would notice if it faced the other way, within 500 game units and a 0x5550 angle (a third of a turn; ... |

### [motion_step_floor_effects.c](motion_step_floor_effects.c)

| Function | What it does |
|---|---|
| `Scr_MotionStepSpawningFloorEffects` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17 puts effect 0x81 on the floor under two bones of ... |

### [room_model_turn.c](room_model_turn.c)

| Function | What it does |
|---|---|
| `RoomCounter` | Gives room counter index of the current room (File 1 has 24 a room, File 2 has 32) |
| `RoomEventSet` | Whether event flag n is set |
| `Scr_TriggerRoomModelTurn` | Room script op 0x95: turns one of the room's models (the player's turn-model task) when room counter args[2] has run out and flag args[4] is not set yet, or at ... |
| `script_op_start_actor_callback` | Room script op 0x95 in the per-player table (gScriptOpHandlersPerPlayer, single play): the same as Scr_TriggerRoomModelTurn, but it only waits for the counter, ... |

### [room_script_instructions.c](room_script_instructions.c)

| Function | What it does |
|---|---|
| `refresh_session_flag` | Every frame: clears our player's flag args[1], then sets it again while our player is Mark in motion 0x16 holding the NPC of model 0x1D. In Outbreak and ... |
| `ScriptJob_SpinModelWithSound` | Starts ModelSlot_TurnYByFixedCurve on room part args[2], then every 90 frames (3 seconds at 30 a second) nudges it and plays sound 0x73 or 0x74 at random |
| `RoomJob_RunByKind` | Runs a scenario job's handler by its kind: offline, a partner's job (any player but the first) from the second table (D_006D5D30), every other job from the ... |
| `Zones_ClearKind11Bits` | Clears the timer-running bit (TimerRunningBit_Clear) of each kind-11 zone whose unk4C is 1 |
| `Zone_FindDoor` | Answers the door zone (kind 0 or 2) with id id, searching from the newest; NULL when none |
| `Zone_FindDoorSub` | As Zone_FindDoor, but a kind-2 door zone must also have sub-number sub (its unk50) |
| `Player_IsBusy` | Answers 1 when our player is busy and cannot take a question: D_0048BF7E is set (gGame.unk1E) or its status has bit 0x80000 |
| `Player_IsBusyOrFlagged` | Answers 1 when Player_IsBusy does or our player's status has bit 0x20000 |
| `Job_WaitIfPlayerBusy` | When our player is busy (as Player_IsBusyOrFlagged tests): sets job j's step to v and, with mode 1, frees our player (reaction 0); answers 1 |
| `admit_flag68_timer_callback` | While flag args[2] (player 0's flags) is set and no menu is up, draws the timer on screen through job hook 1; once the flag is cleared the job ends |
| `Hud_DrawSmallPic` | Draws small picture pic of D_006D6820 at column col (x from D_006D6800, 24 pixels down) in color |
| `Job_Clear` | Ends a job: takes its draw hook away if it has one and clears it |
| `Job_Hook` | Gives job j hook slot a and starts fn as the job's drawing each frame (the question box, the cursor, a timer) |
| `Job_Unhook` | Stops hook slot a's drawing and clears the slot |
| `Job_StepPromptWait` | Forces room camera args[2] (unless it is 0xFF) and shows message args[3] for up to 60 frames (2 seconds), or until the player presses confirm; then asks yes/no ... |

### [scr_pick_range_action.c](scr_pick_range_action.c)

| Function | What it does |
|---|---|
| `Scr_PickRangeAction` | Picks enemy e's next action, three numbers from D_007093F0, by its kind, whether its target is near or far (more than 120 game units) and a random row (0 to ... |
| `Scr_RemapAbsentChars` | Lists the playable characters nobody plays (of the eight), then turns every stand-in model into one of them: NPC models and the model numbers in D_0048A010's ... |

### [script_op_select_npc_item_f1.c](script_op_select_npc_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_select_npc_item` | Room script op: the first NPC of model args[0] that carries an item with id args[1] (in one of its four item places) holds that item |

### [script_op_select_resource.c](script_op_select_resource.c)

| Function | What it does |
|---|---|
| `Scr_SelectItemById` | Room script op: player args[0] takes in hand the item with id args[1] (at byte 4) when they carry it |
| `Scr_SelectItemByType` | Room script op: every player of character args[0] takes in hand the item with id args[1] (at byte 4) when they carry it, looked up as Scr_SelectItemById does |

### [script_op_set_resource_flag10_f1.c](script_op_set_resource_flag10_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_resource_flag10` | Room script op: room object args[0] (its script number, 0 to 31) gets flag 0x10 |

### [script_ops_pair_flag_and_room_pick_f1.c](script_ops_pair_flag_and_room_pick_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_flag_on_actor_pair_match` | Room script op: sets event flag args[2] when some player's last hitter is an enemy of kind args[0] whose byte 4 is args[1] |

Drafts that do not match the game yet: `ScriptOp_MoveEnemySetToPlayer`.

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
| `Scr_StartTimer` | Room script op 0x05: starts our player's script timer args[0] to count args[1] frames (30 a second), with args[2] saying what it is for; a timer already ... |
| `Scr_StopTimer` | Room script op 0x06: stops our player's script timer args[0] |
| `Scr_NextRoutine` | Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next |
| `Scr_IfEventFlag` | Room script op 0x08, an if: passes when event flag args[0] (a story switch, such as "this door was opened") is set and args[1] is 1, or is clear and args[1] is ... |
| `Scr_LoopBackAndYield` | Room script op 0x0A: jumps back to the loop start, as op 0x02 does; the interpreter stops this script for the frame |
| `Scr_FlagOp` | Room script op 0x0B: sets (args[2] 1) or clears (0) flag args[1] |
| `Scr_SetFlag` | Room script op 0x0C: sets (args[2] not 0) or clears (0) bit args[1] of the game-wide flags (args[0] 0) or of the scene's fourth flag bank (any other args[0]) |
| `Scr_NextRoutineAndYield` | Room script op 0x0D: jumps to the start of the next routine, as op 0x07 does; the interpreter stops this script for the frame |
| `Scr_CameraOn` | Room script op 0x10: lets room camera args[0] be used (its on byte, at 0x34, set to 1) |
| `Scr_CameraOff` | Room script op 0x11: stops room camera args[0] being used |
| `Scr_AllCamerasOn` | Room script op 0x12: lets every room camera be used |
| `Scr_ForceCamera` | Room script op 0x13: switches the view to room camera args[0] (Camera_ForceRoomCamera, with args[1]) |
| `Scr_ReleaseCamera` | Room script op 0x15: when room camera args[0] is the one in use, lets go of it (the hold at byte 6 cleared) and switches it off, so the normal camera choice ... |
| `Scr_IfCameraKind4` | Room script op 0x14, an if: passes when the camera's kind (byte 0x25) is not 4 and args[0] is 1, or is 4 and args[0] is 0 |
| `Scr_CameraView` | Room script op 0x16: asks for a set camera view (Camera_AskForKind5View) from args[0] to args[2], with args[3] a percentage turned into a scale (100 is 1.0) |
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
| `Scr_IfItemCount` | Room script op 0x36, an if: compares the count of the carried item with id args[0] (byte 0x24 of its record, such as the bullets in a gun) with args[1] |
| `Scr_ItemPlaceGlint` | Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off (args[1]) |
| `Scr_GiveCharExtraItem` | Room script op 0x38: makes item args[1] (args[2] goes with it) for player args[0] and puts it in their first empty place: ids 400 to 420 go in the 32-place ... |
| `Scr_GiveKindExtraItem` | Room script op 0x39: as op 0x38, for the first active player whose character is args[0]; when that player has no empty place it tries the next one of that ... |
| `Scr_GiveEnemyExtraItem` | Room script op 0x3A: makes item args[1] (args[2] goes with it) for the NPC with number args[0] and puts it in the NPC's first empty item place (four, at byte ... |
| `Scr_Message` | Room script op 0x62: shows a message (args[0] to args[4]: which text and how) |
| `Scr_SetFlagByZone` | Room script op 0xE7: sets our event flag args[0] when the area (zone) of kind 3 with that id holds every player (args[1] 0; players out of the game count as ... |
| `Scr_SetFlagWhenInZone` | Room script op 0x157: switches on the kind 12 zone args[0] and, when one player stands in it, sets flag args[2] (our event flag when args[1] is 0, else a scene ... |
| `Scr_IfKindInGame` | Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and args[1] is 0 |
| `Scr_Else` | Room script op 0xE4, the else: reached at the end of a passed if's block, it skips to the matching endif |
| `Scr_IfOurKind` | Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and args[1] is 0 |
| `Scr_IfPlayerTest` | Room script op 0x156, an if that asks one question about one player |
| `Scr_IfPlayerInRoom` | Room script op 0x150, an if: passes when player args[0] (4 is ours) is in the game and in room args[1] and args[2] is not 0, or is out of the game or elsewhere ... |
| `Scr_EndIf` | Room script op 0xE5, the endif that closes an if block |
| `Scr_IfFlagB` | Room script op 0xE6, an if: passes when bit args[0] of the game-wide flags (gGlobalFlags) is set and args[1] is 1, or is clear and args[1] is 0 |
| `FlagTest` | Tests bit n of a flag list; not 0 when it is set |
| `Scr_IfFlagAB` | Room script op 0xEC, an if: passes when event flag args[0] is set while the game-wide flag of the same number is clear, and args[1] is 1; with args[1] 0 it ... |
| `Scr_IfDifficulty` | Room script op 0xEE, an if: compares the difficulty (gGame.difficulty) with args[0] |
| `Scr_SetCounterByDifficulty` | Room script op 0xF2: sets room counter [args[0]][args[1]] (gRoomCounters, such as a time limit) to a value picked by the difficulty: args[2] under 100 picks ... |
| `Scr_StartEvent` | Room script op 0xD0: starts job args[1] (a small task that runs every frame beside the script) of kind args[0], running this scenario's event function ... |
| `Scr_SetupEvent` | Room script op 0xD1: as op 0xD0, but the job's function comes from the kind args[0]: from D_006D67A0 for the first player's list, D_006D67D0 for the other ... |
| `script_op_set_strided_halfword_bank` | Room script op 0xF4: sets bit args[1] of word 5 of room state row args[0] (gRoomState) |
| `Scr_FlagWordSet` | Room script op 0x40: sets bit args[1] of flag word args[0] (column 0 of gRoomState, per room) |
| `Scr_FlagWordClear` | Room script op 0x41: clears bit args[1] of flag word args[0] |
| `Scr_FlagWordSetTold` | Room script op 0x42: sets bit args[1] of flag word args[0] and tells the other players' games |
| `Scr_FlagWordClearTold` | Room script op 0x43: clears bit args[1] of flag word args[0] and tells the other players' games |
| `script_op_condition_strided_halfword` | Room script op 0xB8, an if: passes when bit args[1] of flag word args[0] is set and args[2] is not 0, or is clear and args[2] is 0 |
| `Scr_SetOption` | Room script op 0x45: fills place args[2] of the script's eight option places: D_0048BF28 gets args[1] (with bit 0x8000 added when args[0] is not 0) and ... |
| `script_op_queue_actor_type_control` | Room script op 0x68: for each player playing character args[0], sets where they go next in the scene record: room args[1], entry point args[2], not placed yet |
| `Scr_GiveCindyExtraItems` | Room script op 0x173: gives Cindy's player args[1] herbs of kind args[0] (green, blue or red: ids 0x12C to 0x12E) for her herb case |
| `Scr_AddRoomPair` | Room script op 0x85: puts the pair of numbers args[1], args[2] in the first empty one of room args[0]'s four pair places (D_0048A010; an empty place holds ... |
| `script_op_raise_global_request_4bae30` | Room script op 0x6B: sets gGame.unk60 to 1 (what reads it is not known yet) |
| `Scr_NpcAction` | Room script op 0x82: runs func_00652820 on the NPC with id args[0] |
| `Scr_SetNpcPosition` | Room script op 0x89: puts NPC args[0] (200 and up: one of the room's own) at the point args[2], args[3], args[4] (game units) through Npc_SetUnplacedPosition, ... |
| `Scr_NpcFindA` | Room script op 0x8A: calls Npc_FindRecord on NPC args[0] (200 and up: one of the room's own) with args[1] and flags 0x40000000 |
| `Scr_NpcFindB` | Room script op 0x8B: as op 0x8A, with -1 and flags 0x40000008 |
| `Scr_NpcFindC` | Room script op 0x8C: as op 0x8A, with -1 and flags 0x10 plus 0x80000000 (args[1] not 0) or 0x40000000 (0) |
| `script_op_store_indexed_byte_4b9da0` | Room script op 0x83: stores args[1] in byte args[0] of D_0048AF30 |
| `Scr_SetVar` | Room script op 0x110: sets script variable args[0] (at gScript byte 0xC8) to args[1]; a number past the last variable is ignored |
| `Scr_ClearVars` | Room script op 0x114: sets every script variable to 0 |
| `Scr_TimerOn` | Room script op 0x120: sets bit args[0] of the running timers (set_or_clear_auxiliary_spk_bit) |
| `Scr_TimerOff` | Room script op 0x121: clears bit args[0] of the running timers |
| `script_op_change_global_byte` | Room script op 0x122: sets the scene's byte 0x295 to args[0]; when that changes it, byte 0x294 becomes 0xFF (so whatever reads it starts again) |
| `Scr_SetZoneFlags` | Room script op 0x4A: for every zone (an invisible area of the room) of kind 0 or 2 with id args[0], sets its mark (byte 0x73 for kind 0, 0x72 for kind 2) and ... |
| `Scr_SetDoorLock` | Room script op 0x5F: sets the lock word (the eighth of the words at 0x5A) of every zone of kind 0 or 2 with id args[0] to args[1] |
| `Scr_SetZoneSwitchValue` | Room script op 0xB5: sets byte 0x71 of every zone of kind 0 with id args[0] to args[1] and starts its switch (Switch_StartFromZone); zones of kind 2 get the ... |
| `Scr_ArmZoneRandom` | Room script op 0x135: switches on the kind 5 zone with id args[0], giving it one of args[1] to args[4] picked at random through the difficulty's table ... |
| `Scr_ArmZoneEffect` | Room script op 0x131: resets and switches on every kind 5 zone with id args[0], gives it args[1] to args[3] (words 0x50 to 0x54), and starts its repeating ... |
| `Scr_ArmZoneA` | Room script op 0x136: resets and switches on every kind 5 zone with id args[0], gives it args[1] (word 0x50), and sets byte 0x6E. Returns 0 (the script goes on) |
| `Scr_SetExamine` | Room script op 0x55: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], with args[1] (word 0x50) and args[2]; word 0x74 ... |
| `Scr_ArmZoneSlot` | Room script op 0x130: resets and switches on every kind 5 zone with id args[0], gives it args[1] (word 0x50), and puts args[1] in its place args[2] (one of 8), ... |
| `Scr_PlaceNpc` | Room script op 0x88: places the NPC of model args[0] (200 and up: one of the room's own) at args[1], args[2], args[3] |
| `Scr_SetEnemyGroupGone` | Room script op 0x164: marks enemy group args[0] gone, so it does not come back |
| `script_op_three_byte_adapter_5a8f40` | Room script op 0x166: passes args[0] to args[2] to set_first_matching_record2e_and_emit |
| `Scr_IfAllPlayersInRoom` | Room script op 0x151, an if: passes when every player still in the game is in room args[0] (args[1] 1), or none of them is (args[1] 0) |
| `Scr_IfRoomOwner` | Room script op 0x158, an if: passes when we are the room's first owner (the player whose game runs this room; get_first_room_owner) and args[0] is not 0, or we ... |
| `Scr_IfOffline` | Room script op 0x180, an if: passes when the game is offline (args[0] 0) or online (args[0] 1) |
| `script_op_file1_return_only` | Room script op 0x190: calls func_001B2C70, which does nothing in this release |
| `script_op_call_1b3c40` | Room script op 0x191: calls func_001B2C80, which does nothing in this release either |
| `script_op_set_global_mask_all` | Room script op 0xA2: sets gScriptGlobalMask back to -1 (every bit on), as lights.c does on some frames |
| `Scr_PlayMusic` | Room script op 0x70: starts music track args[0] |
| `Scr_HideRoomPart` | Room script op 0xB1: hides the room part (a piece of the room's scenery) of model args[0], by setting its hide bit 0x80 |
| `Hud_DrawTimerDigit` | Draws one digit picture of the on-screen timer: picture pic (of the set D_006E3610) at column col (x from D_006E35F0), 24 pixels from the top, full white |
| `script_op_condition_mapped_resource_type` | Room script op 0xC2, an if: passes when room object args[0] (looked up in D_003967B0) exists, is in state args[1] and is not moving |
| `Scr_ResetExamine` | Room script op 0x56: resets every kind 5 zone with id args[0] (Zone_ResetKind5), switching it off |
| `Scr_ClearSceneSlots` | Room script op 0x6A: marks the four players' places in the scene empty (0xFF) |

### [scripts_f1.c](scripts_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_set_matching_resource_triplet` | Room script op 0x3E: finds the zone (kind 0x80) of the item lying in the room with key args[0] and sets its mode to 1 with args[1], args[2] and args[3] |
| `script_op_set_matching_resource_two` | Room script op 0x3F: as op 0x3E, with mode 2 |
| `script_op_flag_value_adapter` | Room script op 0x44: sets flag args[0] of the flag bank (FlagBank_Set) |
| `script_op_condition_byte_flag_bank` | Room script op 0x49, an if: passes when flag args[0] of the flag bank (D_0048AE10) is set and args[1] is not 0, or is clear and args[1] is 0 |
| `Script_ShowMapLevel` | Room script op 0x4C: shows floor args[0] of the map (Map_ShowLevel) |
| `Script_SetRoomVariant` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] |
| `Script_ForcePlayerDead` | Room script op 0x61: makes player args[0] dead (Player_ForceDead) |
| `script_op_sound_with_optional_position` | Room script op 0x73: plays sound args[0] |
| `script_op_call_scene_parameter_577ab0` | Room script op 0xA6: starts scene effect set args[0] (Room_StartEffectSet) |
| `script_op_call_scene_parameter_577b00` | Room script op 0xA7: ends the effects that carry the flag (Effects_EndFlaggedEffects) |
| `script_op_condition_strided_plus4` | Room script op 0xB7, an if: passes when bit args[1] of row args[0]'s flag word (D_0048AFB4) is set and args[2] is not 0, or is clear and args[2] is 0 |
| `Script_EnableGrid` | Room script op 0xC0: switches on room object args[0] (a thing you can push or stand on) and rebuilds the room's collision |
| `Script_DisableGrid` | Room script op 0xC1: switches off room object args[0] |
| `script_op_clear_resource_flag10` | Room script op 0xC6: clears flag 0x10 of the room object with id args[0] (0 to 31) |
| `script_op_set_resource_flag20` | Room script op 0xC7: sets flag 0x20 of the room object with id args[0] (0 to 31) |
| `script_op_word_adapter_5dcb60` | Room script op 0xF0: clears bit args[0] of the upper render mask, which picks the room parts drawn |
| `script_op_word_adapter_5dcb90` | Room script op 0xF1: sets bit args[0] of the upper render mask |
| `script_op_store_global_halfword_49f788` | Room script op 0xF7: stores args[0] in the halfword at 0x470928 |
| `script_op_store_actor_byte54d` | Room script op 0x103: sets player args[0]'s form byte (0x54D) to args[1] |
| `script_op_set_actor_target_transform` | Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2], args[3] (game units), and the way they ... |
| `script_op_set_selected_actor_flag400` | Room script op 0x108: gives our character flag 0x400, stops the map and the status screen opening (bits 1 and 2 of D_0048C019) and closes the status screen |
| `script_op_set_bounded_actor_flag80000` | Room script op 0x10B: gives player args[0] (4 is ours) flag 0x80000 |
| `script_op_condition_selected_actor` | Room script op 0x159, an if: with args[0] 0 it fails when our character has status bit 0x80 (in no state to act); any other args[0] always passes |
| `Scr_ArmType33Enemies` | Room script op 0x160: sets up the enemies of type 0x33 that belong to owner args[0] and are not set up yet: health args[2], radius args[3] (game units), mode ... |
| `script_op_set_armed_type33_toggle` | Room script op 0x162: switches the set-up type 0x33 enemies of owner args[0] on (args[1] bit 0 set) or off, in the enemy set records and on those already out |
| `script_op_resource_signed_byte_adapter` | Room script op 0x171: the other glint switch of item place args[0] (ItemPlace_SetNoGlint, with args[1]) |
| `script_op_secondary_noop_192` | Room script op 0x192: does nothing |
| `Script_InvalidateRegistryOwnership` | Room script op 0x193: drops what our game owns in the registry (invalidate_local_registry_ownership) |
| `script_op_warp_partner_to_room` | Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it afresh standing still, and sets it walking the ... |
| `script_op_set_partner_action` | Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] and heading args[2] (0x1000 is a full turn), starting it afresh |
| `func_006D1150` | Picks the actor's target and, when found, runs Thanatos_PickActionFromTable on it; otherwise sets the stop bit and runs the handler for the actor's substate |
| `func_006D20F0` | Copies the target's position into the actor's route and runs the handler for its substate; without a target runs Enemy_RecoverFromHit instead |
| `func_006D3A80` | Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and arms its wait |

### [scripts_f2.c](scripts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SetAreaFlag` | Sets bit `bit` of a 16-bit flag word |
| `Script_ResetThreads` | Resets File 2's room script machine before a room's script starts: threads 0 and 4 (scripts that run side by side) start at the empty script D_0023AD18 with no ... |
| `Script_LoadSceneTables` | Copies the lists of a room script into gWorldState: the area each room is in, then for three groups of enemies the type, the kind and the areas, and the models ... |
| `Script_StartRoomScript` | Starts a room's script: threads 0 and 4 begin at its routines 0 and 4, the sound slots are cleared, the offsets in its head become addresses, and its tables ... |
| `Scr_NopF2` | Room script op 0x00, and every unused op code: does nothing, as Scr_Nop does in File 1 |
| `func_0066C950` | Room script op 0x16: asks for a set camera view through func_00595390 with the op's three values and a scale given in hundredths (100 is 1.0), in mode 0; File ... |
| `func_0066CA50` | Room script op 0x18: the same as op 0x16 (func_0066C950) in mode 1 |
| `Scr_SelectLightSetF2` | Room script op 0x20: switches the room to light set args[0] |
| `Scr_LightOnF2` | Room script op 0x23: turns on light args[0] of the room's light set |
| `Scr_LightOffF2` | Room script op 0x24: turns off light args[0] of the room's light set |
| `Scr_RestoreItemF2` | Room script op 0x30: puts the item back at item place args[0] |
| `Scr_TakeItemF2` | Room script op 0x31: takes away the item at item place args[0], as if picked up |
| `Scr_ShowItemF2` | Room script op 0x32: makes the item at item place args[0] show |
| `Script_SetItemGlint` | Room script op 0x37: turns the glint (the sparkle on an item you can pick up) of item place args[0] on or off (args[1]) |
| `Scr_GiveItemToPlayer` | Room script op 0x38: makes item args[1] (count args[2]) for player args[0] and puts it in their first empty place: ids 0x190 to 0x1A1 (400 to 417) go in the ... |
| `Scr_GiveItemToCharacter` | Room script op 0x39: as op 0x38, for every active player whose character is args[0]; each gets one |
| `Scr_GiveItemToNpc` | Room script op 0x3A: makes item args[1] (count args[2]) for NPC args[0] and puts it in the first empty of the four item places of each NPC record with that ... |
| `Script_SetRoomBit` | Room script op 0x4E: sets bit args[0] of the current area's flag word (the 12-byte rows of D_0048AFB2, by the area number at 0x3137BC) |
| `script_op_restart_kind5_zone` | Room script op 0x57: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], giving it args[1] (word 0x50), args[2] (byte 0x6C) ... |
| `Script_KillPlayer` | Room script op 0x61: kills player args[0] (kill_player_actor) |
| `Script_SetPlayerRow` | Room script op 0x68: for each player playing character args[0], sets where they go next in the scene record: room args[1], entry point args[2], not placed yet |
| `Scr_PlaySound` | Room script op 0x73: plays sound args[0] |
| `Scr_NewModelCallbackTask` | Room script op 0x93: starts a task that moves one of the room script's models along a set path (SceneCurve_StepSlotMatrix) each frame |
| `func_0066FC30` | Room script op 0xA9: starts the effect asked for earlier (Effect_SpawnFromRequest) |
| `Script_ClearGridFlag10` | Room script op 0xC6: clears flag 0x10 of the room object (a box, shelf or other movable thing) with id args[0] (0 to 15) |
| `Script_ClearGridFlag40` | Room script op 0xC9: clears flag 0x40 of the room object with id args[0] (0 to 15) |
| `script_op_condition_use_counter` | Room script op 0xE9, an if on a use counter (gSessionCounters; offline each player has their own, online all share player 0's) |
| `Scr_IfFlagPair` | Room script op 0xED, an if on two flags of the same number args[0]: a scene flag (gWorldState.flags) and the fourth flag bank's |
| `f2_func_00671430` | Room script op 0xF1: sets bit args[0] of the upper render mask (Render_SetUpperMaskBit), which picks the room parts drawn |
| `Scr_SetCounterByDifficulty` | Room script op 0xF2: sets room counter [args[0]][args[1]] (D_004776E0) to a value picked by the difficulty: args[2] under 100 picks one of 16 from the game's ... |
| `Scr_SetDoorStandPoint` | Room script op 0x106: sets where player args[0] (4 is ours) stands to go through a door, the point args[1], args[2], args[3] (game units), and the way they ... |
| `Scr_IfTimerRunning` | Room script op 0x123, an if: passes when timer args[0] runs (its bit in gTimerRunningBits) and args[1] is not 0, or does not run and args[1] is 0 |
| `Script_StartRandomContactZone` | Room script op 0x131: switches on every kind 5 zone with id args[0], starting its repeating effect when it was off, and gives it args[1], a value from args[2] ... |
| `Scr_RestartKind5ZoneFull` | Room script op 0x134: resets and switches on every kind 5 zone with id args[0], giving it args[1] (word 0x74), args[2] (word 0x70), args[3] (word 0x50) and ... |
| `Scr_IfPlayerCount` | Room script op 0x153, an if on how many players carry the mark args[0] (byte 0x1E2) |
| `Scr_IfNpcAnswer` | Room script op 0x15A, an if on the NPC record with number args[0] and kind args[1]: question args[2] 4 asks whether the NPC is switched on (bit 0 of byte 7) in ... |
| `Scr_MoveEnemy` | Room script op 0x160: moves the first active enemy whose set and number (bytes 0xBC1 and 0xBC2) are args[0] and args[1] to the point args[2], args[3], args[4] ... |
| `Script_SetBit` | Room script op 0x164: sets bit args[0] of the scene's set flags (gWorldState.setFlags) |
| `func_00673B40` | Room script op 0x166: passes args[0] to args[2] to set_first_matching_record2e |
| `func_00673B70` | Room script op 0x16A: lets enemy set args[0] go (EnemySet_SetReleased, with args[1] and args[2]) |
| `script_op_update_record_transform` | Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group number args[1] to the point args[2], ... |
| `Script_SetItemCount` | Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the item's full count |
| `Script_SetItemNoGlint` | Room script op 0x171: the other glint switch of item place args[0] (ItemPlace_SetNoGlint, with args[1]) |
| `func_00674190` | Room script op 0x177: calls func_00566D90 |
| `func_00674360` | Room script op 0x190: calls func_001B3800, which does nothing in this release |
| `func_00674380` | Room script op 0x191: calls func_001B3810, which does nothing in this release either |
| `func_006CECE0` | Runs the step function for the enemy's current step (act[1]) from its table; it runs every frame while the enemy is in that action |
| `Thanatos_Hidden` | The Thanatos (the large monster) while hidden: not drawn, cannot move (move flags 0xF) and nothing can hit it |
| `func_006CF640` | Runs the step function for the enemy's current step (act[1]) from its table; it runs every frame while the enemy is in that action |
| `func_006D2F00` | Runs the step function for the enemy's current step (act[1]) from its table; it runs every frame while the enemy is in that action |
| `Thanatos_ChooseNext` | Gets the Thanatos ready for its next action: clears three counters, picks a calm action (Thanatos_PickCalmAction), and puts back its start shadow, hit shape ... |
| `Enemy_IsRunHere` | Answers 1 when this game runs the enemy (online, one player's game runs each room's enemies), else 0 |
| `func_006C4DA0` | Answers 1 when bit 0x40 of the enemy's hit flags is set, else 0 |
| `func_006D6AD0` | Runs the step function for the enemy's current step (act[1]) from its table; it runs every frame while the enemy is in that action |
| `func_006D6CB0` | Does nothing |
| `func_006D6CC0` | Does nothing |
| `Enemy60_UnusedStepRead` | Reads unknown enemy type 60's step when it has a target, and does nothing with it |
| `Enemy60_SetStepTimers` | Clears unknown enemy type 60's two timers; in step 0 of action 1 it sets how long it waits: its delay byte (0xBC4) times 10 frames, or 240 divided by the frame ... |
| `func_006DA2B0` | Runs the step function for the enemy's current step (act[1]) from its table; it runs every frame while the enemy is in that action |
| `func_006DE5A0` | Answers 1 when this game runs the enemy, as Enemy_IsRunHere does, else 0 |
| `func_006DEF60` | Answers 0 |
| `Scr_GiveCindyExtraItems` | Script op: gives the character who plays Cindy (character 7) as many of item args[0] (300 to 302) as args[1], up to three in all, if she carries item 0x19D. ... |

Drafts that do not match the game yet: `Script_RemoveNpc`.

### [scripts_2.c](scripts_2.c)

| Function | What it does |
|---|---|
| `Script_ClaimRequestOrRelease` | Room script op 0x46: asks for or gives back timed claim args[0] (a numbered place one player at a time may hold for a while; Claim_RequestOrRelease, args[1] ... |
| `script_op_condition_predicate_nonzero` | Room script op 0x47, an if: passes when we hold timed claim args[0] and args[1] is not 0, or do not and args[1] is 0 |
| `script_op_condition_predicate_equals_one` | Room script op 0x48, an if: passes when timed claim args[0] is held by someone else (state 1) and args[1] is not 0, or is not and args[1] is 0 |
| `script_op_set_type_one_packed_parameter` | Room script op 0x4B: on every kind 1 zone (an invisible area of the room) with id args[0], sets its mark (byte 0x88) and stores args[1] times 4096 plus args[2] ... |
| `Script_IfGlobalMaskBit` | Room script op 0x4D, an if: passes when map floor args[0] has been shown (its bit in gWorldState.shownMapLevels) and args[1] is not 0, or has not and args[1] ... |
| `Script_SetDoorValue` | Room script op 0x50: sets word 0x6C of every door zone (kind 0) with id args[0] to args[1], clearing its byte 0x72, and of every kind 2 zone with that id whose ... |
| `Script_SetZone1Value` | Room script op 0x51: sets word 0x86 of every kind 1 zone with id args[0] to args[1] |
| `Script_EnableZonesGroupA` | Room script op 0x52: switches on every kind 3 zone with id args[0] and second id 0 or 2 (those with 2 also get args[1] at 0x58), and every kind 4 zone with ... |
| `Script_DisableZonesGroupA` | Room script op 0x53: switches off the same zones op 0x52 switches on |
| `Script_SetDoorValueAndByte` | Room script op 0x54: sets word 0x6C of every door zone (kind 0) with id args[0] to args[1] and byte 0x72 to args[2] |
| `script_op_enable_type_three_four_odd` | Room script op 0x58: switches on every kind 3 zone with id args[0] and second id 1 or 3 (those with 3 also get args[1] at 0x58), and every kind 4 zone with ... |
| `script_op_disable_type_three_four_odd` | Room script op 0x59: switches off the same zones op 0x58 switches on |
| `Script_EnableZone1` | Room script op 0x5B: switches on every kind 1 zone with id args[0] |
| `Script_DisableZone1` | Room script op 0x5C: switches off every kind 1 zone with id args[0] |
| `func_0065CE50` | Room script op 0x5D: switches on every door zone (kinds 0 and 2) with id args[0] |
| `func_0065CED0` | Room script op 0x5E: switches off every door zone (kinds 0 and 2) with id args[0] |
| `script_op_select_paired_control_action` | Room script op 0x63: with args[0] not 0 closes the control gate (set_control_gate_4bae8d); with 0 clears the gates and loads the screen again ... |
| `script_op_store_global_byte_4b9d17` | Room script op 0x65: stores args[0] in the byte at 0x48AEA7 |
| `script_op_call_1ae190_zero` | Room script op 0x71: stops the music (stream channel 0) |
| `Script_EnableZone9` | Room script op 0x72: switches on every kind 9 zone with id args[0] and sets its second id to args[1] |
| `Script_PlaySoundAtPosition` | Room script op 0x74: starts a task that plays sound args[0] from the point args[1], args[2], args[3] (game units; Sound_StepPositional) |
| `script_op_set_record32_flag1` | Room script op 0x7E: sets flag 1 of sound source args[0] (one of 32, D_003941A0) when it is in use |
| `script_op_clear_record32_flag1` | Room script op 0x7F: clears flag 1 of sound source args[0] when it is in use |
| `Script_PlaceNpc` | Room script op 0x80: places the NPC of model args[0] (200 and up: one of the room's own) at 0, 0, 0 |
| `script_op_object_release_and_notify` | Room script op 0x81: takes the NPC of model args[0] (200 and up: one of the room's own) out of the room and removes it from the room's list of actors |
| `script_op_remove_object_pairs_all_rows` | Room script op 0x86: takes NPC model args[0] out of every room's list of four NPC places (D_0048A010; 0xFFFF is empty) |
| `script_op_remove_object_pairs_row` | Room script op 0x87: takes NPC model args[1] out of room args[0]'s list of four NPC places |
| `Script_StartColorFade` | Room script op 0x90: starts a colour fade of the screen (Task_StepColorFade) with args[0] |
| `script_op_store_global_word_49f784` | Room script op 0x91: stores args[0] in the word at 0x470924 |
| `script_op_create_linked_task_type_five` | Room script op 0x94: starts a task (type 5) running the scenario's function number args[0], with args[1] and args[2] |
| `Script_SetGlobalMaskBit` | Room script op 0xA0: sets bit args[0] of the scene's script mask (gWorldState.scriptGlobalMask) |
| `Script_ClearGlobalMaskBit` | Room script op 0xA1: clears bit args[0] of the scene's script mask |
| `script_op_clear_global_mask_all` | Room script op 0xA3: clears every bit of the scene's script mask |
| `script_op_clear_extended_flag_bit` | Room script op 0xA5: clears bit args[0] of the extended flags (gExtendedFlags) |
| `script_op_set_scaled_parameters` | Room script op 0xA8: with args[0] 1, switches on the scene's tint (effect flag 1), sets its four values from args[1] to args[4] given in thousandths (1000 is ... |
| `script_op_store_session_counter` | Room script op 0xE8: sets use counter args[0] to args[1]; offline each player has their own, online all share player 0's |
| `Script_SetDoorValueBySub` | Room script op 0xF3: sets word 0x66 of the door zone with id args[0] to args[1]; a kind 2 door has two zones and both get it |
| `Script_EnableZoneD` | Room script op 0xF6: switches on every kind 13 zone whose second id is args[0] and sets its word 0x62 to args[1] |
| `Script_EnableZoneByIds` | Room script op 0x101: switches on every zone with id args[0] and second id args[1] |
| `Script_SetSharedControlByte` | Room script op 0x102: stores args[0] in place args[0] of the shared control bytes |
| `Script_SetZone4Value` | Room script op 0x107: sets word 0x68 of every kind 4 zone whose second id is args[0] to args[1] |
| `script_op_set_global_byte_4bae89_bit1` | Room script op 0x10A: sets bit 0 of the byte at 0x48C019 |
| `Script_ShowTimedText` | Room script op 0x132: shows text message args[0] on screen for 60 frames (2 seconds) |
| `script_op_store_banked_halfword_4ba420` | Room script op 0x140: sets place args[1] of area list args[0] (gWorldState.area) to args[2] |
| `Scr_ReleaseEnemyGroup` | Room script op 0x165: brings enemy group args[0] back (its gone bit in gWorldState.setFlags cleared) and takes that group's always-present enemies out of the ... |
| `Script_PutBackItem` | Room script op 0x174: puts the item back at item place args[0] (ItemPlace_PutBack, with args[1]) |
| `Script_SetRoomVariantAndRefresh` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] and runs func_00825E30(2) |
| `func_006D0360` | Sends the actor's one-time event for the scenario and runs the handler for its current substate |
| `Enemy_StepTurnToPoint` | Turns the actor toward the point at 0xC44 (motion 7 or 8, whichever way is shorter) until it sees it, then goes back to action 1 with motion 3 |
| `Enemy_RunActionWithTimer` | Runs the handler for the actor's current substate and counts down the timer at 0xD56; byte 0x32 stays 0xFF until it runs out |
| `Enemy_IsTargetClose` | Tells whether the target is close enough: within 200 units when its condition is 2 or 3 or the actor's byte 0xD6B is set, otherwise within 150 |
| `Enemy_StartRandomAttack` | Picks a random value for a session variable and puts the actor in action 2, substate 3 |
| `Enemy_ClassifyMotion` | Returns 2 while the actor plays the second of two motions between frames 110 and 240, 1 in the rest of it or in the first motion, else 0 |
| `MotionActor_PlayFrameSounds` | Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed frames pass |
| `ScriptOp_DrawTickTimer` | Room script op 0x133: draws the on-screen countdown as MM:SS:CC (minutes, seconds, hundredths) from timer args[2] (gScriptOptions, counted at 30 a second), ... |

### [scripts_6.c](scripts_6.c)

| Function | What it does |
|---|---|
| `script_op_condition_flag_bank` | A room script if: tests flag args[1] of flag bank args[0] (0 to 2, gWorldState.flagBanks) |
| `Enemy_StepToWaypoint` | Puts the room script's Thanatos on the next place of its route: step 0 is its target's place; steps 1 to 16 take the waypoints listed in D_00709290 in turn, ... |
| `func_006D3320` | Action 3 of Thanatos's scripted actions (the room script's Thanatos, Thanatos_UpdateScripted): marks the enemy's set (bit 0x10 of gEnemySets[].dead), notes its ... |
| `Enemy_StepHitReaction` | Each sub-step of jtbl_00709270 (Thanatos's scripted actions (the room script's Thanatos, Thanatos_UpdateScripted)): reacts to a hit with the motion for where ... |
| `Enemy_StartMotionsFromTable` | Starts motion row motion of D_00709500 on every animation layer of the enemy that has no bank of its own playing, from frame start, blended in over blend frames |

### [scripts_10.c](scripts_10.c)

| Function | What it does |
|---|---|
| `Enemy_StartMotionForSet` | Starts motion motion on enemy t from frame start, blending in over blend, with each animation layer's motion bank taken from variation set set (D_007092A0[set]) |

### [scripts_11_f1.c](scripts_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Equal` | Answers 1 when a equals b |
| `script_op_queue_actor_control` | Room script op 0x69: sends player args[0] (4 is ours) on |
| `script_op_queue_actor_control_with_mode` | Room script op 0x6C: sends player args[0] (4 is ours) on |
| `script_op_create_actor_callback_task` | Room script op 0x92: starts a task that turns one of the room's models each frame (SlotTask_TurnSlotMatrix): model args[0] through the room script's 32-entry ... |
| `script_op_set_extended_flag_bit` | Room script op 0xA4: sets bit args[0] of the extended flags (gExtendedFlags) |
| `script_op_clear_actor_mapping_flag80` | Room script op 0xB0: shows the room part (a piece of the room's scenery) that the room script's 32-entry table gives for args[0] (clears its hide bit 0x80) |
| `script_op_clear_alternate_actor_mapping` | Room script op 0xB2: shows the room part the 16-entry table gives for args[0] (Room_ModelOfTableEntry) |
| `script_op_set_alternate_actor_mapping` | Room script op 0xB3: hides the room part the 16-entry table gives for args[0] |
| `script_op_adjust_actor_matrix` | Room script op 0xB4: turns room model args[0] by entry args[1] of D_006E3530 (three angles) and moves it by the entry's offset (game units), turned the way the ... |
| `script_op_set_grid_object_pos` | Room script op 0xC4: moves room object args[0] (0 to 31; a thing you can push or stand on) to grid cell args[1], args[2] and updates its place on the room's ... |
| `script_op_if_counter_unsigned_compare` | Room script op 0x113, an if: compares script counter args[0] (0 to 3) with args[1] |
| `script_op_disarm_type33_records` | Room script op 0x161: takes away the set-up enemies of type 0x33 that belong to owner args[0]: no health left and not set up, both in the enemy set records and ... |
| `script_op_arm_type35_records` | Room script op 0x163: gives health args[2] and the values args[3], args[1] to every enemy of type 0x35 that belongs to owner args[0] and is not set up yet: ... |
| `Scr_SetPlayerStatusBit` | Room script op: for player args[0] (0 to 2) when in use, sets byte 0x32 and status bit 0x400000 |
| `func_006D0C00` | Enemy step: plays motion 0xA (the turn-around animation); when it ends it waits 2 sixtieths of a second, then turns the enemy half a turn and puts it in action ... |
| `func_006D11C0` | Plays the actor's current motion, then waits out its timer and the end of the animation before handing over |
| `func_006D2B30` | The step the enemy's attack motion 0xC8 gives this frame: 0 within 300 of its target; else 1 unless motion 0xC8 plays, else 0x2A, 0x18, 0x1A, 0x28 or 0x18 on ... |
| `func_006D34D0` | In an online session, sends the actor's current action record |
| `func_006D3510` | Plays the strike motion of a hit actor (turning it around when the blow lands past frame 40), then the follow-up motion, counts down 90 frames and sets event ... |
| `func_006D3800` | Between frames 240 and 770 of the motion D_0070950A[0], turns the enemy a quarter turn and clears the turn of its model's bone 1 (the body of ... |

### [scripts_11_f2.c](scripts_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_LoopBackF2` | Room script op 0x02: jumps back to the loop start op 0x01 marked, as File 1's Scr_LoopBack does |
| `Scr_LoopBackAndYieldF2` | Room script op 0x0A: the same body as Scr_LoopBackF2; the interpreter stops this script for the frame after op 0x0A. Returns 1 |
| `Scr_PlaceItemAgainF2` | Room script op 0x33: places the item at item place args[0] again; lying in this room, it gets its pick-up area back (ItemSlot_PlaceAgain), as File 1's ... |
| `Scr_NpcHoldItem` | Room script op 0x3D: each NPC with number args[0] and kind args[2] takes in hand the item with id args[1] when it carries it |
| `Script_SetFlag` | Room script op 0x44: sets flag args[0] of the flag bank (FlagBank_Set) |
| `Scr_ShowMapLevel` | Room script op 0x4C: shows floor args[0] of the map (Map_ShowLevel) |
| `Scr_SetRoomVariant` | Room script op 0x5A: sets room args[0]'s variant (which version of the room loads) to args[1] |
| `Script_SendOutLocalPlayer` | Room script op 0x60: unless our character is out of the game, marks them gone (D_0048BF89, D_00389696) and has them leave the room for a while ... |
| `Script_SetAllPlayersForm` | Room script op 0x64: sets every player's form byte (0x54D) to args[0] |
| `func_0066E730` | Room script op 0x67: sets the first byte of row args[0] of the three-byte table at 0x4900F0 to 0xFF, unless it is 0 |
| `func_0066E940` | Room script op 0x6A: marks each player's place in the scene used (0xFF) when it is not 0 |
| `Scr_FadeOutStream` | Room script op 0x75: fades the music (stream channel 0) out to silence over args[0] frames |
| `Scr_FadeInStream` | Room script op 0x76: fades the music (stream channel 0) up to full (0x7F) over args[0] frames |
| `func_0066EF40` | Room script op 0x8D: runs Npc_PlaceModelVariant on NPC args[0] (200 and up: one of the room's own) with args[1] |
| `func_0066F2A0` | Room script op 0x83: sets byte args[0] of the table after the room variants (D_490190) to args[1] |
| `Scr_StartEffect` | Room script op 0xA6: starts scene effect set args[0] (Room_StartEffectSet knows two) |
| `Scr_EndEffects` | Room script op 0xA7: ends the effects that carry flag 0x20000 |
| `func_0066FC50` | Room script op 0xB0: shows the room part (a piece of the room's scenery) that the room script's 32-entry table gives for args[0] (clears its hide bit 0x80) |
| `func_0066FC90` | Room script op 0xB1: hides that room part (sets bit 0x80), as File 1's Scr_HideRoomPart |
| `func_0066FCD0` | Room script op 0xB2: shows the room part the 16-entry table gives for args[0] |
| `func_0066FD10` | Room script op 0xB3: hides the room part the 16-entry table gives for args[0] |
| `Scr_EnableGridPart` | Room script op 0xC0: switches on room object args[0] (a thing you can push or stand on) and rebuilds the room's collision |
| `Scr_DisableGridPart` | Room script op 0xC1: switches off room object args[0] |
| `Scr_FlagIfCharacterIn` | Room script op 0xEB: sets our event flag args[2] when some player's hitter record (Char_Get kind 2) has kind args[0] and id args[1] |
| `func_00671410` | Room script op 0xF0: clears bit args[0] of the upper render mask, which picks the room parts drawn |
| `func_00671690` | Room script op 0xF7: stores args[0] in the halfword at 0x475078 |
| `Scr_SetDoorZone` | Room script op 0xF8: on the door zone with id args[0], when it is kind 0, sets word 0x66 to args[1] and byte 0x72 to args[2] |
| `Scr_MakeCharacterReact` | Room script op 0x100: our character reacts with reaction args[0] (pending byte 0xAD4, reaction 0xAD5; 0xAD6 set to 0xFFFF) |
| `func_00671810` | Room script op 0x103: sets byte 0x549 of player args[0] to args[1] |
| `Scr_CloseMenus` | Room script op 0x108: gives our character flag 0x400, stops the map and the status screen opening (gGame byte 0xB9 bits 1 and 2) and closes the status screen |
| `Script_SetPlayerFlag80000` | Room script op 0x10B: gives player args[0] (4 is ours) flag 0x80000 |
| `Scr_ClearFacts` | Room script op 0x117: clears the four counted item uses (gWorldState.countedItemUses) |
| `Scr_SetLastPickedItem` | Room script op 0x118: sets the item whose uses are counted (gWorldState.countedItem) to args[0] |
| `Script_EnterAlwaysTrueIf` | Room script op 0x158: an if that always passes; it only counts one more if level |
| `script_op_arm_type35_records` | Room script op 0x163: gives health args[2] and the values args[3], args[1] to every enemy of type 0x35 that belongs to owner args[0] and is not set up yet: ... |
| `Scr_FlagIfHoldingItem` | Room script op 0x172: sets scene flag args[1] when our character carries item args[0], and clears it when not |
| `Thanatos_StepTurnAround` | Thanatos step: plays motion 7 (the turn-around animation); when it ends it waits 2 sixtieths of a second, then turns the enemy half a turn and puts it in ... |
| `Thanatos_StartGoHome` | Starts action 7 and picks its step from a per-slot table for rooms 4, 0x50 and 0x56, then puts the actor back at its home position and heading |
| `Actor_IsAtSavedPoint` | Answers 1 when the enemy stands on its saved point (0xD2C is the same as 0xC60), else 0 |
| `func_006D0950` | Answers 1 when the enemy's stand point (0xABC) is the same as its route point (0xC60), else 0 |
| `Thanatos_RunAction` | Runs the handler for the enemy's current substate, then sets player flag 0x50 outside scenes 0x15 to 0x17 |
| `Thanatos_SetTurnToPoint` | Sets how the Thanatos turns to face a point: the turn step (frames times the frame step, in angle units: 0x10000 is a full turn here) and how many frames the ... |
| `func_006D2460` | Whether the Thanatos should let go of its target (gThanatosTarget): a player or NPC that is out of the game, has bit 0x400 or 8 of 0xBB8, or is in motion kind ... |
| `Thanatos_CanKeepTarget` | 1 while the Thanatos's target (gThanatosTarget) is a player or NPC who is in the game, without bit 0x400 or 8 of 0xBB8 and not in motion kind 0xA; with any ... |
| `func_006C21E0` | The frames of motion 0xC8 that start something: returns 0x2A, 0x18, 0x1A or 0x28 on them and 0 on the others; 1 during another motion, 0 while the target is ... |
| `filter_kind_by_distance` | Returns the requested kind while the target is within that kind's range, else 0; while its score (0xC00) is below 250 the range does not matter |
| `Thanatos_RunSpottedAction` | Runs the handler for the enemy's current substate with its target in gThanatosTarget (Thanatos_ChooseNext without one), then sets player flag 0x50 outside ... |
| `Thanatos_RunUntouchableAction` | Sets the actor's flags (unk54A to 0xF, 0x201 in unkC94) and its byte 0x32 to 0xFF, then runs the handler for its current substate |
| `func_006D4680` | Sets flag 1 on the actor and runs the handler for its current substate |
| `func_006D47F0` | While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of model bone 1 |
| `func_006D4F90` | Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the player's number or -1 |
| `Enemy_IsTargetBlocked` | Tells whether the line from the actor to the one in gThanatosTarget is blocked on grid 0 |
| `Enemy_IsInBusyAction` | Tells whether the actor's saved action (0xCDA) is 1, 5 or 6; the two branches on its definition test the same |
| `Thanatos_PlayMotionEvents` | Thanatos's animation events (type 43): the sounds and attacks tied to frames of each animation |
| `func_006D8C10` | Room script op 0xF8's twin, the same body as Scr_SetDoorZone: on the door zone with id args[0], when it is kind 0, sets word 0x66 to args[1] and byte 0x72 to ... |
| `func_006D97F0` | Room script op: sets the partner mode byte (0x10D0) of every computer-controlled partner to args[0] when that is 1 or 2, else to 0 |
| `Script_SetPlayerStatusFlag` | Room script op: for player args[0] (0 to 2) when in use, sets byte 0x32 and status bit 0x10000000 |
| `Enemy_StepTurnAround` | Enemy step: plays motion 0xA (the turn-around animation); when it ends it waits 2 sixtieths of a second, then turns the enemy half a turn and puts it in action ... |
| `func_006D2B30` | The step the enemy's attack motion 0xC8 gives this frame: 0 within 300 of its target; else 1 unless motion 0xC8 plays, else 0x2A, 0x18, 0x1A, 0x28 or 0x18 on ... |
| `func_006DDD20` | While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of model bone 1 |
| `func_006DE4B0` | Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the player's number or -1 |
| `Char_ResetToStart` | Puts the actor in action 1, step 0xE1, saves its start position and sends its state to the other players |

### [scripts_12_f1.c](scripts_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_restart_kind5_zone` | Room script op 0x57: resets and switches on every kind 5 zone (a spot the player can check) with id args[0], giving it args[1] (word 0x50), args[2] (byte 0x58) ... |
| `script_op_publish_terminal_actor` | Room script op 0x60: unless our character is out of the game, marks them gone (D_0048BF89, D_00389696) and has them leave the room for a while ... |
| `script_op_set_all_actor_byte54d` | Room script op 0x64: sets every player's form byte (0x54D) to args[0] |
| `Scr_NewModelCallbackTask` | Room script op 0x93: starts a task that moves one of the room script's models along a set path (SceneCurve_StepSlotMatrix) each frame |
| `script_op_if_mapped_item_present` | Room script op 0xC3, an if on room object args[0] (looked up in D_003967B3): with args[1] not 0 it passes when the object exists; with 0 it passes when it does ... |
| `script_op_condition_use_counter` | Room script op 0xE9, an if on a use counter (gSessionCounters; offline each player has their own, online all share player 0's) |
| `Scr_IfFlagPair` | Room script op 0xED, an if on two flags of the same number args[0]: a scene flag (gWorldState.flags) and the fourth flag bank's |
| `Scr_RestartKind5ZoneFull` | Room script op 0x134: resets and switches on every kind 5 zone with id args[0], giving it args[1] (word 0x74), args[2] (word 0x70), args[3] (word 0x50) and ... |
| `script_op_if_any_player_out_of_game` | Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game; with 0 it passes when at least one is |
| `Scr_IfPlayerCountInRoom` | Room script op 0x153, an if on how many players are in room args[0] |
| `script_op_update_record_transform` | Room script op 0x168: moves the first enemy set (a group of enemies placed together) whose flag is args[0] and group number args[1] to the point args[2], ... |
| `script_op_set_item_count_capped` | Room script op 0x170: sets how many are left of the carried item args[0] (such as bullets) to args[1], at most the item's full count |
| `Scr_SetFlagIfHasItem` | Room script op 0x172: sets scene flag args[1] when our character carries item args[0], and clears it when not |
| `func_006D1360` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the animation and the view check, then hands over to ... |
| `func_006D0150` | Sets up an enemy of the kind Enemy_RecoverFromHit finishes: targets the first player in play (D_0023C028), builds its matrix, shows it, starts motion 0, sets ... |

### [scripts_12_f2.c](scripts_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfCoinToss` | Room script op 0x05, an if on a coin toss (random stream args[0]): passes on heads (1) when args[1] is not 0, on tails when args[1] is 0 |
| `Scr_IfRandomFlag` | Room script op 0x49, an if on a flag of the flag bank picked at random: args[0]'s low byte plus a random part kept under the mask in its top byte |
| `Scr_IfRoomPart` | Room script op 0xC2, an if: passes when room object args[0] (looked up in D_397B20) exists, is in state args[1] (byte 2) and is not moving (flag 2) |
| `Script_IfGridPresent` | Room script op 0xC3, an if on room object args[0]: with args[1] not 0 it passes when the object exists; with 0 it passes when it does not exist or is moving ... |
| `Scr_IfKindInGame` | Room script op 0xEA, an if: passes when some player plays character args[0] and args[1] is 1, or none does and args[1] is 0 |
| `func_00671D60` | Room script op 0x109: our character reacts with reaction args[0] and value args[1] (bytes 0xAD4 to 0xAD7) |
| `Scr_IfAllPlayersIn` | Room script op 0x152, an if: with args[0] not 0 it passes when no player is out of the game; with 0 it passes when at least one is |
| `Scr_IfOurKind` | Room script op 0x155, an if: passes when our character is character args[0] and args[1] is not 0, or is not and args[1] is 0 |
| `Script_IfPlayerStatus20` | Room script op 0x159, an if: passes when our character has status bit 0x20 and args[0] is not 0, or has not and args[0] is 0 |
| `Scr_IfItemInRoom` | Room script op 0x178, an if: passes when at least one item with id args[1] lies in room args[0] and args[2] is not 0, or none does and args[2] is 0 |
| `Script_RemoveItemFromPlayer` | Room script op 0x179: takes item args[1] from player args[0] (4 is ours), as if used up |
| `Thanatos_StepMain` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickSpottedAction; otherwise runs the handler for its substate ... |
| `func_006D35A0` | Moves the actor's record along its route to the next point and updates its position |
| `Thanatos_PlaceAtRoomEntry` | Puts the actor at the fixed position and heading of rooms 0x51, 0x53, 0x56 and 0x5B (two of them by an event flag) and returns 0 or 1; any other room ... |
| `Thanatos_WaitThenChooseNext` | Waits 180 frames (scaled by the frame rate), then sets the actor up again; outside scenes 0x15 to 0x17 it keeps player flag 0x50 set |
| `Enemy_CheckNearSavedPoint` | When Enemy_IsInBusyAction allows it, measures the way from the actor to the saved position (0xCBC) and the turn to the saved heading |
| `Script_SetPlayerFlag1050` | Script op: for each computer-controlled partner sets the word at 0x1050 to 1 when args[0] is 1, else to 0 |
| `Scr_RemovePartner` | Script command: takes partner args[0] out of the game, leaving behind what it holds; nothing for a person's character |
| `Enemy_StepWaitThenAct` | Waits out the actor's timer in its current motion, then runs Enemy_RecoverFromHit |
| `func_006DB4C0` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickActionFromTable; otherwise sets bit 0 of the byte at 0x115 ... |
| `func_006D1360` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the motion now playing and act[1], waits for the animation and the view check, then hands ... |
| `func_006DCF50` | Starts motion 5 on the actor and ticks it until its animation ends, then runs the next step |
| `func_006DDFB0` | Picks a new four-step action for the actor from the table row the dice choose and arms its wait, unless the actor's state check refuses |
| `func_006D4380` | Sends an enemy whose room another machine owns to action 5 with a random wait; returns 1 when it did |
| `MotionActor_PlayFrameSounds` | The animation events of Thanatos variants other than 0 (type 43; Thanatos_PlayMotionEvents hands them here): the sounds and attacks tied to frames of each ... |
| `CodeMenu_BuildEntries` | Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit |
| `EffectJob_SpawnAtPosition` | Starts effect 3 at the position chosen by the job's first value, then ends the job |

### [scripts_14_f2.c](scripts_14_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_NextRoutine` | Room script op 0x07: ends this routine (one of the script's numbered parts) and jumps to the start of the next |
| `Script_TakeItem` | Room script op 0x35: takes item args[0] from whoever holds it (Item_TakeFromHolder) |
| `Scr_MessageF2` | Room script op 0x62: shows a message (args[0] to args[4]: which text and how) |
| `func_0066FFF0` | Room script op 0xB8, an if: passes when bit args[1] of room args[0]'s flag word (column 0 of gRoomState) is set and args[2] is not 0, or clear and args[2] is 0 |
| `Script_SetGridFlag10` | Room script op 0xC5: sets flag 0x10 of the room object (a thing you can push or stand on) with id args[0] (0 to 15) |
| `Script_SetGridFlag20` | Room script op 0xC7: sets flag 0x20 of the room object (a thing you can push or stand on) with id args[0] (0 to 15) |
| `Script_SetGridFlag40` | Room script op 0xC8: sets flag 0x40 of the room object (a thing you can push or stand on) with id args[0] (0 to 15) |
| `Scr_ArmZoneRandom` | Room script op 0x135: switches on the kind 5 zone (a spot the player can check) with id args[0], giving it the one of args[1] to args[4] picked by the ... |
| `script_op_warp_partner_to_room` | Room script op 0x1A2: moves computer-controlled partner args[0] to room args[1], entry point args[2], starts it afresh standing still, and sets it walking the ... |
| `script_op_set_partner_action` | Room script op 0x1A3: gives computer-controlled partner args[0] reaction args[1] and heading args[2] (0x1000 is a full turn), starting it afresh |
| `script_op_give_slot_partner_item` | Room script op: makes item args.item for the computer-controlled partner in player place args.player and hands it over with count args.count (func_7E9040) |
| `script_op_give_partner_item` | Room script op: as script_op_give_slot_partner_item, for the first active partner playing character args[0] (0 to 7); item args[1], count args[3] |

### [scripts_16_f2.c](scripts_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Equal` | Answers 1 when a equals b |
| `Raised` | Answers height plus rise |
| `func_0066D4F0` | Room script op 0x3E: finds the zone (kind 0x80) of the item lying in the room with key args[0] and sets its mode to 1 with args[1], args[2] and args[3] |
| `func_0066D590` | Room script op 0x3F: as op 0x3E, with mode 2 |
| `Scr_BookStartPoint` | Room script op 0x69: sends player args[0] (4 is ours) on |
| `Scr_BookStartPointAndReact` | Room script op 0x6C: sends player args[0] (4 is ours) on |
| `script_op_adjust_actor_matrix` | Room script op 0xB4: turns room model args[0] by entry args[1] of D_006E3530 (three angles) and moves it by the entry's offset (game units), turned the way the ... |
| `script_op_set_grid_object_pos` | Room script op 0xC4: moves room object args[0] (0 to 15; a thing you can push or stand on) to grid cell args[1], args[2] and updates its place on the room's ... |
| `script_op_if_counter_unsigned_compare` | Room script op 0x113, an if: compares script counter args[0] (0 to 7) with args[1] |
| `Task_StepModelRiseA` | A room model task (started by the room script): binds model slot t->slot to its own pose, plays sound 1, and lifts the model by the heights keyed in D_0024A3A4 ... |
| `Task_StepModelRiseB` | A room model task (started by the room script): binds model slot t->slot to its own pose, plays sound 4, and lifts the model by the heights keyed in D_0024A3AC ... |
| `Task_StepModelRiseC` | A room model task (started by the room script): binds model slot t->slot to its own pose, plays sound 1, and lifts the model by the heights keyed in D_0024A3B8 ... |

### [scripts_18_f2.c](scripts_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Gives back v unchanged |
| `func_006D4B20` | Asks whether this machine runs the enemy (Enemy_IsRunHere) |
| `Enemy_StepReturnToPost` | Slides an enemy back to its saved place over 20 frames (two thirds of a second): it moves and turns a twentieth of the way each frame while one of two walk ... |
| `func_006D9760` | A room script instruction in File 2's per-player table (row 0x1A7, used in single play): when the player named by args[0] is in use and its byte 0xBB4 is set, ... |
| `func_006DC4F0` | An enemy step (row 6 of D_0074DA60) run every frame: it notes the enemy's target in D_24B298 and the target's position in unkC60, then runs the enemy's ... |
| `Job_StartRoomModelLift` | A room job (row 23 of D_0074DE40) that lifts one of the room's models: it starts the lift task (Task_LiftRoomModelWithSound) with the room's sound bank, and ... |

### [scripts_20_f2.c](scripts_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_ClearPlayerTally` | Room script op 0x115: sets the four players' points (gWorldState.points) to 0 |
| `Script_SumPlayerTally` | Room script op 0x116: adds up the four players' points (gWorldState.points) into script counter args[0] |

Drafts that do not match the game yet: `task_slide_door_slot_along_z`.

### [scripts_22_f2.c](scripts_22_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_SetMotion` | Starts motion motion on Thanatos (the big boss) from frame start, blending in over blend, with each layer's motion bank from set set (D_0074C908) |

### [scripts_drafts_f2.c](scripts_drafts_f2.c)

**File 2 only.**

### [scripts_enemy_motion_change.c](scripts_enemy_motion_change.c)

| Function | What it does |
|---|---|
| `Enemy_RecoverFromHit` | Gets an enemy back on its feet after a hit: clears its hit state and sets its posture upright (D_006F4D2C) |
| `func_006D4380` | Asks whether this machine runs the enemy (Enemy_IsRunByThisMachine) |
| `func_006D4040` | Whether player p is hidden from enemy t (Enemy_IsPlayerHidden) |
| `Thanatos_TakeHitB` | Takes a hit on Thanatos in its second update (Thanatos_UpdateScripted; Thanatos_TakeHit is the first one's): notes the attacker and from which eighth around it ... |

### [scripts_flag_bank_conditions.c](scripts_flag_bank_conditions.c)

| Function | What it does |
|---|---|
| `Script_IfFlagMain` | Script "if": goes on only when flag n of the world's flags is as asked |
| `script_op_condition_byte_index_flag_bank` | Script "if": the same test as Script_IfFlagMain above, on flag bank 3, and with the flag's number cut to one byte (0 to 255) |
| `Script_ClearRowBit` | Script command: switches off one bit of a room's sixth number in the world state |
| `Script_ArmZones` | Room script command: arms trigger zones (the spots on the floor that set something off when a character steps on them) |
| `Script_DisarmZones` | Script command: disarms trigger zones |
| `script_op_add_counter_four` | Script command: adds a number to one of the script's counters |
| `script_op_subtract_counter_four` | Script command: takes a number away from one of the script's counters |
| `script_op_set_zone_value` | Script command: gives a value to the kind-0 trigger zones with one id |
| `script_op_disarm_switch_zones_b` | Script command (number 0x59): disarms two sorts of switch zone with one id: kind-3 zones of sub-kind 1 or 3, and kind-4 zones whose number 0x64 bytes in is 1 |
| `script_op_arm_zones_1` | Script command: arms the kind-1 trigger zones with one id, and the stored switches that match |
| `script_op_disarm_zones_1` | Script command: disarms the kind-1 trigger zones with one id, and the stored switches that match |
| `script_op_arm_zones_0_2` | Script command: arms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match |
| `script_op_disarm_zones_0_2` | Script command: disarms the kind-0 and kind-2 trigger zones with one id, and the stored switches that match |

### [scripts_give_partner_item_f1.c](scripts_give_partner_item_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_give_slot_partner_item` | Room script op: gives a new item (id, its setting, count) to the computer-controlled partner in player place args->player |
| `script_op_give_partner_item` | Room script op: gives a new item (id args[2], its setting args[4], count args[6]) to the computer-controlled partner whose character is args[0] |

### [scripts_queue_requests_f1.c](scripts_queue_requests_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_queue_selected_actor_request` | Room script op: asks your own player to act out request args[0] (with no extra value, 0xFFFF) |
| `script_op_queue_selected_actor_parameter` | Room script op: asks your own player to act out request args[0], with the extra value args[1] |

### [scripts_room_script_load.c](scripts_room_script_load.c)

| Function | What it does |
|---|---|
| `Script_LoadRoomScript` | Gets a newly loaded room script ready to run: resets the threads' waits, queues and delayed flags, turns the header's 32 offsets (and those of its tables 0x10 ... |
| `Script_ResetRunner` | Sets up a room that has no script: threads 0 and 4 run the empty script, and the waits, queues and delayed flags are reset |
| `Script_LoadSceneTables` | Copies the lists that the script header's entries 8 to 11 and 14 to 15 point at into the world state's area, type and model tables, which the room's enemy sets ... |
| `Script_RunThread` | Runs script thread t for this frame: each instruction's handler (gScriptOpHandlers) runs, and the thread steps on until an instruction yields (loop back, or ... |
| `Script_RunRoomStart` | Runs routine 0 of the room script (its start-up) on thread 0 |
| `Script_RunRoomRoutine1` | Runs routine 1 of the room script on thread 0, once, when the scenario's files have loaded (Scenario_LoadAllResources) |
| `Script_UpdateDelayedFlags` | Every frame: counts down the script's eight delayed flags (in frames, 30 a second) and sets each when its time is up: bit 15 picks a player flag (player 0), ... |
| `Script_Update` | Every frame of play (Game_UpdateFrame): the delayed flags, thread 0, the room's texture animations, thread 1, then the kind-11 zones |
| `Script_SkipInstructions` | Answers the place n instructions after pc |
| `Script_IsIfInstruction` | Answers 1 when instruction insn opens an if-block (its opcode is in gScriptIfOpcodes, a list that ends with -1) |
| `Script_SkipFalseIf` | When an if-instruction is false: skips forward to its matching else (0xE4; what follows it runs) or endif (0xE5), counting the ifs inside it, and stops at a ... |
| `Script_SkipElse` | At an else that is reached from a true if: skips forward to the matching endif (Scr_Else calls it) |
| `Script_StartIdleThreads` | Starts threads 1 to 3 on the built-in idle script and thread 5 on the empty one when a room reloads (Room_ReloadResources) |
| `Script_Load` | Copies the room script (size bytes) into the script buffer at 0x8000 and turns its 16 routine offsets into addresses; online it also starts threads 1 and 5 on ... |
| `Scr_StepNodeAnglePair` | Every frame: steps a character's two scripted bone turns (at 0xCD8 and 0xCF0): wait, then start at D_0023B3E0/D_0023B3E2 and turn back to 0 over D_0023B3E4 ... |

### [scripts_room_script_online.c](scripts_room_script_online.c)

| Function | What it does |
|---|---|
| `WaitIsOver` | Answers 1 when a script thread has no frames left to wait (wait is 0) |
| `interpret_context_filtered_room_script` | Runs room script thread t (a thread: one of the script's parts that run side by side) until it waits or ends this frame |
| `query_first_context_selected_script_flag` | Answers whether flag n of the first flag set is on for the player the script is running as (gScriptPlayerNo; 0 the room itself)): the scene's flags for the ... |
| `script_op_e3_condition_first_context` | Room script op 0xE3, an if: passes when first-set flag args[0] of the player the script is running as (gScriptPlayerNo; 0 the room itself) is on (args[1] 1) or ... |
| `script_op_ed_condition_first_flag` | Room script op 0xED, an if: with args[1] 1 it passes when first-set flag args[0] is on and second-set flag args[0] off, for the player the script is running as ... |
| `script_op_ef_condition_second_context` | Room script op 0xEF, an if: passes when second-set flag args[0] of the player the script is running as (gScriptPlayerNo; 0 the room itself) is on (args[1] 1) ... |
| `query_second_context_selected_script` | Answers whether flag n of the second flag set is on for the player the script is running as (gScriptPlayerNo; 0 the room itself)): D_0048ACD0 for the room, the ... |
| `set_first_script_flag_in_selected` | Turns flag n of the first flag set on for the player the script is running as (gScriptPlayerNo; 0 the room itself)) |
| `set_second_script_flag_in_selected` | Turns flag n of the second flag set on, as set_first_script_flag_in_selected does for the first (for the room: flag bank 3, D_0048AD10 and D_0048AD50) |
| `clear_first_script_flag_in_selected` | Turns flag n of the first flag set off, the opposite of set_first_script_flag_in_selected |
| `clear_second_script_flag_in_selected` | Turns flag n of the second flag set off, the opposite of set_second_script_flag_in_selected |
| `script_op_route_global` | Room script op 0x0B in the per-player run: turns flag args[1] on (args[2] 1) or off (0) |
| `script_op_route_second_context` | Room script op 0x0C in the per-player run: turns flag args[1] on (args[2] not 0) or off |
| `script_op_1a1_set_single_actor_weight` | Room script op 0x1A1: gives a partner (a computer-run player) the behaviour profile args[2] (Partner_SetProfile): the partner in player slot args[1] (args[0] ... |
| `script_op_1a4_set_active_single_actor` | Room script op 0x1A4: sets the partner in player slot args[0] byte unkFF1 to args[1] (0 or 1; other values leave it) |
| `script_op_1a5_set_eight_active_single` | Room script op 0x1A5: sets every partner's unk1034 to 1 when args[0] is 1, else 0 |
| `script_op_1a6_set_single_actor` | Room script op 0x1A6: for the partner in player slot args[0], keeps args[1] and a goal kind from args[2] (0 is 4, 1 is 2, 2 is 0, 3 is 1, anything else -1), ... |
| `script_op_1a7_clear_single_actor` | Room script op 0x1A7: clears what op 0x1A6 gave the partner in slot args[0] (value 0, goal kind -1), then starts its goal and action again |
| `script_op_1a8_set_eight_active_single` | Room script op 0x1A8: sets every partner's unk10A8 to args[0] (1 or 2; any other value 0) |
| `script_op_1a9_deactivate_single_actor` | Room script op 0x1A9: the partner in slot args[0] leaves play: its status gets bits 0x5E0, it drops what it holds and is taken out (not active, not drawn) |
| `script_op_1aa_condition_single_actor` | Room script op 0x1AA, an if: passes when the partner in slot args[0] is in room args[1] at wait place args[2] and within 30 game units of that place |
| `BitTest` | Answers bit n of the flag array a (on or off) |
| `script_op_1ab_deactivate_selected_single` | Room script op 0x1AB: when our player's slot holds a partner and event flag args[1] is on (args[2] 1) or off (args[2] 0), that partner drops what it holds and ... |
| `script_op_1a0_select_single_resource` | Room script op 0x1A0: passes its three numbers to select_single_resource_variant |
| `ScriptOp_SetZoneValue` | Room script op 0x50 in the per-player run: sets the value of the room's zones (a zone: an invisible area that does something when touched) of kind 0 with id ... |
| `script_op_f3_set_scene_half_66` | Room script op 0xF3: sets the value at 0x66 of the zone with id args[0] to args[1] (a kind 2 zone: both its halves) |
| `script_op_f0_clear_room_mask_byte` | Room script op 0xF0: the opposite of op 0xF1: clears mark args[0] for the room it runs in, and in the run as the room's own player the drawing mask bit too ... |
| `script_op_f1_set_room_mask_byte` | Room script op 0xF1: sets mark args[0] for the room it runs in (gPartnerRooms[gScriptRoom].ids), and in the run as the room's own player the drawing mask bit ... |
| `script_op_f6_activate_category_d_scene` | Room script op 0xF6: turns on the kind 13 zones with id args[0] and gives them args[1] (at 0x62) |
| `ScrOnline_ArmZones` | Room script op 0x104 in the per-player run: turns on the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; each kind keeps its id ... |
| `ScrOnline_DisarmZones` | Room script op 0x105 in the per-player run: turns off the zones op 0x104 turns on |
| `func_006CDD80` | Room script op 0x53 in the per-player run: turns off the kind 3 zones of sub-kind 0 or 2 and the kind 4 zones with 0 at 0x64, all with id args[0], and the ... |
| `func_006CDC00` | Room script op 0x52 in the per-player run: turns on the zones op 0x53 turns off; a sub-kind 2 zone also takes args[1] (at 0x58) |
| `func_006CDFF0` | Room script op 0x58 in the per-player run: as op 0x52 for kind 3 sub-kinds 1 and 3 (3 takes args[1]) and kind 4 zones with 1 at 0x64 |
| `Script_StartRoomThread` | Starts script thread t at routine 8 of room room's script, and thread 5 at routine 12 (0xC), with no wait |
| `Script_StartPlayerThreads` | Starts each of the first three characters' script thread on the script of the room it is in |
| `Script_StartPartnerThread` | For one of the first three characters: starts its script thread on the script of its room |
| `Script_RunOwnRoomThread` | Starts the first character's script thread on room's script and runs it at once as our own player (gScriptOwner 2, player 1) |

Drafts that do not match the game yet: `Script_RunForAllPlayers`.

### [start_zone_interaction.c](start_zone_interaction.c)

| Function | What it does |
|---|---|
| `Zone_StartInteractionForCharacter` | Starts what a zone asks of the player who steps into it, by the zone's kind: - 3 and 4: start a job (a short task that runs each frame) with the zone's ... |

### [thanatos_leap_along_route.c](thanatos_leap_along_route.c)

| Function | What it does |
|---|---|
| `Thanatos_ScriptedLeapAlongRoute` | A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each time it comes down on the next waypoint ... |
| `Thanatos_ScriptedJumpAtTarget` | The second Thanatos leaps up out of sight and comes down where its target stands, once, then goes on |

### [thanatos_scripted_steps.c](thanatos_scripted_steps.c)

| Function | What it does |
|---|---|
| `Thanatos_ScriptedTryRetarget` | Decides whether a script-run Thanatos turns on a player now |

### [tick_actor_follow_target_f2.c](tick_actor_follow_target_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Thanatos_FollowTarget` | Keeps Thanatos on its target each frame: with no target it picks the next; otherwise it copies the target's position (while byte 0xD84 is clear), runs the step ... |

Made by `tools/signs.py`.
