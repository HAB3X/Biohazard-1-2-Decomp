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
| `Scr_SetFlagWhenEnemiesInZone` | Room script op 0x167: sets a flag when enemies are in a kind 12 zone (args: zone number, 0 event flag or 1 scene flag, the flag, the enemies' scene flag, mode) |

### [find_player_behind_actor_f1.c](find_player_behind_actor_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Actor_FindPlayerBehind` | Finds the first of the four players behind actor t: one t would notice if it faced the other way, within 500 game units and a 0x5550 angle (a third of a turn; ... |

### [room_model_turn.c](room_model_turn.c)

| Function | What it does |
|---|---|
| `RoomCounter` | File 1 has 24 counters per room and File 2 has 32 |
| `RoomEventSet` | Whether the room event has already fired |
| `Scr_TriggerRoomModelTurn` | Signal the job and start the turn when the counter runs out with the flag clear |
| `script_op_start_actor_callback` | Op 0x95: once room counter args[2] is used up and flag args[4] is not set, ends the player's job in slot args[3] (when it is the mode 6 callback), starts the ... |

### [room_script_instructions.c](room_script_instructions.c)

| Function | What it does |
|---|---|
| `refresh_session_flag` | Room 1's job kind 7: clears our player's flag args[1], set again while Kevin (0xB98 1) is in action 0x16 with object 0x1D (of type 1) |
| `ScriptJob_SpinModelWithSound` | Room 1's job kind 0x12: starts ModelSlot_TurnYByFixedCurve for room part args[2], then every 90 frames pokes it (0x10) and plays sound 0x73 or 0x74; step 2 ... |
| `RoomJob_RunByKind` | Room 1's (and 2's) job: runs its kind's handler |
| `Zones_ClearKind11Bits` | Clears the bit (TimerRunningBit_Clear) of each kind-11 zone whose unk4C is 1 |
| `Zone_FindDoor` | The zone of kind 0 or 2 with id `id` (the last one first), or NULL |
| `Zone_FindDoorSub` | The zone of kind 0 with id `id`, or of kind 2 with id `id` and sub-id `sub` (the last one first), or NULL |
| `Player_IsBusy` | Whether our player is busy: D_0048BF7E is set or its status has bit 0x80000 |
| `Player_IsBusyOrFlagged` | Whether our player is busy, or its status has bit 0x20000 |
| `Job_WaitIfPlayerBusy` | When our player is busy (Player_IsBusyOrFlagged's test), stores v in j[4] and with mode 1 Actor_QueueReaction; returns whether it was |
| `admit_flag68_timer_callback` | Room job: once scene bit args[2] is set (and no menu is up), hands over to render_registered_timer_digits_or_pulsing_status_glyph_candidate |
| `Hud_DrawSmallPic` | Draws picture pic of D_006D6820 at column col (D_006D6800) in color |
| `Job_Clear` | Clears a job, unhooking it first |
| `Job_Hook` | Registers a job's draw callback in its hook slot |
| `Job_Unhook` | Removes a hook slot's draw callback and clears the slot |
| `Job_StepPromptWait` | @bug: calls Prompt_ShowMessage without its second color argument |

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
| `script_op_set_matching_resource_triplet` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values; returns 0 |
| `script_op_set_matching_resource_two` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values; returns 0 |
| `script_op_flag_value_adapter` | Script command: sets a flag in the bounded byte bank |
| `script_op_condition_byte_flag_bank` | Script condition: skips the following block unless a bit of the byte flag bank is set (or clear, if negated); returns 2 when it skips |
| `Script_ShowMapLevel` | Script command: shows a map level |
| `Script_SetRoomVariant` | Script command: stores a byte at an index in the session byte table |
| `Script_ForcePlayerDead` | Script command: forces the player into its terminal state |
| `script_op_sound_with_optional_position` | Script command: plays a sound with no position, at a character's position or at a given position; returns 0 |
| `script_op_call_scene_parameter_577ab0` | Script command: calls a scene routine with one parameter |
| `script_op_call_scene_parameter_577b00` | Script command: calls a second scene routine with one parameter |
| `script_op_condition_strided_plus4` | Script condition: skips the following block unless a bit of a table entry is set (or clear, if negated); returns 2 when it skips |
| `Script_EnableGrid` | Script command: enables a room grid object and rebuilds the room's collision |
| `Script_DisableGrid` | Script command: disables a room grid object |
| `script_op_clear_resource_flag10` | Script command: clears flag 0x10 on the active room slot with the given id |
| `script_op_set_resource_flag20` | Script command: sets flag 0x20 on the active room slot with the given id |
| `script_op_word_adapter_5dcb60` | Script command: clears one bit of the upper scene render mask |
| `script_op_word_adapter_5dcb90` | Script command: sets one bit of the upper scene render mask |
| `script_op_store_global_halfword_49f788` | Script command: stores its first argument in a global halfword; returns 0 |
| `script_op_store_actor_byte54d` | Script command: stores a byte in one actor's field at 0x54D |
| `script_op_set_actor_target_transform` | Script command: stores a target position and facing in an actor (4: the selected one) |
| `script_op_set_selected_actor_flag400` | Script command: sets flag 0x400 on the selected actor and closes the gameplay interface |
| `script_op_set_bounded_actor_flag80000` | Script command: sets flag 0x80000 on one of the four player actors (4: the selected one) |
| `script_op_condition_selected_actor` | Script condition: skips the false branch when the selected actor has flag 0x80 set |
| `Scr_ArmType33Enemies` | Scr_ArmType33Enemies: room script command, arm type 33 records in two pools |
| `script_op_set_armed_type33_toggle` | Script command: switches the armed type 0x33 enemies with the given id on or off, in the room's records and in the things placed from them |
| `script_op_resource_signed_byte_adapter` | Script command: sets or clears the glint on an item place |
| `script_op_secondary_noop_192` | Returns 0 |
| `Script_InvalidateRegistryOwnership` | Script command: clears the local player's ownership in the registry |
| `script_op_warp_partner_to_room` | Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or refreshes its room transition) |
| `script_op_set_partner_action` | Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's character, plays the reaction when the ... |
| `func_006D1150` | Picks the actor's target and, when found, runs func_006D3B60 on it; otherwise sets the stop bit and runs the handler for the actor's substate |
| `func_006D20F0` | Copies the target's position into the actor's route and runs the handler for its substate; without a target runs Enemy_RecoverFromHit instead |
| `func_006D3A80` | Picks a new action for the 0x6D3A80 actor from the table row the dice choose, after the actor's own set-up, and arms its wait |

