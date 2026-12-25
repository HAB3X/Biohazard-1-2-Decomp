/* BOTH GAMES | include > enums > script_op.h */
/* Made by tools/enums.py from config/enums/script_op.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_SCRIPT_OP_H
#define ENUMS_SCRIPT_OP_H

/* The opcodes of the room event scripts (.evb): the low 24 bits of an instruction word and the row of the handler
   table gScriptOpHandlers (432 rows; File 1 0x6E3870, File 2 0x725540 in GAME.BIN). Each name comes from what the
   handler's C does; caprado's File 2 notes agree where the evidence says so. docs/SCRIPT_OPCODES.md has every
   opcode, its arguments and its handler. No lint rule: the code reaches an opcode through the table, and the
   interpreter's few comparisons use the names directly. */
enum ScriptOpcode {
    /* does nothing and goes on (also every unused row of both tables); handler File 1 Scr_Nop, File 2 Scr_NopF2 */
    SCR_OP_NOP = 0,
    /* records the next instruction as the thread's loop point; handler File 1 Scr_LoopStart, File 2 Scr_LoopStart;
       agrees with caprado's notes */
    SCR_OP_LOOP_START = 1,
    /* sets the pc to the loop point (returns 1); handler File 1 Scr_LoopBack, File 2 Scr_LoopBackF2 */
    SCR_OP_LOOP_BACK = 2,
    SCR_OP_SKIP = 3, /* moves the pc forward w0 instructions; handler File 1 Scr_Skip, File 2 Scr_Skip */
    SCR_OP_SLEEP = 4, /* the thread waits w0 frames; handler File 1 Scr_Sleep, File 2 Scr_Sleep */
    SCR_OP_STOP_TIMER = 6, /* File 1. stops our timer w0; handler File 1 Scr_StopTimer */
    /* moves the thread on to the next routine of the script; handler File 1 Scr_NextRoutine, File 2
       Script_NextRoutine */
    SCR_OP_NEXT_ROUTINE = 7,
    /* if-block on event flag w0 against w1; handler File 1 Scr_IfEventFlag, File 2 Scr_IfEventFlag */
    SCR_OP_IF_EVENT_FLAG = 8,
    /* sets the pc to the loop point; the interpreter then ends this frame's run (it stops at opcode 10); handler
       File 1 Scr_LoopBackAndYield, File 2 Scr_LoopBackAndYieldF2; agrees with caprado's notes */
    SCR_OP_LOOP_BACK_AND_YIELD = 10,
    /* w0 picks the flag set (0 ours, 1 a scene bit, 2 the scenario's) for flag w1; handler File 1 Scr_FlagOp, File
       2 Scr_FlagOp */
    SCR_OP_PUT_FLAG = 11,
    /* sets or clears (w2) bit w1 of the global flags (w0 0) or of the second flag set; handler File 1 Scr_SetFlag,
       File 2 Scr_SetFlag */
    SCR_OP_SET_FLAG = 12,
    /* ends the routine: the thread moves to the next routine and the interpreter stops for this frame (it stops at
       opcode 13); handler File 1 Scr_NextRoutineAndYield, File 2 Scr_NextRoutineAndYield; agrees with caprado's
       notes */
    SCR_OP_NEXT_ROUTINE_AND_YIELD = 13,
    SCR_OP_CAMERA_ON = 16, /* turns a fixed camera on; handler File 1 Scr_CameraOn, File 2 Scr_CameraOn */
    SCR_OP_CAMERA_OFF = 17, /* turns a fixed camera off; handler File 1 Scr_CameraOff, File 2 Scr_CameraOff */
    /* turns every fixed camera on; handler File 1 Scr_AllCamerasOn, File 2 Scr_AllCamerasOn; agrees with caprado's
       notes */
    SCR_OP_ALL_CAMERAS_ON = 18,
    /* Camera_ForceRoomCamera(w0, w1); handler File 1 Scr_ForceCamera, File 2
       Scr_ForceCamera */
    SCR_OP_FORCE_ROOM_CAMERA = 19,
    /* releases a forced camera; handler File 1 Scr_ReleaseCamera, File 2 Scr_ReleaseCamera */
    SCR_OP_RELEASE_CAMERA = 21,
    /* if-block on the current camera (gRoomCameras.unk3) being w0, against w1; handler File 1 Scr_IfCamera, File 2
       Scr_IfCamera */
    SCR_OP_IF_CAMERA = 23,
    /* selects a room light set; handler File 1 Scr_SelectLightSet, File 2 Scr_SelectLightSetF2 */
    SCR_OP_SELECT_LIGHT_SET = 32,
    SCR_OP_LIGHT_ON = 35, /* turns a light of a room light set on; handler File 1 Scr_LightOn, File 2 Scr_LightOnF2 */
    /* turns a light of a room light set off; handler File 1 Scr_LightOff, File 2 Scr_LightOffF2 */
    SCR_OP_LIGHT_OFF = 36,
    SCR_OP_ALL_LIGHTS_ON = 37, /* turns every light on; handler File 1 Scr_AllLightsOn, File 2 Scr_AllLightsOn */
    /* puts the item back in its place; handler File 1 Scr_RestoreItem, File 2 Scr_RestoreItemF2 */
    SCR_OP_RESTORE_ITEM = 48,
    /* takes the item from its place; handler File 1 Scr_TakeItem, File 2 Scr_TakeItemF2; agrees with caprado's
       notes */
    SCR_OP_TAKE_ITEM = 49,
    SCR_OP_SHOW_ITEM = 50, /* shows the item in its place; handler File 1 Scr_ShowItem, File 2 Scr_ShowItemF2 */
    SCR_OP_MAKE_ITEM_AREA = 51, /* File 1. makes an item area; handler File 1 Scr_PlaceItemAgain */
    /* if-block on ItemPlace_IsTaken(w0); handler File 1 Scr_IfItemTaken, File 2 Scr_IfItemTaken */
    SCR_OP_IF_ITEM_TAKEN = 52,
    /* Item_TakeFromHolder(w0.h); handler File 1 Scr_ItemTakeFromHolder, File 2 Script_TakeItem */
    SCR_OP_TAKE_ITEM_FROM_HOLDER = 53,
    /* if-block comparing an owned item's count with w1 (w2 picks the comparison); handler File 1 Scr_IfItemCount,
       File 2 Scr_IfItemCount */
    SCR_OP_IF_ITEM_COUNT = 54,
    /* ItemPlace_SetGlint(w0.h, w1.b); handler File 1 Scr_ItemPlaceGlint, File 2 Script_SetItemGlint */
    SCR_OP_SET_ITEM_GLINT = 55,
    /* makes item w1.h (count w2.h) for player w0.h and puts it in that player's items (ItemSlot_NewOwned(w0.h,
       ...), then gPlayers[w0.h]); handler File 1 Scr_GiveCharExtraItem, File 2 Scr_GiveItemToPlayer; agrees with
       caprado's notes */
    SCR_OP_GIVE_ITEM_TO_PLAYER = 56,
    /* the same for every active player whose character (0xB98 / 0xBB0) is w0.b; handler File 1
       Scr_GiveKindExtraItem, File 2 Scr_GiveItemToCharacter; agrees with caprado's notes */
    SCR_OP_GIVE_ITEM_TO_CHARACTER = 57,
    /* makes item w1.h (count w2.h) for NPC w0.h and puts it in that NPC's items; handler File 1
       Scr_GiveEnemyExtraItem, File 2 Scr_GiveItemToNpc */
    SCR_OP_GIVE_ITEM_TO_NPC = 58,
    /* selects player w0's attached item when its id is w1; handler File 1 Scr_SelectItemById, File 2
       Scr_SelectItemById */
    SCR_OP_SELECT_ITEM_BY_ID = 59,
    /* selects the attached item of the player of character w0 by type; handler File 1 Scr_SelectItemByType, File 2
       Scr_SelectItemByType */
    SCR_OP_SELECT_ITEM_BY_TYPE = 60,
    /* the NPCs of model w0 hold item w1 when they carry it; handler File 1 script_op_select_npc_item, File 2
       Scr_NpcHoldItem */
    SCR_OP_NPC_HOLD_ITEM = 61,
    /* sets bit w1 of flag row w0 (gRoomState, column 0); handler File 1 Scr_FlagWordSet, File 2 Scr_FlagWordSet;
       agrees with caprado's notes */
    SCR_OP_FLAG_WORD_SET = 64,
    /* clears bit w1 of flag row w0; handler File 1 Scr_FlagWordClear, File 2 Scr_FlagWordClear */
    SCR_OP_FLAG_WORD_CLEAR = 65,
    /* as SCR_OP_FLAG_WORD_SET, telling the other players; handler File 1 Scr_FlagWordSetTold, File 2
       Scr_FlagWordSetTold */
    SCR_OP_FLAG_WORD_SET_TOLD = 66,
    /* as SCR_OP_FLAG_WORD_CLEAR, telling the other players; handler File 1 Scr_FlagWordClearTold, File 2
       Scr_FlagWordClearTold */
    SCR_OP_FLAG_WORD_CLEAR_TOLD = 67,
    /* sets entry w2 (of 8) of an option table to w1 (| 0x8000 with w0) and w3; handler File 1 Scr_SetOption, File 2
       Scr_SetOption */
    SCR_OP_SET_OPTION = 69,
    /* Claim_RequestOrRelease(w0, w1.b, w2); handler File 1 Script_ClaimRequestOrRelease, File 2
       Script_ClaimRequestOrRelease */
    SCR_OP_CLAIM_REQUEST_OR_RELEASE = 70,
    /* File 2. if-block on an event flag picked at random within a mask, against w1; handler File 2 Scr_IfRandomFlag */
    SCR_OP_IF_RANDOM_FLAG = 73,
    /* sets flags on the door zones (kinds 0 and 2) with id w0; handler File 1 Scr_SetZoneFlags, File 2
       Scr_SetZoneFlags */
    SCR_OP_SET_ZONE_FLAGS = 74,
    /* shows a map level; handler File 1 Script_ShowMapLevel, File 2 Scr_ShowMapLevel */
    SCR_OP_SHOW_MAP_LEVEL = 76,
    /* arms the kind 5 zones with id w0 afresh, with w1 and w2; handler File 1 Scr_SetExamine, File 2 Scr_SetExamine */
    SCR_OP_SET_EXAMINE = 85,
    /* turns the kind 5 zones of switch w0 off (Zone_ResetKind5); handler File 1 Scr_ResetExamine, File 2
       Scr_ResetExamine */
    SCR_OP_RESET_EXAMINE = 86,
    /* gRoomVariant[w0] = w1; handler File 1 Script_SetRoomVariant, File 2 Scr_SetRoomVariant; agrees
       with caprado's notes */
    SCR_OP_SET_ROOM_VARIANT = 90,
    /* enables every kind 1 zone with id w0; handler File 1 Script_EnableZone1, File 2 Script_EnableZone1 */
    SCR_OP_ENABLE_KIND1_ZONES = 91,
    /* disables every kind 1 zone with id w0; handler File 1 Script_DisableZone1, File 2 Script_DisableZone1 */
    SCR_OP_DISABLE_KIND1_ZONES = 92,
    /* enables every door zone (kinds 0 and 2) with id w0; handler File 1 func_0065CE50, File 2 func_0065CE50 */
    SCR_OP_ENABLE_DOOR_ZONES = 93,
    /* disables every door zone (kinds 0 and 2) with id w0; handler File 1 func_0065CED0, File 2 func_0065CED0 */
    SCR_OP_DISABLE_DOOR_ZONES = 94,
    /* sets the lock value of the door zones with id w0 to w1; handler File 1 Scr_SetDoorLock, File 2
       Scr_SetDoorLock */
    SCR_OP_SET_DOOR_LOCK = 95,
    /* unless our player is out of the game, sets two end flags and sends our player's final state to the others
       (caprado's notes: ends the scenario); handler File 1 script_op_publish_terminal_actor, File 2
     Script_SendOutLocalPlayer;
       agrees with caprado's notes */
    SCR_OP_END_SCENARIO = 96,
    /* puts player w0 into its final state; handler File 1 Script_ForcePlayerDead, File 2
       Script_KillPlayer */
    SCR_OP_KILL_PLAYER = 97,
    SCR_OP_MESSAGE = 98, /* shows a message (w0 to w4); handler File 1 Scr_Message, File 2 Scr_MessageF2 */
    /* books start point w2 for player w0 (4: ours); w1 0xF0 puts the player there at once, 0xF1 back where its
       action started; handler File 1 script_op_queue_actor_control, File 2 Scr_BookStartPoint; agrees with
       caprado's notes */
    SCR_OP_BOOK_START_POINT = 105,
    /* clears (File 2: marks as used) the four players' start records; handler File 1 Scr_ClearSceneSlots, File 2
       func_0066E940 */
    SCR_OP_CLEAR_START_POINTS = 106,
    /* as SCR_OP_BOOK_START_POINT, and asks for reaction w3; handler File 1 script_op_queue_actor_control_with_mode,
       File 2 Scr_BookStartPointAndReact; agrees with caprado's notes */
    SCR_OP_BOOK_START_POINT_AND_REACT = 108,
    SCR_OP_PLAY_MUSIC = 112, /* plays music w0; handler File 1 Scr_PlayMusic, File 2 Scr_PlayMusic */
    /* stops stream channel 0; handler File 1 script_op_call_1ae190_zero, File 2 script_op_call_1ae190_zero */
    SCR_OP_STOP_STREAM = 113,
    /* plays sound w0 with no position, at a player, or at a given position (w1 picks); handler File 1
       script_op_sound_with_optional_position, File 2 Scr_PlaySound */
    SCR_OP_PLAY_SOUND = 115,
    /* starts a positional sound task at the given position; handler File 1 Script_PlaySoundAtPosition,
       File 2 Script_PlaySoundAtPosition */
    SCR_OP_START_POSITIONAL_SOUND = 116,
    /* File 2. ramps stream channel 0 down to 0 over w0 frames; handler File 2 Scr_FadeOutStream */
    SCR_OP_FADE_OUT_STREAM = 117,
    /* File 2. ramps stream channel 0 up to 0x7F over w0 frames; handler File 2 Scr_FadeInStream */
    SCR_OP_FADE_IN_STREAM = 118,
    /* places NPC model w0 at (0, 0, 0); ids from 200 are the room's own (gRoomNpcIds); handler File 1
       Script_PlaceNpc, File 2 Script_PlaceNpc; agrees with
       caprado's notes */
    SCR_OP_PLACE_NPC_MODEL = 128,
    /* takes NPC model w0 away (Npc_UnplaceModel) and frees its room actor; handler File 1
       script_op_object_release_and_notify, File 2 script_op_object_release_and_notify */
    SCR_OP_UNPLACE_NPC_MODEL = 129,
    /* records the characters nobody plays and remaps the NPC and spawn models that stand for them; handler File 1
       Scr_RemapAbsentChars, File 2 Scr_RemapAbsentChars */
    SCR_OP_REMAP_ABSENT_CHARACTERS = 132,
    /* puts the pair (w1.h, w2.h) in the first free slot of room w0's four NPC slots; handler File 1
       Scr_AddRoomPair, File 2 Scr_AddRoomPair; agrees with caprado's
       notes */
    SCR_OP_ADD_ROOM_NPC = 133,
    /* takes a model out of every scenario's list of NPC models; handler File 1
       script_op_remove_object_pairs_all_rows, File 2 script_op_remove_object_pairs_all_rows */
    SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS = 134,
    /* takes a model out of one scenario's list of NPC models; handler File 1 script_op_remove_object_pairs_row,
       File 2 script_op_remove_object_pairs_row */
    SCR_OP_REMOVE_NPC_MODEL = 135,
    /* places the NPC of model w0 at (w1, w2, w3); handler File 1 Scr_PlaceNpc, File 2 Scr_PlaceNpc */
    SCR_OP_PLACE_NPC = 136,
    /* creates a callback task bound to the room script's model w0; handler File 1 Scr_NewModelCallbackTask, File 2
       Scr_NewModelCallbackTask */
    SCR_OP_NEW_MODEL_CALLBACK_TASK = 147,
    /* starts a room model's turn when a room counter runs out or a flag arrives; handler File 1
       Scr_TriggerRoomModelTurn, File 2 Scr_TriggerRoomModelTurn */
    SCR_OP_TRIGGER_ROOM_MODEL_TURN = 149,
    /* sets bit w0 of the extended flag words (gExtendedFlags); handler File 1 script_op_set_extended_flag_bit, File 2
       Scr_SetEnemyGroupGone */
    SCR_OP_SET_EXTENDED_FLAG_BIT = 164,
    /* clears bit w0 of the extended flag words (gExtendedFlags); handler File 1 script_op_clear_extended_flag_bit, File
       2 script_op_clear_extended_flag_bit; agrees with caprado's notes */
    SCR_OP_CLEAR_EXTENDED_FLAG_BIT = 165,
    /* Room_StartEffectSet(w0): starts one of its two scene effects; handler File 1
       script_op_call_scene_parameter_577ab0,
       File 2 Scr_StartEffect */
    SCR_OP_START_EFFECT = 166,
    SCR_OP_END_EFFECTS = 167, /* File 2. ends the effects that have flag 0x20000; handler File 2 Scr_EndEffects */
    /* clears the hide bit (0x80) of room part w0 (through the script's 32-entry table); handler File 1
       script_op_clear_actor_mapping_flag80, File 2 func_0066FC50 */
    SCR_OP_SHOW_ROOM_PART = 176,
    /* sets the hide bit (0x80) of room part w0 (through the script's 32-entry table); handler File 1
       Scr_HideRoomPart, File 2 func_0066FC90 */
    SCR_OP_HIDE_ROOM_PART = 177,
    /* if-block on bit w1 of flag row w0 against w2; handler File 1 script_op_condition_strided_halfword, File 2
       func_0066FFF0 */
    SCR_OP_IF_FLAG_WORD = 184,
    /* enables a room grid object and rebuilds the room's collision; handler File 1
       Script_EnableGrid, File 2 Scr_EnableGridPart */
    SCR_OP_ENABLE_GRID_PART = 192,
    /* disables a room grid object; handler File 1 Script_DisableGrid, File 2 Scr_DisableGridPart */
    SCR_OP_DISABLE_GRID_PART = 193,
    /* if-block on the room object of id w0 existing with w1 as its unk2; handler File 1
       script_op_condition_mapped_resource_type, File 2 Scr_IfRoomPart */
    SCR_OP_IF_ROOM_PART = 194,
    /* moves the grid object with the given id to a cell of the room; handler File 1 script_op_set_grid_object_pos,
       File 2 script_op_set_grid_object_pos */
    SCR_OP_MOVE_GRID_PART = 196,
    /* sets flag 0x10 on the active room object with id w0; handler File 1 script_op_set_resource_flag10, File 2
       Script_SetGridFlag10 */
    SCR_OP_SET_ROOM_OBJECT_FLAG_10 = 197,
    /* clears flag 0x10 on the active room object with id w0; handler File 1 script_op_clear_resource_flag10, File 2
       Script_ClearGridFlag10 */
    SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10 = 198,
    /* sets flag 0x20 on the active room object with id w0; handler File 1 script_op_set_resource_flag20, File 2
       Script_SetGridFlag20 */
    SCR_OP_SET_ROOM_OBJECT_FLAG_20 = 199,
    /* File 2. sets flag 0x40 on the active room object with id w0; handler File 2 Script_SetGridFlag40 */
    SCR_OP_SET_ROOM_OBJECT_FLAG_40 = 200,
    /* File 2. clears flag 0x40 on the active room object with id w0; handler File 2 Script_ClearGridFlag40 */
    SCR_OP_CLEAR_ROOM_OBJECT_FLAG_40 = 201,
    /* starts job w1 (kind w0) running the room's function with w2 to w6, unless it runs; handler File 1
       Scr_StartEvent, File 2 Scr_StartEvent */
    SCR_OP_START_EVENT = 208,
    SCR_OP_SETUP_EVENT = 209, /* sets up a room event job; handler File 1 Scr_SetupEvent, File 2 Scr_SetupEvent */
    /* else: reached from the true branch, skips to the matching end if; handler File 1 Scr_Else, File 2 Scr_Else */
    SCR_OP_ELSE = 228,
    /* end of an if-block; handler File 1 Scr_EndIf, File 2 Scr_EndIfF2; agrees with caprado's notes */
    SCR_OP_END_IF = 229,
    /* if-block on bit w0 of the global flags against w1; handler File 1 Scr_IfFlagB, File 2 Scr_IfFlagB; agrees
       with caprado's notes */
    SCR_OP_IF_GLOBAL_FLAG = 230,
    /* sets event flag w0 once the kind 3 zone with that id holds every player (w1 0) or none (w1 1); handler File 1
       Scr_SetFlagByZone, File 2 Scr_SetFlagByZone */
    SCR_OP_SET_FLAG_BY_ZONE = 231,
    /* stores a value in counter n of our player (offline) or of player 0 (online); handler File 1
       script_op_store_session_counter, File 2 script_op_store_session_counter */
    SCR_OP_SET_PLAYER_COUNTER = 232,
    /* if-block on character w0 being (w1 1) or not being (0) one of the players; handler File 1 Scr_IfKindInGame,
       File 2 Scr_IfKindInGame */
    SCR_OP_IF_CHARACTER_IN_GAME = 234,
    /* raises event flag w2 when a player's character record matches w0 and w1; handler File 1
       script_op_set_flag_on_actor_pair_match, File 2 Scr_FlagIfCharacterIn */
    SCR_OP_FLAG_IF_CHARACTER_IN = 235,
    /* if-block on event flag w0 being set while its global flag bit is clear, against w1; handler File 1
       Scr_IfFlagAB, File 2 Scr_IfFlagAB */
    SCR_OP_IF_EVENT_FLAG_ONLY = 236,
    /* if-block on a pair of flag sets (w1 picks the combination); handler File 1 Scr_IfFlagPair, File 2
       Scr_IfFlagPair; agrees with caprado's notes */
    SCR_OP_IF_FLAG_PAIR = 237,
    /* if-block comparing the difficulty with w0.b by w1.b (==, !=, >=, <=, >, <); handler File 1 Scr_IfDifficulty,
       File 2 Scr_IfDifficulty; agrees with caprado's notes */
    SCR_OP_IF_DIFFICULTY = 238,
    /* clears one bit of the upper scene render mask; handler File 1 script_op_word_adapter_5dcb60, File 2
       func_00671410 */
    SCR_OP_CLEAR_RENDER_MASK_BIT = 240,
    /* sets one bit of the upper scene render mask; handler File 1 script_op_word_adapter_5dcb90, File 2
       f2_func_00671430 */
    SCR_OP_SET_RENDER_MASK_BIT = 241,
    /* room counter [w0][w1] = entry w2 of the difficulty's table (below 100) or of the script's own table; handler
       File 1 Scr_SetCounterByDifficulty, File 2 Scr_SetCounterByDifficulty; agrees with caprado's notes */
    SCR_OP_SET_ROOM_COUNTER = 242,
    /* sets bit w1 in column 5 of flag row w0 (gRoomState); handler File 1 script_op_set_strided_halfword_bank, File
       2 script_op_set_strided_halfword_bank; agrees with caprado's notes */
    SCR_OP_SET_FLAG_ROW_BIT = 244,
    /* clears bit w1 in column 5 of flag row w0; handler File 1 Script_ClearRowBit, File 2
       Script_ClearRowBit */
    SCR_OP_CLEAR_FLAG_ROW_BIT = 245,
    /* File 2. sets two values on the door zone with id w0; handler File 2 Scr_SetDoorZone */
    SCR_OP_SET_DOOR_ZONE = 248,
    /* has our character react with reaction w0; handler File 1 script_op_queue_selected_actor_request, File 2
       Scr_MakeCharacterReact */
    SCR_OP_MAKE_CHARACTER_REACT = 256,
    /* enables every zone with id w0 and second id w1; handler File 1 Script_EnableZoneByIds, File
       2 Script_EnableZoneByIds */
    SCR_OP_ENABLE_ZONES = 257,
    /* arms the zones of kind w0 picked by id w1 (and w2 for kinds 2 and 3); handler File 1
       script_op_enable_typed_linked_records, File 2 script_op_enable_typed_linked_records */
    SCR_OP_ARM_ZONES_OF_KIND = 260,
    /* disarms the zones of kind w0 picked by id w1 (and w2 for kinds 2 and 3); handler File 1
       script_op_disable_typed_linked_records, File 2 script_op_disable_typed_linked_records */
    SCR_OP_DISARM_ZONES_OF_KIND = 261,
    /* sets where player w0 (4: ours) stands to go through a door, and its heading; handler File 1
       script_op_set_actor_target_transform, File 2 Scr_SetDoorStandPoint */
    SCR_OP_SET_DOOR_STAND_POINT = 262,
    /* gives our character flag 0x400 and closes the game's menus; handler File 1
       script_op_set_selected_actor_flag400, File 2 Scr_CloseMenus */
    SCR_OP_CLOSE_MENUS = 264,
    SCR_OP_SET_VAR = 272, /* script variable w0 = w1; handler File 1 Scr_SetVar, File 2 Scr_SetVar */
    /* adds w1 to counter w0; handler File 1 script_op_add_counter_four, File 2 script_op_add_counter_four */
    SCR_OP_ADD_COUNTER = 273,
    /* subtracts w1 from counter w0; handler File 1 script_op_subtract_counter_four, File 2
       script_op_subtract_counter_four */
    SCR_OP_SUBTRACT_COUNTER = 274,
    /* if-block comparing counter w0 with a value (unsigned); handler File 1 script_op_if_counter_unsigned_compare,
       File 2 script_op_if_counter_unsigned_compare */
    SCR_OP_IF_COUNTER = 275,
    SCR_OP_CLEAR_VARS = 276, /* clears the script variables; handler File 1 Scr_ClearVars, File 2 Scr_ClearVars */
    SCR_OP_CLEAR_FACTS = 279, /* File 2. clears the four fact words at 0x491188; handler File 2 Scr_ClearFacts */
    /* File 2. sets the id of the item picked last; handler File 2 Scr_SetLastPickedItem */
    SCR_OP_SET_LAST_PICKED_ITEM = 280,
    SCR_OP_TIMER_ON = 288, /* starts timer w0; handler File 1 Scr_TimerOn, File 2 Scr_TimerOn */
    SCR_OP_TIMER_OFF = 289, /* stops timer w0; handler File 1 Scr_TimerOff, File 2 Scr_TimerOff */
    /* File 2. if-block on timer w0's running bit against w1; handler File 2 Scr_IfTimerRunning */
    SCR_OP_IF_TIMER_RUNNING = 291,
    /* shows a text message for 60 frames; handler File 1 Script_ShowTimedText, File 2
       Script_ShowTimedText */
    SCR_OP_SHOW_TEXT = 306,
    /* draws the MM:SS:CC countdown of a timer; handler File 1 ScriptOp_DrawTickTimer, File 2 ScriptOp_DrawTickTimer */
    SCR_OP_DRAW_TICK_TIMER = 307,
    /* if-block on character w0 (4: ours) being or not being (w2) player w1, and alive; handler File 1
       Scr_IfPlayerInRoom, File 2 Scr_IfPlayerInRoom */
    SCR_OP_IF_PLAYER_IN_ROOM = 336,
    /* if-block on every player in the game being (w1 1) or not being (0) in room w0; false when nobody is left;
       handler File 1 Scr_IfAllPlayersInRoom, File 2 Scr_IfAllPlayersInRoom */
    SCR_OP_IF_ALL_PLAYERS_IN_ROOM = 337,
    /* if-block: with w0 1 it runs when no player is out of the game, with w0 0 when some player is; handler File 1
       script_op_if_any_player_out_of_game, File 2 Scr_IfAllPlayersIn */
    SCR_OP_IF_NOBODY_OUT = 338,
    /* if-block comparing a number of players (in a room in File 1, with an id in File 2) with a wanted number;
       handler File 1 Scr_IfPlayerCountInRoom, File 2 Scr_IfPlayerCount */
    SCR_OP_IF_PLAYER_COUNT = 339,
    /* if-block on our character being (w1 1) or not being (0) w0; handler File 1 Scr_IfOurKind, File 2
       Scr_IfOurKind */
    SCR_OP_IF_OUR_CHARACTER = 341,
    /* if-block on a player passing test w2 with value w3 (File 2 adds test 8); handler File 1 Scr_IfPlayerTest,
       File 2 Scr_IfPlayerTestF2 */
    SCR_OP_IF_PLAYER_TEST = 342,
    /* arms kind 12 zone w0 and raises a flag when the chosen player stands in it; handler File 1
       Scr_SetFlagWhenInZone, File 2 Scr_SetFlagWhenInZone */
    SCR_OP_SET_FLAG_WHEN_IN_ZONE = 343,
    /* File 2. opens an if-block that always passes (only counts the depth); handler File 2 Script_EnterAlwaysTrueIf */
    SCR_OP_IF_TRUE = 344,
    SCR_OP_IF_NPC_ANSWER = 346, /* File 2. if-block on an NPC's answer; handler File 2 Scr_IfNpcAnswer */
    /* File 2. moves the enemy of set bytes w0, w1 to the position from w2 on, heading w5; handler File 2
       Scr_MoveEnemy */
    SCR_OP_MOVE_ENEMY = 352,
    /* sets bit w0 of the enemy group set (gEnemyGroupsGone): that group is gone; handler File 1 Scr_SetEnemyGroupGone,
       File 2 Script_SetBit; agrees with caprado's notes */
    SCR_OP_SET_ENEMY_GROUP_GONE = 356,
    /* clears bit w0 of the enemy group set and queues its roaming enemies to come back; handler File 1
       Scr_ReleaseEnemyGroup, File 2 Scr_ReleaseEnemyGroup; agrees with caprado's notes */
    SCR_OP_BRING_BACK_ENEMY_GROUP = 357,
    /* raises a flag when the enemies of scene flag w3 are in a zone; handler File 1 Scr_SetFlagWhenEnemiesInZone,
       File 2 Scr_SetFlagWhenEnemiesInZone */
    SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE = 359,
    /* sets how many of item w0 are left to w1, at most a full stack; handler File 1
       script_op_set_item_count_capped, File 2 Script_SetItemCount */
    SCR_OP_SET_ITEM_COUNT = 368,
    /* raises or clears flag w1 by whether our player holds item w0; handler File 1 Scr_SetFlagIfHasItem, File 2
       Scr_FlagIfHoldingItem */
    SCR_OP_FLAG_IF_HOLDING_ITEM = 370,
    /* File 2. if-block on item w1 lying in room w0 (w2 0: on none lying there); handler File 2 Scr_IfItemInRoom */
    SCR_OP_IF_ITEM_IN_ROOM = 376,
    /* File 2. takes item w1 from player w0's inventory (4: ours); handler File 2 Script_RemoveItemFromPlayer */
    SCR_OP_TAKE_ITEM_FROM_PLAYER = 377,
    /* if-block on is_session_offline: w0 0 runs the block in single play only, 1 only online; handler File 1
       Scr_IfOffline, File 2 Scr_IfOffline; agrees with caprado's
       notes */
    SCR_OP_IF_PLAY_MODE = 384,
#ifdef VERSION_F1
    /* File 1. starts our timer w0 (w1 frames, w2 what for) unless it runs; handler File 1 Scr_StartTimer */
    SCR_OP_START_TIMER = 5
#else
    SCR_OP_IF_COIN_TOSS = 5 /* File 2. if-block on a coin toss from random stream w0; handler File 2 Scr_IfCoinToss */
#endif
};