### [scripts_f2.c](scripts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SetAreaFlag` | Sets a bit in a 16-bit word of flags |
| `Script_ResetThreads` | Resets the script VM: threads 0 and 4 start at the script D_0023AD18 without a wait, the three pairs at 0x90 and the eight sound slots are cleared |
| `Scr_NopF2` | Script op 0 (SCR_OP_NOP) and every unused row of the opcode tables, File 2's copy of Scr_Nop: does nothing |
| `func_0066C950` | Script op: runs func_00595390 with the op's three values and its strength, given in hundredths, in mode 0 |
| `func_0066CA50` | Script op: the same as func_0066C950 in mode 1 |
| `Scr_SelectLightSetF2` | Script command: selects a room light set |
| `Scr_LightOnF2` | Script command: turns the light of a room light set on |
| `Scr_LightOffF2` | Script command: turns the light of a room light set off |
| `Scr_RestoreItemF2` | Script command: restores an item place |
| `Scr_TakeItemF2` | Script command: takes the item from its place |
| `Scr_ShowItemF2` | Script command: shows the item in its place |
| `Script_SetItemGlint` | Script command: runs a routine with a halfword and a byte from the command |
| `Scr_GiveItemToPlayer` | Script op 56 (SCR_OP_GIVE_ITEM_TO_PLAYER): makes an item (+4, count +8) owned by +0 and, when +0 is a player, puts its slot into the first free byte of their ... |
| `Scr_GiveItemToCharacter` | Script op 57 (SCR_OP_GIVE_ITEM_TO_CHARACTER): the same as Scr_GiveItemToPlayer for every active player whose character (set) is the one at +0 |
| `Scr_GiveItemToNpc` | Script op: makes an item (+4, count +8) for NPC +0 and puts its slot into the first free item byte of the NPC record with that id and the kind at +0xC. Always ... |
| `Script_SetRoomBit` | Script op: sets bit args[0] in the 12-byte row of D_0048AFB2 for the current area |
| `script_op_restart_kind5_zone` | Room script command, restart type five byte parameter |
| `Script_KillPlayer` | Script command: kills the given player |
| `Scr_PlaySound` | Script op: plays sound +0 without a position (mode 0), at a player (mode 1; 4: our own) or at the position from +8 on (mode 2) |
| `Scr_NewModelCallbackTask` | Creates a callback task bound to the room script model named by args[0] (through the script's byte table at 0x8004), with the task's fields filled from the ... |
| `func_0066FC30` | Script command: runs a scene routine |
| `Script_ClearGridFlag10` | Script command: clears flag 0x10 on the active room object with the given id; returns 0 |
| `Script_ClearGridFlag40` | Script command: clears flag 0x40 on the active room object with the given id; returns 0 |
| `script_op_condition_use_counter` | Room script command, condition consume session counter |
| `Scr_IfFlagPair` | Script condition on a pair of flag banks (gWorldState and gWorldState.flagBanks[3]): with the second word set both bits must be set and clear respectively to ... |
| `f2_func_00671430` | Script command: sets the given bit of the upper scene render mask |
| `Scr_SetDoorStandPoint` | Script op: sets where a player stands to go through a door (0xABC) and the heading for it (0xAC8); player 4 is our own |
| `Scr_IfTimerRunning` | Script condition: passes when the running bit of timer +0 (gTimerRunningBits) is as the word at +4 says; otherwise, and for a number from 0x200 on, skips the ... |
| `Script_StartRandomContactZone` | Script op: switches on the kind 5 zones with id args[0], starting their periodic effect when they were off, and sets their three halfwords from args[1] to ... |
| `Scr_RestartKind5ZoneFull` | Script op: like script_op_restart_kind5_zone with the full parameter set |
| `Scr_IfPlayerCount` | Script op: counts the players whose id at 0x1E2 equals the op's first word, as present or absent, compares the count with the wanted number and skips the false ... |
| `Scr_IfNpcAnswer` | Script condition: finds the NPC record with the id at +0 and the kind at +4 and compares the answer with the word at +0x10; test 4 asks whether the NPC is ... |
| `Scr_MoveEnemy` | Script op: moves the first active enemy whose set bytes at 0xBC1 and 0xBC2 are those at +0 and +4 to the position from +8 on, and turns it to the heading at ... |
| `Script_SetBit` | Script command: sets one bit of a flag array |
| `func_00673B40` | Script command: sets the first matching record with the three given values |
| `func_00673B70` | Script command: runs a routine with three byte arguments |
| `script_op_update_record_transform` | Room script command, update matching scene record transform |
| `Script_SetItemCount` | Script op: sets how many of item +0 are left to the count at +4, at most a full stack; with a count of 0 an item with flag 0x40000 is taken from its holder ... |
| `Script_SetItemNoGlint` | Script command: runs a second routine with a halfword and a byte from the command |
| `func_00674190` | Script command: runs a routine |
| `func_00674360` | Script command: runs a routine (calls func_001B3800) |
| `func_00674380` | Script command: runs a routine (calls func_001B3810) |
| `func_006CECE0` | Runs the handler for the actor's current substate |
| `Thanatos_Hidden` | Hides the actor and sets its flags at 0x546 and 0x32 |
| `func_006CF640` | Runs the handler for the actor's current substate |
| `func_006D2F00` | Runs the handler for the actor's current substate |
| `Thanatos_ChooseNext` | Resets the actor's counters, light vectors and a few flags to their start values |
| `Enemy_IsRunHere` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_006C4DA0` | Returns whether bit 0x40 of the actor's byte at 0x143 is set |
| `func_006D6AD0` | Runs the handler for the actor's current substate |
| `func_006D6CB0` | Empty function |
| `func_006D6CC0` | Empty function |
| `Enemy60_UnusedStepRead` | Reads the actor's third action byte when it has a target |
| `Enemy60_SetStepTimers` | Sets the wait time of the state being entered from the actor's delay, then polls the target |
| `func_006DA2B0` | Runs the handler for the actor's current substate |
| `func_006DE5A0` | Whether this player owns the actor's room, where the session asks for an owner |
| `func_006DEF60` | Returns 0 |

Drafts that do not match the game yet: `func_0066B860`, `Script_SetPlayerRow`, `Script_RemoveNpc`, `func_00671450`.

### [scripts_2.c](scripts_2.c)

| Function | What it does |
|---|---|
| `Script_ClaimRequestOrRelease` | Written this way so it rebuilds the original exactly; the game plays the same |
| `script_op_condition_predicate_nonzero` | Script condition: skips the following block unless we hold a timed claim slot (or when we do, with args[1] 0); returns 2 when it skips |
| `script_op_condition_predicate_equals_one` | Script condition: skips the following block unless a timed claim slot's state is 1, neither ours (0) nor marked in gClaimTimes (2), or when it is, with args[1] ... |
| `script_op_set_type_one_packed_parameter` | Script command: sets a packed parameter on every kind 1 zone record with the given id; returns 0 |
| `Script_IfGlobalMaskBit` | Script_IfGlobalMaskBit: room script command, condition halfword mask |
| `Script_SetDoorValue` | Script command: sets a word on every kind 0 zone record (and the kind 2 ones with the given sub-id) with the given id; returns 0 |
| `Script_SetZone1Value` | Script_SetZone1Value: room script command, set type one halfword 86 |
| `Script_EnableZonesGroupA` | Script command: the same for second ids 0 and 2, and a word at 0x64 of 0; returns 0 |
| `Script_DisableZonesGroupA` | Script command: disables the kind 3 zones with the given id and second id 0 or 2, and the kind 4 ones whose word at 0x64 is 0; returns 0 |
| `Script_SetDoorValueAndByte` | Script command: sets a value and a byte on every kind 0 zone record with the given id; returns 0 |
| `script_op_enable_type_three_four_odd` | Script command: enables the kind 3 zones with the given id and second id 1 or 3 (3 also gets the halfword at 0x58), and the kind 4 ones whose word at 0x64 is ... |
| `script_op_disable_type_three_four_odd` | Script command: the same for second ids 1 and 3, and a word at 0x64 of 1; returns 0 |
| `Script_EnableZone1` | Script command: enables every kind 1 zone record with the given id; returns 0 |
| `Script_DisableZone1` | Script command: disables every kind 1 zone record with the given id; returns 0 |
| `func_0065CE50` | Script command: enables every kind 0 and kind 2 zone record with the given id; returns 0 |
| `func_0065CED0` | Script command: disables every kind 0 and kind 2 zone record with the given id; returns 0 |
| `script_op_select_paired_control_action` | Script command: sets the control gate, or clears the gates when the argument is 0; returns 0 |
| `script_op_store_global_byte_4b9d17` | Script command: stores the byte at 0x48AEA7; returns 0 |
| `script_op_call_1ae190_zero` | Script command: stops stream channel 0; returns 0 |
| `Script_EnableZone9` | Script command: enables every kind 9 zone record with the given id and sets its second id; returns 0 |
| `Script_PlaySoundAtPosition` | Script command: starts a positional sound task at the given position; returns 0 |
| `script_op_set_record32_flag1` | Script command: sets flag 1 on the numbered record of a table of 32, if it is in use; returns 0 |
| `script_op_clear_record32_flag1` | Script command: clears flag 1 on the numbered record of a table of 32, if it is in use; returns 0 |
| `Script_PlaceNpc` | Script_PlaceNpc: room script command, object create default adapter |
| `script_op_object_release_and_notify` | Script command: takes an NPC model out of the room (200 and up name one through gRoomNpcIds) and removes its entity; returns 0 |
| `script_op_remove_object_pairs_all_rows` | Script command: takes a model out of every scenario's list of NPC models; returns 0 |
| `script_op_remove_object_pairs_row` | Script command: takes a model out of one scenario's list of NPC models; returns 0 |
| `Script_StartColorFade` | Script command: creates a callback task and gives it the first argument |
| `script_op_store_global_word_49f784` | Script command: stores the word at 0x470924; returns 0 |
| `script_op_create_linked_task_type_five` | Script command: creates a type 5 linked task with the scenario's callback for the given id; returns 0 |
| `Script_SetGlobalMaskBit` | Script command: sets one bit of the global mask |
| `Script_ClearGlobalMaskBit` | Script command: clears one bit of the global mask |
| `script_op_clear_global_mask_all` | Script command: clears the mask at 0x48AE9C; returns 0 |
| `script_op_clear_extended_flag_bit` | Script command: clears one bit of the flag words at 0x48BFA0; returns 0 |
| `script_op_set_scaled_parameters` | Script command: sets four scene parameters from thousandths and starts the effect for each fixed actor; returns 0 |
| `script_op_store_session_counter` | Script command: stores a value in counter n of our player (offline) or of player 0 (online); returns 0 |
| `Script_SetDoorValueBySub` | Script_SetDoorValueBySub: room script command, set linked actor halfword 66 |
| `Script_EnableZoneD` | Script command: enables every kind 13 zone with the given second id and sets its halfword at 0x62; returns 0 |
| `Script_EnableZoneByIds` | Script_EnableZoneByIds: room script command, enable records matching words |
| `Script_SetSharedControlByte` | Script command: stores a byte in the shared control byte table at its own number; returns 0 |
| `Script_SetZone4Value` | Script_SetZone4Value: room script command, set type four word 68 |
| `script_op_set_global_byte_4bae89_bit1` | Script command: sets bit 0 of the byte at 0x48C019; returns 0 |
| `Script_ShowTimedText` | Script_ShowTimedText: room script command, halfword adapter 570120 |
| `script_op_store_banked_halfword_4ba420` | Script command: stores a halfword in the banked table |
| `Scr_ReleaseEnemyGroup` | Script op: enemy group args[0] back (its bit in gWorldState.setFlags cleared; the marks of its enemies gone) |
| `Script_PutBackItem` | Script_PutBackItem: room script command, resource two halfword adapter |
| `Script_SetRoomVariantAndRefresh` | Script command: sets a room's variant and runs func_00825E30(2); returns 0 |
| `func_006D0360` | Sends the actor's one-time event for the scenario and runs the handler for its current substate |
| `Enemy_StepTurnToPoint` | Turns the actor toward the point at 0xC44 (motion 7 or 8, whichever way is shorter) until it sees it, then goes back to action 1 with motion 3 |
| `Enemy_RunActionWithTimer` | Runs the handler for the actor's current substate and counts down the timer at 0xD56; byte 0x32 stays 0xFF until it runs out |
| `Enemy_IsTargetClose` | Tells whether the target is close enough: within 200 units when its condition is 2 or 3 or the actor's byte 0xD6B is set, otherwise within 150 |
| `Enemy_StartRandomAttack` | Picks a random value for a session variable and puts the actor in action 2, substate 3 |
| `Enemy_ClassifyMotion` | Returns 2 while the actor plays the second of two motions between frames 110 and 240, 1 in the rest of it or in the first motion, else 0 |
| `MotionActor_PlayFrameSounds` | Plays the sounds and applies the collision and descriptor changes of the 703300 actor's motions as their listed frames pass |
| `ScriptOp_DrawTickTimer` | ScriptOp_DrawTickTimer: room script command, draw tick timer |

### [scripts_6.c](scripts_6.c)

| Function | What it does |
|---|---|
| `script_op_condition_flag_bank` | Script condition: tests one bit of flag bank 0 to 2 and skips the false branch when it is set (or clear, with the third word set) |
| `Enemy_StepToWaypoint` | Moves the actor to the next waypoint of its route, or to its target when it has none, and wraps the step counter after 16 |
| `func_006D3320` | Sets bit 4 of byte 0x45 of the actor's enemy set, saves its word at 0x11C and runs the handler for its current substate |
| `Enemy_StepHitReaction` | Reacts to a hit: starts a motion chosen by byte 0xB1F (turning the actor around when one motion had passed frame 40), then plays it and hands over to the next ... |
| `Enemy_StartMotionsFromTable` | Starts the motion a table row names on every animation track of the actor that has no active bank |

### [scripts_10.c](scripts_10.c)

| Function | What it does |
|---|---|
| `Enemy_StartMotionForSet` | Starts motion motion on enemy t from frame start, blending in over blend, with each animation layer's motion bank taken from variation set set (D_007092A0[set]) |

### [scripts_11_f1.c](scripts_11_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Equal` | Whether a equals b |
| `script_op_queue_actor_control` | Script command: for actor args[0] (4: our player), command 0xF0 restores its saved transform with the position from entry args[8] of D_00489C10, 0xF1 restores ... |
| `script_op_queue_actor_control_with_mode` | Script command: the same as script_op_queue_actor_control, but first stores the mode args[0xC] in the actor (0xAD5) and marks it as set (0xAD4) |
| `script_op_create_actor_callback_task` | Script command: creates a callback task for an actor resource and binds a model slot to it |
| `script_op_set_extended_flag_bit` | Script command: sets one bit of the extended flag array |
| `script_op_clear_actor_mapping_flag80` | Script command: clears flag 0x80 of an actor's mapping entry |
| `script_op_clear_alternate_actor_mapping` | Script command: clears flag 0x80 of an actor's alternate mapping entry |
| `script_op_set_alternate_actor_mapping` | Script command: sets flag 0x80 of an actor's alternate mapping entry |
| `script_op_adjust_actor_matrix` | Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset |
| `script_op_set_grid_object_pos` | Script op: moves the grid object with the given id to a cell inside the room and republishes its center |
| `script_op_if_counter_unsigned_compare` | Room script command, condition counter four unsigned compare |
| `script_op_disarm_type33_records` | Script command: disarms every type 0x33 slot and kills every type 0x33 actor that belongs to the given owner id; returns 0 |
| `script_op_arm_type35_records` | Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two values; returns 0 |
| `Scr_SetPlayerStatusBit` | Scr_SetPlayerStatusBit: room script command, 1 ad mark active first three |
| `func_006D0C00` | Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `func_006D11C0` | Plays the actor's current motion, then waits out its timer and the end of the animation before handing over |
| `func_006D2B30` | The step the enemy's attack motion 0xC8 gives this frame: 0 within 300 of its target; else 1 unless motion 0xC8 plays, else 0x2A, 0x18, 0x1A, 0x28 or 0x18 on ... |
| `func_006D34D0` | In an online session, sends the actor's current action record |
| `func_006D3510` | Plays the strike motion of a hit actor (turning it around when the blow lands past frame 40), then the follow-up motion, counts down 90 frames and sets event ... |
| `func_006D3800` | Between frames 240 and 770 of the motion D_0070950A[0], turns the enemy a quarter turn and clears the turn of its model's bone 1 (the body of ... |

### [scripts_11_f2.c](scripts_11_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_LoopBackF2` | Script op 2 (SCR_OP_LOOP_BACK), File 2's copy of Scr_LoopBack: sets the current thread's pc (gScript) to its loop point (D_0048BEB8, which Scr_LoopStart sets); ... |
| `Scr_LoopBackAndYieldF2` | Script op 10 (SCR_OP_LOOP_BACK_AND_YIELD), File 2's copy of Scr_LoopBackAndYield: the same body as Scr_LoopBackF2 (checked against the assembly) |
| `Scr_PlaceItemAgainF2` | Script op 0x33 in File 2 (Scr_PlaceItemAgain): the item at place args[0] is placed again and, lying in this room, gets its pick-up area (ItemSlot_PlaceAgain) |
| `Scr_NpcHoldItem` | Script op: for each NPC record of the given model and variant, puts the carried item whose id is the one at +4 in its hand; always returns 0 |
| `Script_SetFlag` | Script command: sets a flag in the bounded byte bank |
| `Scr_ShowMapLevel` | Script command: shows a map level |
| `Scr_SetRoomVariant` | Script command: sets the variant of a room |
| `Script_SendOutLocalPlayer` | Script command: unless our character is out of the game, sets D_0048BF89 and D_00389696 and sends its final state to the others; returns 0 |
| `Script_SetAllPlayersForm` | Script command: sets byte unk54D of every player to args[0]; returns 0 |
| `func_0066E730` | Script command: sets the first byte of a row of the three-byte table at 0x4900F0 to 0xFF, unless it is 0 |
| `func_0066E940` | Script command: marks the start record of each of the four players that has one as used (0xFF); returns 0 |
| `Scr_FadeOutStream` | Script command: ramps the level of stream channel 0 down to 0 over the given frames |
| `Scr_FadeInStream` | Script command: ramps the level of stream channel 0 to 0x7F over the given frames |
| `func_0066EF40` | Script command: runs func_006634C0 for NPC args[0] with args[1]; ids from 200 are the room's own (gRoomNpcIds) |
| `func_0066F2A0` | Script command: sets a byte of the table that follows the room variants |
| `Scr_StartEffect` | Script command: starts one of the two scene effects Room_StartEffectSet knows |
| `Scr_EndEffects` | Script command: ends the effects that have flag 0x20000 |
| `func_0066FC50` | Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id |
| `func_0066FC90` | Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 32-entry table gives for the id |
| `func_0066FCD0` | Script command: clears bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id |
| `func_0066FD10` | Script command: sets bit 0x80 of the byte at 0x475080 that the room script's 16-entry table gives for the id |
| `Scr_EnableGridPart` | Script command: enables a room grid object and rebuilds the room's collision |
| `Scr_DisableGridPart` | Script command: disables a room grid object |
| `Scr_FlagIfCharacterIn` | Script op: raises the event flag at +8 when some player's character record matches the kind at +0 and the id at +4; always returns 0 |
| `func_00671410` | Script command: clears one bit of the upper scene render mask |
| `func_00671690` | Script command: stores the halfword at 0x475078 |
| `Scr_SetDoorZone` | Script command: sets two values on the door zone with the given id |
| `Scr_MakeCharacterReact` | Script command: has our character react with reaction args[0] (unkAD4, unkAD5); returns 0 |
| `func_00671810` | Script command: sets byte 0x549 of a player |
| `Scr_CloseMenus` | Script command: gives our character flag 0x400, keeps the map from being opened and closes the game's menus; returns 0 |
| `Script_SetPlayerFlag80000` | Script command: gives player args[0] (4: ours) flag 0x80000; returns 0 |
| `Scr_ClearFacts` | Script command: clears the four fact words at 0x491188 |
| `Scr_SetLastPickedItem` | Script command: sets the id of the item picked last |
| `Script_EnterAlwaysTrueIf` | Script command: adds 1 to the current script's counter; returns 0 |
| `script_op_arm_type35_records` | Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two values; returns 0 |
| `Scr_FlagIfHoldingItem` | Script op: raises or clears the flag at +4 (in gWorldState) by whether the local player holds the item at +0; always returns 0, and does nothing for a ... |
| `Thanatos_StepTurnAround` | Plays motion 7, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `Thanatos_StartGoHome` | Starts action 7 and picks its step from a per-slot table for the room variants 4, 0x50 and 0x56, then puts the actor back at its home position and heading |
| `Actor_IsAtSavedPoint` | Whether the actor's points at 0xD2C and 0xC60 are the same |
| `func_006D0950` | Whether the actor's points at 0xABC and 0xC60 are the same |
| `Thanatos_RunAction` | Runs the handler for the enemy's current substate, then sets player flag 0x50 outside scenes 0x15 to 0x17 |
| `Thanatos_SetTurnToPoint` | Works out the turn step and the number of frames the actor needs to face a target point |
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
| `func_006D8C10` | Script command: sets two values on the door zone with the given id |
| `func_006D97F0` | Script op: for each computer-controlled partner sets the byte at 0x10D0 to 2, 1 or 0 for args[0] of 2, 1 or anything else |
| `Script_SetPlayerStatusFlag` | Script command: sets byte 0x32 and status 0x10000000 of one of the first three players, when it is in use |
| `Enemy_StepTurnAround` | Plays motion 0xA, waits two frames (scaled by the frame rate) after it ends, then turns the actor half a turn and puts it in action 5 |
| `func_006D2B30` | The step the enemy's attack motion 0xC8 gives this frame: 0 within 300 of its target; else 1 unless motion 0xC8 plays, else 0x2A, 0x18, 0x1A, 0x28 or 0x18 on ... |
| `func_006DDD20` | While motion D_0074DD6A plays, between frames 240 and 770, turns the enemy a quarter turn and resets the rotation of model bone 1 |
| `func_006DE4B0` | Turns the actor round for the check and looks through the four players for one it may act on behind it; returns the player's number or -1 |
| `Char_ResetToStart` | Puts the actor in action 1, step 0xE1, saves its start position and sends its state to the other players |

### [scripts_12_f1.c](scripts_12_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `script_op_restart_kind5_zone` | Room script command, restart type five byte parameter |
| `script_op_publish_terminal_actor` | script_op_publish_terminal_actor: room script command, selected actor transition |
| `script_op_set_all_actor_byte54d` | Script command: stores a byte in every player actor's field at 0x54D |
| `Scr_NewModelCallbackTask` | Creates a callback task bound to the room script model named by args[0] (through the script's byte table at 0x8004), with the task's fields filled from the ... |
| `script_op_if_mapped_item_present` | script_op_if_mapped_item_present: room script command, condition mapped resource presence |
| `script_op_condition_use_counter` | Room script command, condition consume session counter |
| `Scr_IfFlagPair` | Script condition on a pair of flag banks (gWorldState and gWorldState.flagBanks[3]): with the second word set both bits must be set and clear respectively to ... |
| `Scr_RestartKind5ZoneFull` | Script op: like script_op_restart_kind5_zone with the full parameter set |
| `script_op_if_any_player_out_of_game` | Room script command, condition any actor excluded predicate |
| `Scr_IfPlayerCountInRoom` | Op 0x153 checks the number of characters in room args[0] |
| `script_op_update_record_transform` | Room script command, update matching scene record transform |
| `script_op_set_item_count_capped` | script_op_set_item_count_capped: room script command, set resource quantity with cap |
| `Scr_SetFlagIfHasItem` | Script op: sets or clears a bit of the session flag words according to Char_FindItemSlot on the local player |
| `func_006D1360` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x19/0x1A by the current frame and act[1], waits for the animation and the view check, then hands over to ... |
| `Scr_MotionStepSpawningFloorEffects` | Motion step (act[2] 0xFF, 0 to 3): starts motion 5 or 0x17 by the motion now playing, and at frame 110 of 0x17 puts effect 0x81 on the floor under two bones of ... |
| `Thanatos_ScriptedLeapAlongRoute` | A scripted Thanatos's run of leaps: like Thanatos_ScriptedJumpAtTarget it crouches, leaps up and comes down, but each time it comes down on the next waypoint ... |
| `func_006D0150` | Sets up an enemy of the kind Enemy_RecoverFromHit finishes: targets the first player in play (D_0023C028), builds its matrix, shows it, starts motion 0, sets ... |

### [scripts_12_f2.c](scripts_12_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Scr_IfCoinToss` | Script condition: skips the following block unless a coin toss with random stream args[0] comes up 1 (0 when args[1] is 0); returns 2 when it skips |
| `Scr_IfRandomFlag` | Script op: tests an event flag, picked by the low byte plus a random part within the high byte's mask, against the setting at +4; skips the next block and ... |
| `Scr_IfRoomPart` | Script condition: skips the following block unless the room object of id args[0] exists, has args[4] as its unk2 and is without flag 2; returns 2 when it skips |
| `Script_IfGridPresent` | Script condition: skips the following block when the id args[0] has no room object; when args[4] is 0, when it has one without flag 2; returns 2 when it skips |
| `Scr_IfKindInGame` | Script condition: skips the following block unless character args[0] is in the game (when args[4] is 0: unless it is not); returns 2 when it skips |
| `func_00671D60` | Script op: gives the local player a pending reaction (0xAD4) of kind args[0] with the value args[1] |
| `Scr_IfAllPlayersIn` | Script op: goes on when every player is in the game (args[0] set) or when some player is out of it (args[0] 0); otherwise skips the next block and returns 2 |
| `Scr_IfOurKind` | Script condition: skips the following block unless we play character args[0] (when args[1] is 0: unless we do not); returns 2 when it skips |
| `Script_IfPlayerStatus20` | Script condition: skips the following block unless our character has status 0x20 (when args[0] is 0: unless it has not); returns 2 when it skips |
| `Scr_IfItemInRoom` | Script condition: skips the following block unless an item args[4] lies in room args[0] (when args[8] is 0: unless none does); returns 2 when it skips |
| `Script_RemoveItemFromPlayer` | Script op: takes item args[1] from the inventory of player args[0] (the local player when it is 4) |
| `Thanatos_StepMain` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to Thanatos_PickSpottedAction; otherwise runs the handler for its substate ... |
| `func_006D35A0` | Moves the actor's record along its route to the next point and updates its position |
| `Thanatos_PlaceAtRoomEntry` | Puts the actor at the fixed position and heading of rooms 0x51, 0x53, 0x56 and 0x5B (two of them by an event flag) and returns 0 or 1; any other room ... |
| `Thanatos_WaitThenChooseNext` | Waits 180 frames (scaled by the frame rate), then sets the actor up again; outside scenes 0x15 to 0x17 it keeps player flag 0x50 set |
| `Enemy_CheckNearSavedPoint` | When Enemy_IsInBusyAction allows it, measures the way from the actor to the saved position (0xCBC) and the turn to the saved heading |
| `Script_SetPlayerFlag1050` | Script op: for each computer-controlled partner sets the word at 0x1050 to 1 when args[0] is 1, else to 0 |
| `Scr_RemovePartner` | Script command: takes partner args[0] out of the game, leaving behind what it holds; nothing for a person's character |
| `Enemy_StepWaitThenAct` | Waits out the actor's timer in its current motion, then runs Enemy_RecoverFromHit |
| `func_006DB4C0` | Once past its first phase, an actor with unkD65 clear that finds a target goes on to func_006D3B60; otherwise sets bit 0 of the byte at 0x115 and runs the ... |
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
| `Script_NextRoutine` | Script command: moves the script's counter to its next entry and loads its program position |
| `Script_TakeItem` | Script command: takes an item from its holder |
| `Scr_MessageF2` | Op 0x62 (File 2): a message (args[0..4]); a stock one when our character is in no state to (status 0x30) |
| `func_0066FFF0` | Script condition: skips the following block unless bit args[1] of room args[0]'s open word is set (clear when args[2] is 0); returns 2 when it skips |
| `Script_SetGridFlag10` | Script command: sets flag 0x10 on the active room object with the given id; returns 0 |
| `Script_SetGridFlag20` | Script command: sets flag 0x20 on the active room object with the given id; returns 0 |
| `Script_SetGridFlag40` | Script command: sets flag 0x40 on the active room object with the given id; returns 0 |
| `Scr_ArmZoneRandom` | Scr_ArmZoneRandom: room script command, random filtered type five |
| `script_op_warp_partner_to_room` | Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or refreshes its room transition) |
| `script_op_set_partner_action` | Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's character, plays the reaction when the ... |
| `script_op_give_slot_partner_item` | Script op: gives the item args->item to the computer-controlled partner in player slot args->player |
| `script_op_give_partner_item` | Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0] |

### [scripts_16_f2.c](scripts_16_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Equal` | Whether a equals b |
| `Raised` | Written this way so it rebuilds the original exactly; the game plays the same |
| `func_0066D4F0` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values; returns 0 |
| `func_0066D590` | Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values; returns 0 |
| `Scr_BookStartPoint` | Script command: books start point args[8] for player args[0] (4: ours) |
| `Scr_BookStartPointAndReact` | Script command: books start point args[8] for player args[0] (4: ours) |
| `script_op_adjust_actor_matrix` | Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset |
| `script_op_set_grid_object_pos` | Script op: moves the grid object with the given id to a cell inside the room and republishes its center |
| `script_op_if_counter_unsigned_compare` | Room script command, condition counter four unsigned compare |
| `Task_StepModelRiseA` | A model slot task: binds the slot to its own pose, plays sound 1, raises the slot by the offsets keyed in D_0024A3A4 one frame at a time, then writes the pose ... |
| `Task_StepModelRiseB` | A model slot task: binds the slot to its own pose, plays sound 4, raises the slot by the offsets keyed in D_0024A3AC one frame at a time, then writes the pose ... |
| `Task_StepModelRiseC` | A model slot task: binds the slot to its own pose, plays sound 1, raises the slot by the offsets keyed in D_0024A3B8 one frame at a time, then writes the pose ... |