/* Not named yet: leads, to be proven before anyone uses them.
   20 SCR_OP_IF_CAMERA_MODE_4? if-block on gRoomCameras.unk25 != 4 against w0 (what mode 4 is is not known); handler
     File 1 Scr_IfCameraKind4, File 2 Scr_IfCameraKind4
   71 SCR_OP_IF_CLAIM_SLOT? if-block on classify_timed_claim_slot_against_local(w0) against w1 (what the claim slots
     are for is not known); handler File 1 script_op_condition_predicate_nonzero, File 2
     script_op_condition_predicate_nonzero
   72 SCR_OP_IF_CLAIM_SLOT_STATE_1? if-block on a timed claim slot's state being 1; handler File 1
     script_op_condition_predicate_equals_one, File 2 script_op_condition_predicate_equals_one
   100 SCR_OP_SET_PLAYERS_BYTE_549? sets a byte of every player actor (File 1: 0x54D; File 2's C says unk54D, caprado's
     notes say +0x549) to w0.b; handler File 2 Script_SetAllPlayersForm; agrees with caprado's notes
   103 SCR_OP_CONSUME_START_POSITION? sets the first byte of player w0.b's row of the three-byte table at 0x4900F0 to
     0xFF, unless it is 0; handler File 2 func_0066E730; agrees with caprado's notes
   139 SCR_OP_SPAWN_NPC? Npc_FindRecord(w0.h, -1, 0x40000008); caprado's notes: spawns an NPC with location -1; handler
     File 1 Scr_NpcFindB, File 2 Scr_NpcFindB; agrees with caprado's notes
   141 SCR_OP_MOVE_NPC? Npc_PlaceModelVariant for NPC w0 with w1; caprado's notes: moves an NPC to a location; handler
     File 2
     func_0066EF40; agrees with caprado's notes
   168 SCR_OP_SET_FOUR_FLOATS? when w0 is 1, stores w1 to w4 divided by 1000 as four floats and starts the effect for
     each fixed actor; handler File 1 script_op_set_scaled_parameters, File 2 script_op_set_scaled_parameters; agrees
     with caprado's notes
   178 SCR_OP_SHOW_ROOM_PART_B? as SCR_OP_SHOW_ROOM_PART, through the script's 16-entry table; handler File 1
     script_op_clear_alternate_actor_mapping, File 2 func_0066FCD0
   179 SCR_OP_HIDE_ROOM_PART_B? as SCR_OP_HIDE_ROOM_PART, through the script's 16-entry table; handler File 1
     script_op_set_alternate_actor_mapping, File 2 func_0066FD10 */

#endif