### [scripts_18_f2.c](scripts_18_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Identity_S16` | Written this way so it rebuilds the original exactly; the game plays the same |
| `func_006D4B20` | Returns 1 when the enemy is ours to run (Enemy_IsRunHere); otherwise puts it in action 5 with a random wait from D_24A2F8 (over gFrameStep) and returns 0 |
| `Enemy_StepReturnToPost` | The same steps as Enemy_SlideToSavedPos20 with motions 4 and 3; the halfword at 0xBD2 chooses between two motion routines |
| `func_006D9760` | When the player record named by the first value is in use and its byte 0xBB4 is set, clears its fields at 0x10C4 and 0x10C8 and runs two reset calls |
| `func_006DC4F0` | Runs the handler for the enemy's current substate with its target in D_24B298 and the target's position in unkC60; Enemy_RecoverFromHit without a target |
| `Job_StartRoomModelLift` | Job: starts the callback task Task_LiftRoomModelWithSound, resets camera args[2] when it is the one in use, and ends |

### [scripts_20_f2.c](scripts_20_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Script_ClearPlayerTally` | Clears four bytes of a counter table |
| `Script_SumPlayerTally` | Script command: sums four counters into a session variable |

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
| `Enemy_RecoverFromHit` | Thanatos_ChooseNext for another kind (start point D_006F4D2C's second); a kind that has lost 1000 hp since unkD4E staggers (action 2-4) instead of func_006D3A80 |
| `func_006D4380` | Unless Enemy_IsRunByThisMachine says so, starts action 5 with a random one of D_0023B3D0's waits |
| `func_006D4040` | Whether player p is hidden from t (Enemy_IsPlayerHidden) |
| `Thanatos_TakeHitB` | Takes a hit on Thanatos in its second update (Thanatos_UpdateScripted; Thanatos_TakeHit is the first one's): notes the attacker and from which eighth around it ... |

### [scripts_flag_bank_conditions.c](scripts_flag_bank_conditions.c)

| Function | What it does |
|---|---|
| `Script_IfFlagMain` | Script "if": goes on only when flag n of the world's flags is as asked |
| `script_op_condition_byte_index_flag_bank` | Script "if": the same test as Script_IfFlagMain above, on flag bank 3, and with the flag's number cut to one byte (0 to 255) |
| `Script_ClearRowBit` | Script command: switches off one bit of a room's sixth number in the world state |
| `Script_ArmZones` | Room script command: arms trigger zones (the spots on the floor that set something off when a character steps on them) |
| `Script_DisarmZones` | Script_DisarmZones: room script command, disable typed linked records |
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
| `Script_LoadRoomScript` | likely: Script_SetUpRoom (high; resets the script threads and relocates the room script; not applied: the main executable calls it) |
| `Script_ResetRunner` | likely: Script_SetUpEmpty (high; points threads 0 and 4 at the empty script; not applied: the main executable calls it) |
| `Script_LoadSceneTables` | Copies the lists the script header's entries 8-11 and 14-15 point at into the scene's tables |
| `Script_RunThread` | Runs script thread t until an op makes it wait or stop: each op is looked up in gScriptOpHandlers and the program counter steps over it unless the op moved it |
| `Script_RunRoomStart` | Runs routine 0 of the room script on thread 0 |
| `Script_RunRoomRoutine1` | Runs routine 1 of the room script on thread 0 |
| `Script_UpdateDelayedFlags` | Counts down the script's eight delayed flags and sets each when its time is up (bit 15: a player flag, else an event flag) |
| `Script_Update` | Each frame: the delayed flags, thread 0, Room_ClearTextureAnimations, thread 1, then the zones of kind 11 |
| `Script_SkipInstructions` | Skips n instructions |
| `Script_IsIfInstruction` | Whether insn opens an if-block (its opcode is in the list gScriptIfOpcodes, ended by -1) |
| `Script_SkipFalseIf` | A false if: skips to the matching else (0xE4, run what follows) or endif (0xE5) |
| `Script_SkipElse` | At an else: skips to the matching endif |
| `Script_StartIdleThreads` | Starts threads 1-3 on the built-in idle script and thread 5 on the empty one |
| `Script_Load` | Takes the room script (size bytes) into the script buffer at 0x8000, turns its 16 routine offsets into pointers and, online, starts threads 1 and 5 on routines ... |
| `Scr_StepNodeAnglePair` | Steps up to two scripted bone-angle interpolation slots at 0xCD8/0xCF0 and applies them to model matrices |

### [scripts_room_script_online.c](scripts_room_script_online.c)

| Function | What it does |
|---|---|
| `WaitIsOver` | Written this way so it rebuilds the original exactly; the game plays the same |
| `interpret_context_filtered_room_script` | Runs script thread t until it sleeps or ends, skipping the instructions that are not for the player the script is running as; an if-block that is skipped is ... |
| `query_first_context_selected_script_flag` | Tests script flag n in the current script context |
| `script_op_e3_condition_first_context` | Op 0xE3 online: if this player's event flag args[0] is args[1] |
| `script_op_ed_condition_first_flag` | Op 0xED online: if this player's event flag args[0] is set and its second-set flag clear, is args[1] |
| `script_op_ef_condition_second_context` | Op 0xEF online: if this player's second-set event flag args[0] is args[1] |
| `query_second_context_selected_script` | Tests script flag n in the current second flag set |
| `set_first_script_flag_in_selected` | Sets script flag n in the current first flag set (and in its mirror sets in the main context) |
| `set_second_script_flag_in_selected` | Sets script flag n in the current second flag set (and in its mirror sets in the main context) |
| `clear_first_script_flag_in_selected` | Clears script flag n in the current first flag set (and in its mirror sets in the main context) |
| `clear_second_script_flag_in_selected` | Clears script flag n in the current second flag set (and in its mirror sets in the main context) |
| `script_op_route_global` | Op 0x0B online: flag args[1] set (args[2]) as args[0] says: 0 an event flag (told as ours), 1 a per-player flag, 2 an event flag (told as the scene's) |
| `script_op_route_second_context` | Op 0x0C online: flag args[1] of the second event set on or off (args[2]), locally (args[0] 0) or told to the others too |
| `script_op_1a1_set_single_actor_weight` | Op 0x1A1 online: the partner AI mode args[2] for player args[1] (args[0] 0), or for the partners playing character args[1] |
| `script_op_1a4_set_active_single_actor` | Op 0x1A4 online: The partner script ops (offline): on player args[0] when it is a partner |
| `script_op_1a5_set_eight_active_single` | Op 0x1A5 online: Every partner: unk1034 = (args[0] == 1) |
| `script_op_1a6_set_single_actor` | Op 0x1A6 online: for a partner in play, stores args[1] and a goal kind picked from args[2], then restarts its goal and action |
| `script_op_1a7_clear_single_actor` | Op 0x1A7 online |
| `script_op_1a8_set_eight_active_single` | Op 0x1A8 online: Every partner: unk10A8 = args[0] (0-2) |
| `script_op_1a9_deactivate_single_actor` | Op 0x1A9 online: Partner args[0] leaves |
| `script_op_1aa_condition_single_actor` | Op 0x1AA online: if partner args[0] is player args[1] at place args[2] and within 30 of it |
| `BitTest` | Bit n of a flag array (the word is read before the mask is made) |
| `script_op_1ab_deactivate_selected_single` | Op 0x1AB online: Our partner leaves when event flag args[1] (args[0] 0: the shared one, else this player's) is args[2] |
| `script_op_1a0_select_single_resource` | Op 0x1A0 online |
| `ScriptOp_SetZoneValue` | Op 0x50 online: Sets the value of the zones (and, for the player, the offline switches) of kind 0 with id args[0] or kind 2 with ids args[0], args[2] to args[1] |
| `script_op_f3_set_scene_half_66` | Op 0xF3 online: Sets the value (0x66) of the zone with id args[0] (kind 2: both of its halves) to args[1] |
| `script_op_f0_clear_room_mask_byte` | Op 0xF0 online: Clears what script_op_f1_set_room_mask_byte marks |
| `script_op_f1_set_room_mask_byte` | Op 0xF1 online: Marks id args[0] (in the scene: Render_SetUpperMaskBit's flag too) as done for this player |
| `script_op_f6_activate_category_d_scene` | Op 0xF6 online: Arms the kind-13 zones with id args[0], with args[1] (at 0x62) |
| `ScrOnline_ArmZones` | Op 0x104 online: Arms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; where a kind keeps its id differs) and the matching ... |
| `ScrOnline_DisarmZones` | Op 0x105 online: Disarms the zones of kind args[0] with id args[1] (and second id args[2] for kinds 2 and 3; where a kind keeps its id differs) and the ... |
| `func_006CDD80` | Op 0x53 online: Disarms the kind-3 zones (sub-kinds 0 and 2) and the kind-4 zones (0x64 0) with id args[0], and the matching offline switches |
| `func_006CDC00` | Op 0x52 online: Arms the kind-3 zones (sub-kinds 0 and 2; 2 also takes args[1] at 0x58) and the kind-4 zones (0x64 0) with id args[0], and the matching offline ... |
| `func_006CDFF0` | Op 0x58 online: Arms the kind-3 zones (sub-kinds 1 and 3; 3 also takes args[1] at 0x58) and the kind-4 zones (0x64 1) with id args[0], and the matching offline ... |
| `Script_StartRoomThread` | Starts thread t on routine 8 of room's script (and thread 5 on routine 12) |
| `Script_StartPlayerThreads` | Starts each of the first three characters' threads on their rooms' scripts |
| `Script_StartPartnerThread` | Offline, for a partner: starts its character's thread on its room's script |
| `Script_RunOwnRoomThread` | Runs the first character's thread on room's script, as our own player |

Drafts that do not match the game yet: `Script_RunForAllPlayers`.

### [start_zone_interaction.c](start_zone_interaction.c)

| Function | What it does |
|---|---|
| `Zone_StartInteractionForCharacter` | Starts what a zone asks of the player who steps into it, by the zone's kind: - 3 and 4: start a job (a short task that runs each frame) with the zone's ... |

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
