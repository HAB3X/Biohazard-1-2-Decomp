# Script opcodes

**What this is:** every instruction of the room event scripts (`.evb` files) that the two games know: its number, its
name in `include/enums/script_op.h`, which game has it, what it reads, what it does and the function that runs it.
Made from our matched C, the two games' handler tables and the scripts on both discs. Leads and unknowns say so.

## How a script runs

- A script is an array of 32-bit words. In an instruction word the low 24 bits are the **opcode** and the top byte is
  the instruction's length as a power of two in words: 0 means 1 word (the opcode alone), 1 means 2 words, 2 means 4,
  3 means 8 (`SCRIPT_LEN` in `include/script.h`). The words after the opcode are the instruction's **arguments**.
- The interpreter (`Script_RunThread`, src/game/scripts/scripts_room_script_load.c) looks the opcode up in the handler
  table `gScriptOpHandlers` (432 rows; File 1 at 0x6E3870, File 2 at 0x725540 in GAME.BIN) and calls the handler with a
  pointer to the first argument word. The handler returns 0 to go on to the next instruction, 1 when it set the program
  counter itself, or 2 when it jumped (the interpreter reads the instruction at the new place).
- The interpreter stops for this frame after opcode 10 (`SCR_OP_LOOP_BACK_AND_YIELD`) and opcode 13
  (`SCR_OP_NEXT_ROUTINE_AND_YIELD`), and when `SCR_OP_SLEEP` has set a wait.
- An **if-block** instruction (the opcodes listed in `gScriptIfOpcodes`, marked "if" below) counts a level and, when false,
  skips to the matching `SCR_OP_ELSE` (228) or `SCR_OP_END_IF` (229) (`Script_SkipFalseIf`).
- Unused rows of both tables point at a handler that does nothing (`Scr_Nop`, File 2 `Scr_NopF2`): 199 rows are unused
  in both games.

### The per-player table (single play)

When `is_session_offline()` returns 1, the interpreter hands the thread to `Script_RunForAllPlayers`, which runs thread 1 once for
every player (as that player) through a second table, `gScriptOpHandlersPerPlayer` (File 1 0x708490, File 2 0x74CCE0): 432 rows of 8
bytes, a handler and three skip flags (`NetOp` in src/game/scripts/scripts_room_script_online.c). The flags say when the
instruction is skipped: **others** (while running as another player), **guests** (for players 2 and up), **self**
(while running as ourselves). In about 40 rows the per-player table calls its own handler (column "Per player").
caprado's notes call this table "the single-play variant".

## Reading the table

- **Op**: the opcode, decimal and hex. **Name**: the enum name; a name with `?` is a lead (in the header as a comment
  only, not usable yet); "unknown" means nobody has worked out what it is for.
- **Games**: `Both games`; `File 1 only` or `File 2 only` (the other game's row is unused); `Both games (own copies)`
  (each game has its own handler, doing the same thing); `Both games, different instructions` (the number means
  different things in the two games).
- **Reads**: the argument words the handler reads, from its C: `w0` is the first word after the opcode, `w1` the second;
  `w1.h` and `w1.b` are the halfword and the byte at the start of word 1. "none" means it reads none. File 2's reading
  follows after "/" when it differs.
- **Length on disc**: the lengths (in words, opcode included) with which the instruction occurs in the room scripts on
  the disc, and how often (File 1 / File 2; the `.evb` files of every scenario on each disc). Empty when no shipped
  room script uses it (many are used only by the scripts in the `.sgl` files or by none).
- **Handler**: the function each game's table names (File 1 / File 2).

| Op | Name | Games | Reads | What it does | Length on disc (uses) | Handler | Per player |
|---|---|---|---|---|---|---|---|
| 1 (0x1) | `SCR_OP_LOOP_START` | Both games | none | records the next instruction as the thread's loop point | 1 (5) / 1 (12) | `Scr_LoopStart` |  |
| 2 (0x2) | `SCR_OP_LOOP_BACK` | Both games (own copies) | none | sets the pc to the loop point (returns 1) |  | `Scr_LoopBack` / `Scr_LoopBackF2` |  |
| 3 (0x3) | `SCR_OP_SKIP` | Both games | w0 | moves the pc forward w0 instructions |  | `Scr_Skip` |  |
| 4 (0x4) | `SCR_OP_SLEEP` | Both games | w0 | the thread waits w0 frames |  | `Scr_Sleep` |  |
| 5 (0x5) | File 1 `SCR_OP_START_TIMER`; File 2 `SCR_OP_IF_COIN_TOSS` | Both games, different instructions | w0, w1, w2 / w0, w1 | (if) File 1: starts our timer w0 (w1 frames, w2 what for) unless it runs. File 2: if-block on a coin toss from random stream w0 | - / 4 (1) | `Scr_StartTimer` / `Scr_IfCoinToss` | `Scr_Nop` / - |
| 6 (0x6) | `SCR_OP_STOP_TIMER` | File 1 only | w0 | stops our timer w0 |  | `Scr_StopTimer` / - | `Scr_Nop` |
| 7 (0x7) | `SCR_OP_NEXT_ROUTINE` | Both games (own copies) | none | moves the thread on to the next routine of the script |  | `Scr_NextRoutine` / `Script_NextRoutine` |  |
| 8 (0x8) | `SCR_OP_IF_EVENT_FLAG` | Both games | w0, w1 | (if) if-block on event flag w0 against w1 | 4 (33) / 4 (20) | `Scr_IfEventFlag` |  |
| 10 (0xA) | `SCR_OP_LOOP_BACK_AND_YIELD` | Both games (own copies) | none | sets the pc to the loop point; the interpreter then ends this frame's run (it stops at opcode 10) | 1 (5) / 1 (12) | `Scr_LoopBackAndYield` / `Scr_LoopBackAndYieldF2` |  |
| 11 (0xB) | `SCR_OP_PUT_FLAG` | Both games | w0, w1, w2 | w0 picks the flag set (0 ours, 1 a scene bit, 2 the scenario's) for flag w1 | 4 (291) / 4 (192) | `Scr_FlagOp` | `script_op_route_global`, skipped for others, self |
| 12 (0xC) | `SCR_OP_SET_FLAG` | Both games | w0, w1, w2 | sets or clears (w2) bit w1 of the global flags (w0 0) or of the second flag set | 4 (452) / 4 (309) | `Scr_SetFlag` | `script_op_route_second_context`, skipped for others, self |
| 13 (0xD) | `SCR_OP_NEXT_ROUTINE_AND_YIELD` | Both games | none | ends the routine: the thread moves to the next routine and the interpreter stops for this frame (it stops at opcode 13) | 1 (10) / 1 (24) | `Scr_NextRoutineAndYield` |  |
| 16 (0x10) | `SCR_OP_CAMERA_ON` | Both games | w0 | turns a fixed camera on |  | `Scr_CameraOn` | skipped for others, guests, self |
| 17 (0x11) | `SCR_OP_CAMERA_OFF` | Both games | w0 | turns a fixed camera off |  | `Scr_CameraOff` | skipped for others, guests, self |
| 18 (0x12) | `SCR_OP_ALL_CAMERAS_ON` | Both games | none | turns every fixed camera on |  | `Scr_AllCamerasOn` | skipped for others, guests, self |
| 19 (0x13) | `SCR_OP_FORCE_ROOM_CAMERA` | Both games | w0, w1 | Camera_ForceRoomCamera(w0, w1) | 4 (1) / - | `Scr_ForceCamera` | skipped for others, guests, self |
| 20 (0x14) | `SCR_OP_IF_CAMERA_MODE_4`? | Both games | w0 | (if) if-block on gRoomCameras.unk25 != 4 against w0 (what mode 4 is is not known) |  | `Scr_IfCameraKind4` | skipped for others, guests, self |
| 21 (0x15) | `SCR_OP_RELEASE_CAMERA` | Both games | w0.b | releases a forced camera |  | `Scr_ReleaseCamera` | skipped for others, guests, self |
| 22 (0x16) | unknown | Both games (own copies) | w0, w1, w2, w3 / w0.b, w1.h, w2.h, w3 | File 1: args[3] is a percentage File 2: Script op: runs func_00595390 with the op's three values and its strength, given in hundredths, in mode 0. |  | `Scr_CameraView` / `func_0066C950` | skipped for others, guests, self |
| 23 (0x17) | `SCR_OP_IF_CAMERA` | Both games | w0, w1 | (if) if-block on the current camera (gRoomCameras.unk3) being w0, against w1 | 4 (1) / - | `Scr_IfCamera` | skipped for others, self |
| 24 (0x18) | unknown | File 2 only | w0.b, w1.h, w2.h, w3 | Script op: the same as func_0066C950 in mode 1. |  | - / `func_0066CA50` | skipped for others, guests, self |
| 32 (0x20) | `SCR_OP_SELECT_LIGHT_SET` | Both games (own copies) | w0.b | selects a room light set |  | `Scr_SelectLightSet` / `Scr_SelectLightSetF2` | skipped for others, guests, self |
| 35 (0x23) | `SCR_OP_LIGHT_ON` | Both games (own copies) | w0.b | turns a light of a room light set on |  | `Scr_LightOn` / `Scr_LightOnF2` | skipped for others, guests, self |
| 36 (0x24) | `SCR_OP_LIGHT_OFF` | Both games (own copies) | w0.b | turns a light of a room light set off |  | `Scr_LightOff` / `Scr_LightOffF2` | skipped for others, guests, self |
| 37 (0x25) | `SCR_OP_ALL_LIGHTS_ON` | Both games | none | turns every light on |  | `Scr_AllLightsOn` | skipped for others, guests, self |
| 48 (0x30) | `SCR_OP_RESTORE_ITEM` | Both games (own copies) | w0.h | puts the item back in its place | 2 (85) / 2 (109) | `Scr_RestoreItem` / `Scr_RestoreItemF2` | skipped for others, guests, self |
| 49 (0x31) | `SCR_OP_TAKE_ITEM` | Both games (own copies) | w0.h | takes the item from its place | 2 (111) / 2 (180) | `Scr_TakeItem` / `Scr_TakeItemF2` | skipped for others, guests, self |
| 50 (0x32) | `SCR_OP_SHOW_ITEM` | Both games (own copies) | w0.h | shows the item in its place | 2 (4) / - | `Scr_ShowItem` / `Scr_ShowItemF2` | skipped for others, guests, self |
| 51 (0x33) | `SCR_OP_MAKE_ITEM_AREA` | Both games (own copies) | w0.h | makes an item area |  | `Scr_PlaceItemAgain` / `Scr_PlaceItemAgainF2` | skipped for others, guests, self |
| 52 (0x34) | `SCR_OP_IF_ITEM_TAKEN` | Both games | w0.h | (if) if-block on ItemPlace_IsTaken(w0) |  | `Scr_IfItemTaken` | skipped for others, guests, self |
| 53 (0x35) | `SCR_OP_TAKE_ITEM_FROM_HOLDER` | Both games (own copies) | w0.h | Item_TakeFromHolder(w0.h) |  | `Scr_ItemTakeFromHolder` / `Script_TakeItem` | skipped for others, guests, self |
| 54 (0x36) | `SCR_OP_IF_ITEM_COUNT` | Both games | w0.h, w1.h, w2.h | (if) if-block comparing an owned item's count with w1 (w2 picks the comparison) |  | `Scr_IfItemCount` | skipped for others, guests, self |
| 55 (0x37) | `SCR_OP_SET_ITEM_GLINT` | Both games (own copies) | w0, w1 / w0.h, w1.b | ItemPlace_SetGlint(w0.h, w1.b) | 4 (335) / 4 (311) | `Scr_ItemPlaceGlint` / `Script_SetItemGlint` | skipped for others, guests, self |
| 56 (0x38) | `SCR_OP_GIVE_ITEM_TO_PLAYER` | Both games (own copies) | w0.h, w1.h, w2.h | makes item w1.h (count w2.h) for player w0.h and puts it in that player's items (ItemSlot_NewOwned(w0.h, ...), then gPlayers[w0.h]) | - / 4 (7) | `Scr_GiveCharExtraItem` / `Scr_GiveItemToPlayer` | skipped for others, guests, self |
| 57 (0x39) | `SCR_OP_GIVE_ITEM_TO_CHARACTER` | Both games (own copies) | w0.b, w1.h, w2.h / w0.h, w1.h, w2.h | the same for every active player whose character (0xB98 / 0xBB0) is w0.b | 4 (80) / 4 (193) | `Scr_GiveKindExtraItem` / `Scr_GiveItemToCharacter` | skipped for others, guests, self |
| 58 (0x3A) | `SCR_OP_GIVE_ITEM_TO_NPC` | Both games (own copies) | w0.h, w1.h, w2.h / w0.h, w1.h, w2.h, w3.h | makes item w1.h (count w2.h) for NPC w0.h and puts it in that NPC's items | 4 (3) / 8 (10) | `Scr_GiveEnemyExtraItem` / `Scr_GiveItemToNpc` | skipped for others, guests, self |
| 59 (0x3B) | `SCR_OP_SELECT_ITEM_BY_ID` | Both games | w0.b, w1.h | selects player w0's attached item when its id is w1 |  | `Scr_SelectItemById` | skipped for others, guests, self |
| 60 (0x3C) | `SCR_OP_SELECT_ITEM_BY_TYPE` | Both games | w0.b, w1.h | selects the attached item of the player of character w0 by type |  | `Scr_SelectItemByType` | skipped for others, guests, self |
| 61 (0x3D) | `SCR_OP_NPC_HOLD_ITEM` | Both games (own copies) | w0.b, w1.h / w0.b, w1.h, w2.b | the NPCs of model w0 hold item w1 when they carry it | 4 (1) / 4 (4) | `script_op_select_npc_item` / `Scr_NpcHoldItem` | skipped for others, guests, self |
| 62 (0x3E) | unknown | Both games (own copies) | w0.h, w1.h, w2.h, w3.h | File 1: returns 0. File 2: Script command: finds the live kind 0x80 node with the given key and sets its mode to 1 with three values; returns 0. |  | `script_op_set_matching_resource_triplet` / `func_0066D4F0` | skipped for others, guests, self |
| 63 (0x3F) | unknown | Both games (own copies) | w0.h, w1.h, w2.h, w3.h | File 1: returns 0. File 2: Script command: finds the live kind 0x80 node with the given key and sets its mode to 2 with three values; returns 0. |  | `script_op_set_matching_resource_two` / `func_0066D590` | skipped for others, guests, self |
| 64 (0x40) | `SCR_OP_FLAG_WORD_SET` | Both games | w0, w1 | sets bit w1 of flag row w0 (gRoomState, column 0) | 4 (58) / 4 (177) | `Scr_FlagWordSet` | skipped for guests |
| 65 (0x41) | `SCR_OP_FLAG_WORD_CLEAR` | Both games | w0, w1 | clears bit w1 of flag row w0 | 4 (43) / 4 (20) | `Scr_FlagWordClear` | skipped for guests |
| 66 (0x42) | `SCR_OP_FLAG_WORD_SET_TOLD` | Both games | w0, w1 | as SCR_OP_FLAG_WORD_SET, telling the other players |  | `Scr_FlagWordSetTold` | skipped for guests |
| 67 (0x43) | `SCR_OP_FLAG_WORD_CLEAR_TOLD` | Both games | w0, w1 | as SCR_OP_FLAG_WORD_CLEAR, telling the other players | 4 (3) / - | `Scr_FlagWordClearTold` | skipped for guests |
| 68 (0x44) | unknown | Both games (own copies) | w0 | Script command: sets a flag in the bounded byte bank. |  | `script_op_flag_value_adapter` / `Script_SetFlag` | skipped for guests |
| 69 (0x45) | `SCR_OP_SET_OPTION` | Both games | w0, w1, w2, w3 | sets entry w2 (of 8) of an option table to w1 (\| 0x8000 with w0) and w3 | 8 (57) / 8 (28) | `Scr_SetOption` | skipped for others, guests, self |
| 70 (0x46) | `SCR_OP_CLAIM_REQUEST_OR_RELEASE` | Both games | w0, w1.b, w2 | Claim_RequestOrRelease(w0, w1.b, w2) |  | `Script_ClaimRequestOrRelease` | skipped for others, guests, self |
| 71 (0x47) | `SCR_OP_IF_CLAIM_SLOT`? | Both games | w0, w1 | (if) if-block on classify_timed_claim_slot_against_local(w0) against w1 (what the claim slots are for is not known) |  | `script_op_condition_predicate_nonzero` | skipped for others, guests, self |
| 72 (0x48) | `SCR_OP_IF_CLAIM_SLOT_STATE_1`? | Both games | w0, w1 | (if) if-block on a timed claim slot's state being 1 |  | `script_op_condition_predicate_equals_one` | skipped for others, guests, self |
| 73 (0x49) | `SCR_OP_IF_RANDOM_FLAG` | Both games (own copies) | w0, w1 | (if) if-block on an event flag picked at random within a mask, against w1 | - / 4 (3) | `script_op_condition_byte_flag_bank` / `Scr_IfRandomFlag` | skipped for others, guests, self |
| 74 (0x4A) | `SCR_OP_SET_ZONE_FLAGS` | Both games | w0, w1, w2 | sets flags on the door zones (kinds 0 and 2) with id w0 |  | `Scr_SetZoneFlags` | skipped for others, guests, self |
| 75 (0x4B) | unknown | Both games | w0, w1, w2 | Script command: sets a packed parameter on every kind 1 zone record with the given id; returns 0. |  | `script_op_set_type_one_packed_parameter` | skipped for others, guests, self |
| 76 (0x4C) | `SCR_OP_SHOW_MAP_LEVEL` | Both games (own copies) | w0 | shows a map level | 2 (3) / 2 (6) | `Script_ShowMapLevel` / `Scr_ShowMapLevel` | skipped for guests |
| 77 (0x4D) | unknown | Both games | w0, w1 | (if) returns 2 when it skips. |  | `Script_IfGlobalMaskBit` | skipped for guests |
| 78 (0x4E) | unknown | File 2 only | w0 | Script op: sets bit args[0] in the 12-byte row of D_0048AFB2 for the current area. |  | - / `Script_SetRoomBit` | skipped for guests |
| 80 (0x50) | unknown | Both games | w0, w1, w2 | Script command: sets a word on every kind 0 zone record (and the kind 2 ones with the given sub-id) with the given id; returns 0. |  | `Script_SetDoorValue` | `ScriptOp_SetZoneValue`, skipped for guests |
| 81 (0x51) | unknown | Both games | w0, w1 | Script command: sets a halfword on every kind 1 zone record with the given id; returns 0. |  | `Script_SetZone1Value` | skipped for others, guests, self |
| 82 (0x52) | unknown | Both games | w0, w1 | Script command: the same for second ids 0 and 2, and a word at 0x64 of 0; returns 0. |  | `Script_EnableZonesGroupA` | `func_006CDC00`, skipped for guests |
| 83 (0x53) | unknown | Both games | w0 | Script command: disables the kind 3 zones with the given id and second id 0 or 2, and the kind 4 ones whose word at 0x64 is 0; returns 0. | 2 (9) / - | `Script_DisableZonesGroupA` | `func_006CDD80`, skipped for guests |
| 84 (0x54) | unknown | Both games | w0, w1, w2 | Script command: sets a value and a byte on every kind 0 zone record with the given id; returns 0. |  | `Script_SetDoorValueAndByte` | `script_op_set_zone_value`, skipped for guests |
| 85 (0x55) | `SCR_OP_SET_EXAMINE` | Both games | w0, w1, w2 | arms the kind 5 zones with id w0 afresh, with w1 and w2 |  | `Scr_SetExamine` | skipped for others, guests, self |
| 86 (0x56) | `SCR_OP_RESET_EXAMINE` | Both games | w0 | turns the kind 5 zones of switch w0 off (Zone_ResetKind5) |  | `Scr_ResetExamine` | skipped for others, guests, self |
| 87 (0x57) | unknown | Both games | w0, w1, w2, w3 | Script op: restarts every type 5 zone with the given id and sets its on flag and three parameters. |  | `script_op_restart_kind5_zone` | skipped for others, guests, self |
| 88 (0x58) | unknown | Both games | w0, w1 | Script command: enables the kind 3 zones with the given id and second id 1 or 3 (3 also gets the halfword at 0x58), and the kind 4 ones whose word at 0x64 is 1; returns 0. | 4 (1) / - | `script_op_enable_type_three_four_odd` | `func_006CDFF0`, skipped for guests |
| 89 (0x59) | unknown | Both games | w0 | Script command: the same for second ids 1 and 3, and a word at 0x64 of 1; returns 0. |  | `script_op_disable_type_three_four_odd` | `script_op_disarm_switch_zones_b`, skipped for guests |
| 90 (0x5A) | `SCR_OP_SET_ROOM_VARIANT` | Both games (own copies) | w0, w1 | gRoomVariant[w0] = w1 | 4 (14) / 4 (26) | `Script_SetRoomVariant` / `Scr_SetRoomVariant` | `Script_SetRoomVariantAndRefresh`, skipped for guests |
| 91 (0x5B) | `SCR_OP_ENABLE_KIND1_ZONES` | Both games | w0 | enables every kind 1 zone with id w0 |  | `Script_EnableZone1` | `script_op_arm_zones_1`, skipped for guests |
| 92 (0x5C) | `SCR_OP_DISABLE_KIND1_ZONES` | Both games | w0 | disables every kind 1 zone with id w0 |  | `Script_DisableZone1` | `script_op_disarm_zones_1`, skipped for guests |
| 93 (0x5D) | `SCR_OP_ENABLE_DOOR_ZONES` | Both games | w0 | enables every door zone (kinds 0 and 2) with id w0 |  | `func_0065CE50` | `script_op_arm_zones_0_2`, skipped for guests |
| 94 (0x5E) | `SCR_OP_DISABLE_DOOR_ZONES` | Both games | w0 | disables every door zone (kinds 0 and 2) with id w0 |  | `func_0065CED0` | `script_op_disarm_zones_0_2`, skipped for guests |
| 95 (0x5F) | `SCR_OP_SET_DOOR_LOCK` | Both games | w0, w1 | sets the lock value of the door zones with id w0 to w1 |  | `Scr_SetDoorLock` | skipped for others, guests, self |
| 96 (0x60) | `SCR_OP_END_SCENARIO` | Both games (own copies) | none | unless our player is out of the game, sets two end flags and sends our player's final state to the others (caprado's notes: ends the scenario) | 1 (14) / 1 (17) | `script_op_publish_terminal_actor` / `Script_SendOutLocalPlayer` | skipped for guests |
| 97 (0x61) | `SCR_OP_KILL_PLAYER` | Both games (own copies) | w0 | puts player w0 into its final state | 2 (6) / 2 (4) | `Script_ForcePlayerDead` / `Script_KillPlayer` | skipped for guests |
| 98 (0x62) | `SCR_OP_MESSAGE` | Both games (own copies) | w0, w1, w2, w3, w4 | shows a message (w0 to w4) | 8 (174) / 8 (77) | `Scr_Message` / `Scr_MessageF2` | skipped for guests |
| 99 (0x63) | unknown | Both games | w0 | Script command: sets the control gate, or clears the gates when the argument is 0; returns 0. | 2 (2) / - | `script_op_select_paired_control_action` | skipped for guests |
| 100 (0x64) | `SCR_OP_SET_PLAYERS_BYTE_549`? | Both games (own copies) | w0 / w0.b | sets a byte of every player actor (File 1: 0x54D; File 2's C says unk54D, caprado's notes say +0x549) to w0.b | 2 (1) / 2 (1) | `script_op_set_all_actor_byte54d` / `Script_SetAllPlayersForm` | skipped for guests |
| 101 (0x65) | unknown | Both games | w0 | Script command: stores the byte at 0x48AEA7; returns 0. | 2 (2) / 2 (3) | `script_op_store_global_byte_4b9d17` | skipped for guests |
| 103 (0x67) | `SCR_OP_CONSUME_START_POSITION`? | File 2 only | w0.b | sets the first byte of player w0.b's row of the three-byte table at 0x4900F0 to 0xFF, unless it is 0 | - / 2 (24) | - / `func_0066E730` | skipped for guests |
| 104 (0x68) | unknown | Both games (own copies) | w0, w1, w2 / w0.b, w1.b, w2.b | File 1: For the players playing character args[0]: their 3-byte state in the scene (0x280) = {0, args[1], args[2]}; when that's us, a flag for the script. File 2: Script op: for each player whose byte at 0xBB0 equals the op's byte at +0, records the op's bytes at +4 and +8 in that player's row and, when the player's kind equals the local player, sets a flag. Draft, 3 registers rotated: the original keeps the key in t0, the kind in a3 and the player in a2 (REG-ONLY, 7 attempts, hill climb on the declaration order); next: a view struct for the row bytes. | 4 (8) / - | `script_op_queue_actor_type_control` / `Script_SetPlayerRow` | skipped for guests |
| 105 (0x69) | `SCR_OP_BOOK_START_POINT` | Both games (own copies) | w0.b, w1.b, w2.b | books start point w2 for player w0 (4: ours); w1 0xF0 puts the player there at once, 0xF1 back where its action started | 4 (88) / 4 (136) | `script_op_queue_actor_control` / `Scr_BookStartPoint` | skipped for guests |
| 106 (0x6A) | `SCR_OP_CLEAR_START_POINTS` | Both games (own copies) | none | clears (File 2: marks as used) the four players' start records | 1 (30) / 1 (17) | `Scr_ClearSceneSlots` / `func_0066E940` | skipped for guests |
| 107 (0x6B) | unknown | Both games | none | (no description) |  | `script_op_raise_global_request_4bae30` | skipped for guests |
| 108 (0x6C) | `SCR_OP_BOOK_START_POINT_AND_REACT` | Both games (own copies) | w0.b, w1.b, w2.b, w3.b | as SCR_OP_BOOK_START_POINT, and asks for reaction w3 | 8 (8) / 8 (10) | `script_op_queue_actor_control_with_mode` / `Scr_BookStartPointAndReact` | skipped for others, guests, self |
| 112 (0x70) | `SCR_OP_PLAY_MUSIC` | Both games | w0 | plays music w0 | 2 (1) / - | `Scr_PlayMusic` | skipped for others, guests, self |
| 113 (0x71) | `SCR_OP_STOP_STREAM` | Both games | none | stops stream channel 0 |  | `script_op_call_1ae190_zero` | skipped for others, guests, self |
| 114 (0x72) | unknown | Both games | w0, w1 | Script command: enables every kind 9 zone record with the given id and sets its second id; returns 0. |  | `Script_EnableZone9` | skipped for others, guests, self |
| 115 (0x73) | `SCR_OP_PLAY_SOUND` | Both games (own copies) | w0, w1, w2, w3, w4 | plays sound w0 with no position, at a player, or at a given position (w1 picks) | 8 (2) / - | `script_op_sound_with_optional_position` / `Scr_PlaySound` | skipped for others, guests, self |
| 116 (0x74) | `SCR_OP_START_POSITIONAL_SOUND` | Both games | w0, w1, w2, w3 | starts a positional sound task at the given position |  | `Script_PlaySoundAtPosition` | skipped for others, guests, self |
| 117 (0x75) | `SCR_OP_FADE_OUT_STREAM` | File 2 only | w0 | ramps stream channel 0 down to 0 over w0 frames |  | - / `Scr_FadeOutStream` | skipped for guests |
| 118 (0x76) | `SCR_OP_FADE_IN_STREAM` | File 2 only | w0 | ramps stream channel 0 up to 0x7F over w0 frames |  | - / `Scr_FadeInStream` | skipped for guests |
| 126 (0x7E) | unknown | Both games | w0 | Script command: sets flag 1 on the numbered record of a table of 32, if it is in use; returns 0. |  | `script_op_set_record32_flag1` | skipped for others, guests, self |
| 127 (0x7F) | unknown | Both games | w0 | Script command: clears flag 1 on the numbered record of a table of 32, if it is in use; returns 0. |  | `script_op_clear_record32_flag1` | skipped for others, guests, self |
| 128 (0x80) | `SCR_OP_PLACE_NPC_MODEL` | Both games | w0 | places NPC model w0 at (0, 0, 0); ids from 200 are the room's own (gRoomNpcIds) | 2 (16) / 2 (9) | `Script_PlaceNpc` | skipped for others, guests, self |
| 129 (0x81) | `SCR_OP_UNPLACE_NPC_MODEL` | Both games | w0 | takes NPC model w0 away (Npc_UnplaceModel) and frees its room actor | 2 (12) / 2 (6) | `script_op_object_release_and_notify` | skipped for others, guests, self |
| 130 (0x82) | unknown | Both games | w0 | (no description) |  | `Scr_NpcAction` | skipped for others, guests, self |
| 131 (0x83) | unknown | Both games (own copies) | w0, w1 | File 1: (no description) File 2: Script command: sets a byte of the table that follows the room variants. |  | `script_op_store_indexed_byte_4b9da0` / `func_0066F2A0` | skipped for others, guests, self |
| 132 (0x84) | `SCR_OP_REMAP_ABSENT_CHARACTERS` | Both games | none | records the characters nobody plays and remaps the NPC and spawn models that stand for them |  | `Scr_RemapAbsentChars` | skipped for others, guests, self |
| 133 (0x85) | `SCR_OP_ADD_ROOM_NPC` | Both games | w0, w1, w2 | puts the pair (w1.h, w2.h) in the first free slot of room w0's four NPC slots | 4 (38) / 4 (55) | `Scr_AddRoomPair` | skipped for others, guests, self |
| 134 (0x86) | `SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS` | Both games | w0 | takes a model out of every scenario's list of NPC models | 2 (4) / 2 (1) | `script_op_remove_object_pairs_all_rows` | skipped for others, guests, self |
| 135 (0x87) | `SCR_OP_REMOVE_NPC_MODEL` | Both games | w0, w1 | takes a model out of one scenario's list of NPC models |  | `script_op_remove_object_pairs_row` | skipped for others, guests, self |
| 136 (0x88) | `SCR_OP_PLACE_NPC` | Both games | w0, w1, w2, w3 | places the NPC of model w0 at (w1, w2, w3) | 8 (4) / - | `Scr_PlaceNpc` | skipped for others, guests, self |
| 137 (0x89) | unknown | Both games | w0.h, w1, w2, w3, w4, w5 | A sound at (args[2..4]). | 8 (7) / 8 (1) | `Scr_SetNpcPosition` | skipped for others, guests, self |
| 138 (0x8A) | unknown | Both games | w0.h, w1 | (no description) | 4 (2) / 4 (1) | `Scr_NpcFindA` | skipped for others, guests, self |
| 139 (0x8B) | `SCR_OP_SPAWN_NPC`? | Both games | w0.h | Npc_FindRecord(w0.h, -1, 0x40000008); caprado's notes: spawns an NPC with location -1 | 4 (10) / 4 (28) | `Scr_NpcFindB` | skipped for others, guests, self |
| 140 (0x8C) | unknown | Both games | w0.h, w1 | (no description) |  | `Scr_NpcFindC` | skipped for others, guests, self |
| 141 (0x8D) | `SCR_OP_MOVE_NPC`? | File 2 only | w0, w1 | func_006634C0 for NPC w0 with w1; caprado's notes: moves an NPC to a location | - / 4 (38) | - / `func_0066EF40` | skipped for others, guests, self |
| 142 (0x8E) | unknown | File 2 only | w0, w1 | (no description) | - / 4 (17) | - / `Script_RemoveNpc` | skipped for others, guests, self |
| 144 (0x90) | unknown | Both games | w0 | Script command: creates a callback task and gives it the first argument. |  | `Script_StartColorFade` | skipped for others, guests, self |
| 145 (0x91) | unknown | Both games | w0 | Script command: stores the word at 0x470924; returns 0. |  | `script_op_store_global_word_49f784` | skipped for others, guests, self |
| 146 (0x92) | unknown | File 1 only | w0.b, w1 | Script command: creates a callback task for an actor resource and binds a model slot to it. |  | `script_op_create_actor_callback_task` / - | skipped for others, guests, self |
| 147 (0x93) | `SCR_OP_NEW_MODEL_CALLBACK_TASK` | Both games | w0.b, w1, w2.b, w3 | creates a callback task bound to the room script's model w0 |  | `Scr_NewModelCallbackTask` | skipped for others, guests, self |
| 148 (0x94) | unknown | Both games | w0, w1, w2 | Script command: creates a type 5 linked task with the scenario's callback for the given id; returns 0. |  | `script_op_create_linked_task_type_five` | skipped for others, guests, self |
| 149 (0x95) | `SCR_OP_TRIGGER_ROOM_MODEL_TURN` | Both games | w0, w1, w2, w3, w4 | starts a room model's turn when a room counter runs out or a flag arrives |  | `Scr_TriggerRoomModelTurn` | `script_op_start_actor_callback`, skipped for others, self |
| 160 (0xA0) | unknown | Both games | w0 | Script command: sets one bit of the global mask. |  | `Script_SetGlobalMaskBit` | skipped for others, guests, self |
| 161 (0xA1) | unknown | Both games | w0 | Script command: clears one bit of the global mask. |  | `Script_ClearGlobalMaskBit` | skipped for others, guests, self |
| 162 (0xA2) | unknown | Both games | none | likely: rsSofdecStop (low; automodellista exact match of a single store) |  | `script_op_set_global_mask_all` | skipped for others, guests, self |
| 163 (0xA3) | unknown | Both games | none | Script command: clears the mask at 0x48AE9C; returns 0. |  | `script_op_clear_global_mask_all` | skipped for others, guests, self |
| 164 (0xA4) | `SCR_OP_SET_EXTENDED_FLAG_BIT` | Both games (own copies) | w0 | sets bit w0 of the extended flag words (gExtendedFlags) |  | `script_op_set_extended_flag_bit` / `Scr_SetEnemyGroupGone` | skipped for others, guests, self |
| 165 (0xA5) | `SCR_OP_CLEAR_EXTENDED_FLAG_BIT` | Both games | w0 | clears bit w0 of the extended flag words (gExtendedFlags) |  | `script_op_clear_extended_flag_bit` | skipped for others, guests, self |
| 166 (0xA6) | `SCR_OP_START_EFFECT` | Both games (own copies) | w0 | Room_StartEffectSet(w0): starts one of its two scene effects |  | `script_op_call_scene_parameter_577ab0` / `Scr_StartEffect` | skipped for others, guests, self |
| 167 (0xA7) | `SCR_OP_END_EFFECTS` | Both games (own copies) | w0 | ends the effects that have flag 0x20000 |  | `script_op_call_scene_parameter_577b00` / `Scr_EndEffects` | skipped for others, guests, self |
| 168 (0xA8) | `SCR_OP_SET_FOUR_FLOATS`? | Both games | w0, w1, w2, w3, w4 | when w0 is 1, stores w1 to w4 divided by 1000 as four floats and starts the effect for each fixed actor |  | `script_op_set_scaled_parameters` | skipped for others, guests, self |
| 169 (0xA9) | unknown | File 2 only | none | Script command: runs a scene routine. |  | - / `func_0066FC30` | skipped for others, guests, self |
| 176 (0xB0) | `SCR_OP_SHOW_ROOM_PART` | Both games (own copies) | w0 / w0.b | clears the hide bit (0x80) of room part w0 (through the script's 32-entry table) |  | `script_op_clear_actor_mapping_flag80` / `func_0066FC50` | skipped for others, guests, self |
| 177 (0xB1) | `SCR_OP_HIDE_ROOM_PART` | Both games (own copies) | w0.b | sets the hide bit (0x80) of room part w0 (through the script's 32-entry table) |  | `Scr_HideRoomPart` / `func_0066FC90` | skipped for others, guests, self |
| 178 (0xB2) | `SCR_OP_SHOW_ROOM_PART_B`? | Both games (own copies) | w0 / w0.b | as SCR_OP_SHOW_ROOM_PART, through the script's 16-entry table |  | `script_op_clear_alternate_actor_mapping` / `func_0066FCD0` | skipped for others, guests, self |
| 179 (0xB3) | `SCR_OP_HIDE_ROOM_PART_B`? | Both games (own copies) | w0 / w0.b | as SCR_OP_HIDE_ROOM_PART, through the script's 16-entry table |  | `script_op_set_alternate_actor_mapping` / `func_0066FD10` | skipped for others, guests, self |
| 180 (0xB4) | unknown | Both games | w0.b, w1 | Script op: turns the mapped actor's matrix by a table entry and shifts it by the entry's offset. |  | `script_op_adjust_actor_matrix` | skipped for others, guests, self |
| 181 (0xB5) | unknown | Both games | w0, w1.b | The zones of kind 0 with id args[0], and of kind 2 (when unk50 is set): unk71 = args[1], and Switch_StartFromZone on their id. |  | `Scr_SetZoneSwitchValue` | skipped for others, guests, self |
| 183 (0xB7) | unknown | Both games (own copies) | w0, w1, w2 | (if) File 1: Script condition: skips the following block unless a bit of a table entry is set (or clear, if negated); returns 2 when it skips. File 2: if flag word args[0]'s bit args[1] (column 0) is args[2] |  | `script_op_condition_strided_plus4` / `script_op_condition_strided_halfword` | skipped for others, guests, self |
| 184 (0xB8) | `SCR_OP_IF_FLAG_WORD` | Both games (own copies) | w0, w1, w2 | (if) if-block on bit w1 of flag row w0 against w2 | 4 (15) / 4 (16) | `script_op_condition_strided_halfword` / `func_0066FFF0` | skipped for others, guests, self |
| 192 (0xC0) | `SCR_OP_ENABLE_GRID_PART` | Both games (own copies) | w0.b | enables a room grid object and rebuilds the room's collision |  | `Script_EnableGrid` / `Scr_EnableGridPart` | skipped for others, guests, self |
| 193 (0xC1) | `SCR_OP_DISABLE_GRID_PART` | Both games (own copies) | w0.b | disables a room grid object |  | `Script_DisableGrid` / `Scr_DisableGridPart` | skipped for others, guests, self |
| 194 (0xC2) | `SCR_OP_IF_ROOM_PART` | Both games (own copies) | w0, w1 / w0.b, w1.b | (if) if-block on the room object of id w0 existing with w1 as its unk2 |  | `script_op_condition_mapped_resource_type` / `Scr_IfRoomPart` | skipped for others, guests, self |
| 195 (0xC3) | unknown | Both games (own copies) | w0.b, w1.b | (if) File 1: Script condition: tests whether the resource mapped to the given slot exists (second byte set) or is absent, and skips the false branch otherwise. File 2: Script condition: skips the following block when the id args[0] has no room object; when args[4] is 0, when it has one without flag 2; returns 2 when it skips. |  | `script_op_if_mapped_item_present` / `Script_IfGridPresent` | skipped for others, guests, self |
| 196 (0xC4) | `SCR_OP_MOVE_GRID_PART` | Both games | w0, w1, w2 | moves the grid object with the given id to a cell of the room |  | `script_op_set_grid_object_pos` | skipped for others, guests, self |
| 197 (0xC5) | `SCR_OP_SET_ROOM_OBJECT_FLAG_10` | Both games (own copies) | w0.b | sets flag 0x10 on the active room object with id w0 | 2 (4) / - | `script_op_set_resource_flag10` / `Script_SetGridFlag10` | skipped for others, guests, self |
| 198 (0xC6) | `SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10` | Both games (own copies) | w0 | clears flag 0x10 on the active room object with id w0 |  | `script_op_clear_resource_flag10` / `Script_ClearGridFlag10` | skipped for others, guests, self |
| 199 (0xC7) | `SCR_OP_SET_ROOM_OBJECT_FLAG_20` | Both games (own copies) | w0 / w0.b | sets flag 0x20 on the active room object with id w0 |  | `script_op_set_resource_flag20` / `Script_SetGridFlag20` | skipped for others, guests, self |
| 200 (0xC8) | `SCR_OP_SET_ROOM_OBJECT_FLAG_40` | File 2 only | w0.b | sets flag 0x40 on the active room object with id w0 |  | - / `Script_SetGridFlag40` | skipped for others, guests, self |
| 201 (0xC9) | `SCR_OP_CLEAR_ROOM_OBJECT_FLAG_40` | File 2 only | w0 | clears flag 0x40 on the active room object with id w0 |  | - / `Script_ClearGridFlag40` | skipped for others, guests, self |
| 208 (0xD0) | `SCR_OP_START_EVENT` | Both games | w0.b, w1.b, w2, w3, w4, w5, w6 | starts job w1 (kind w0) running the room's function with w2 to w6, unless it runs | 8 (8) / 8 (7) | `Scr_StartEvent` | skipped for others, self |
| 209 (0xD1) | `SCR_OP_SETUP_EVENT` | Both games | w0.b, w1.b, w2, w3, w4, w5, w6 | sets up a room event job | 8 (3) / 8 (4) | `Scr_SetupEvent` | skipped for others, self |
| 227 (0xE3) | unknown | Both games | w0, w1 | (if) Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns 2 when it skips. | 4 (60) / 4 (53) | `Script_IfFlagMain` | `script_op_e3_condition_first_context` |
| 228 (0xE4) | `SCR_OP_ELSE` | Both games | none | else: reached from the true branch, skips to the matching end if | 1 (69) / 1 (99) | `Scr_Else` |  |
| 229 (0xE5) | `SCR_OP_END_IF` | Both games (own copies) | none | end of an if-block | 1 (772) / 1 (667) | `Scr_EndIf` / `Scr_EndIfF2` |  |
| 230 (0xE6) | `SCR_OP_IF_GLOBAL_FLAG` | Both games | w0, w1 | (if) if-block on bit w0 of the global flags against w1 | 4 (91) / 4 (56) | `Scr_IfFlagB` |  |
| 231 (0xE7) | `SCR_OP_SET_FLAG_BY_ZONE` | Both games | w0, w1 | sets event flag w0 once the kind 3 zone with that id holds every player (w1 0) or none (w1 1) |  | `Scr_SetFlagByZone` | skipped for others, self |
| 232 (0xE8) | `SCR_OP_SET_PLAYER_COUNTER` | Both games | w0, w1 | stores a value in counter n of our player (offline) or of player 0 (online) | 4 (1) / 4 (6) | `script_op_store_session_counter` |  |
| 233 (0xE9) | unknown | Both games | w0, w1 | (if) Script condition: takes one from the per-player counter (the local player's while idle, else player 0) and skips the false branch when the test on it fails. | 4 (1) / 4 (6) | `script_op_condition_use_counter` |  |
| 234 (0xEA) | `SCR_OP_IF_CHARACTER_IN_GAME` | Both games | w0.b, w1.b | (if) if-block on character w0 being (w1 1) or not being (0) one of the players | 4 (4) / 4 (5) | `Scr_IfKindInGame` |  |
| 235 (0xEB) | `SCR_OP_FLAG_IF_CHARACTER_IN` | Both games (own copies) | w0, w1, w2 / w0.b, w1.b, w2 | raises event flag w2 when a player's character record matches w0 and w1 |  | `script_op_set_flag_on_actor_pair_match` / `Scr_FlagIfCharacterIn` |  |
| 236 (0xEC) | `SCR_OP_IF_EVENT_FLAG_ONLY` | Both games | w0, w1 | (if) if-block on event flag w0 being set while its global flag bit is clear, against w1 | 4 (281) / 4 (214) | `Scr_IfFlagAB` |  |
| 237 (0xED) | `SCR_OP_IF_FLAG_PAIR` | Both games | w0, w1 | (if) if-block on a pair of flag sets (w1 picks the combination) | 4 (25) / 4 (39) | `Scr_IfFlagPair` | `script_op_ed_condition_first_flag` |
| 238 (0xEE) | `SCR_OP_IF_DIFFICULTY` | Both games | w0.b, w1.b | (if) if-block comparing the difficulty with w0.b by w1.b (==, !=, >=, <=, >, <) | 4 (8) / 4 (49) | `Scr_IfDifficulty` |  |
| 239 (0xEF) | unknown | Both games | w0, w1 | (if) Script condition: skips the following block unless a bit of the flag bank is set (or clear, if negated); returns 2 when it skips. | 4 (4) / 4 (9) | `script_op_condition_byte_index_flag_bank` | `script_op_ef_condition_second_context` |
| 240 (0xF0) | `SCR_OP_CLEAR_RENDER_MASK_BIT` | Both games (own copies) | w0 | clears one bit of the upper scene render mask |  | `script_op_word_adapter_5dcb60` / `func_00671410` | `script_op_f0_clear_room_mask_byte`, skipped for guests |
| 241 (0xF1) | `SCR_OP_SET_RENDER_MASK_BIT` | Both games (own copies) | w0 | sets one bit of the upper scene render mask |  | `script_op_word_adapter_5dcb90` / `f2_func_00671430` | `script_op_f1_set_room_mask_byte`, skipped for guests |
| 242 (0xF2) | `SCR_OP_SET_ROOM_COUNTER` | Both games (own copies) | w0, w1, w2 | room counter [w0][w1] = entry w2 of the difficulty's table (below 100) or of the script's own table | 4 (284) / 4 (240) | `Scr_SetCounterByDifficulty` / `func_00671450` | skipped for guests |
| 243 (0xF3) | unknown | Both games | w0, w1 | Script command: sets the halfword at 0x66 of a door zone (kind 0), or of both zones of a kind 2 door; returns 0. |  | `Script_SetDoorValueBySub` | `script_op_f3_set_scene_half_66`, skipped for guests |
| 244 (0xF4) | `SCR_OP_SET_FLAG_ROW_BIT` | Both games | w0, w1 | sets bit w1 in column 5 of flag row w0 (gRoomState) | 4 (68) / 4 (123) | `script_op_set_strided_halfword_bank` | skipped for guests |
| 245 (0xF5) | `SCR_OP_CLEAR_FLAG_ROW_BIT` | Both games | w0, w1 | clears bit w1 in column 5 of flag row w0 | 4 (6) / 4 (10) | `Script_ClearRowBit` | skipped for guests |
| 246 (0xF6) | unknown | Both games | w0, w1 | Script command: enables every kind 13 zone with the given second id and sets its halfword at 0x62; returns 0. |  | `Script_EnableZoneD` | `script_op_f6_activate_category_d_scene`, skipped for guests |
| 247 (0xF7) | unknown | Both games (own copies) | w0 | File 1: Script command: stores its first argument in a global halfword; returns 0. File 2: Script command: stores the halfword at 0x475078. |  | `script_op_store_global_halfword_49f788` / `func_00671690` | skipped for others, guests, self |
| 248 (0xF8) | `SCR_OP_SET_DOOR_ZONE` | File 2 only | w0, w1, w2 | sets two values on the door zone with id w0 |  | - / `Scr_SetDoorZone` | `func_006D8C10`, skipped for guests |
| 256 (0x100) | `SCR_OP_MAKE_CHARACTER_REACT` | Both games (own copies) | w0 | has our character react with reaction w0 | 2 (2) / - | `script_op_queue_selected_actor_request` / `Scr_MakeCharacterReact` | skipped for others, self |
| 257 (0x101) | `SCR_OP_ENABLE_ZONES` | Both games | w0, w1 | enables every zone with id w0 and second id w1 |  | `Script_EnableZoneByIds` | skipped for others, guests, self |
| 258 (0x102) | unknown | Both games | w0.b | Script command: stores a byte in the shared control byte table at its own number; returns 0. |  | `Script_SetSharedControlByte` | skipped for others, guests, self |
| 259 (0x103) | unknown | Both games (own copies) | w0, w1 | File 1: Script command: stores a byte in one actor's field at 0x54D. File 2: Script command: sets byte 0x549 of a player. |  | `script_op_store_actor_byte54d` / `func_00671810` | skipped for others, guests, self |
| 260 (0x104) | `SCR_OP_ARM_ZONES_OF_KIND` | Both games | w0, w1, w2 | arms the zones of kind w0 picked by id w1 (and w2 for kinds 2 and 3) |  | `script_op_enable_typed_linked_records` | `ScrOnline_ArmZones`, skipped for guests |
| 261 (0x105) | `SCR_OP_DISARM_ZONES_OF_KIND` | Both games | w0, w1, w2 | disarms the zones of kind w0 picked by id w1 (and w2 for kinds 2 and 3) | 4 (2) / - | `script_op_disable_typed_linked_records` | `ScrOnline_DisarmZones`, skipped for guests |
| 262 (0x106) | `SCR_OP_SET_DOOR_STAND_POINT` | Both games (own copies) | w0, w1, w2, w3, w4 | sets where player w0 (4: ours) stands to go through a door, and its heading | 8 (2) / - | `script_op_set_actor_target_transform` / `Scr_SetDoorStandPoint` |  |
| 263 (0x107) | unknown | Both games | w0, w1 | Script command: sets a word on every kind 4 zone record with the given second id; returns 0. |  | `Script_SetZone4Value` | skipped for others, guests, self |
| 264 (0x108) | `SCR_OP_CLOSE_MENUS` | Both games (own copies) | none | gives our character flag 0x400 and closes the game's menus | 1 (1) / - | `script_op_set_selected_actor_flag400` / `Scr_CloseMenus` | skipped for others, guests, self |
| 265 (0x109) | unknown | Both games (own copies) | w0, w1 | File 1: Script command: queues a request with an argument and a parameter for the selected player actor. File 2: Script op: gives the local player a pending reaction (0xAD4) of kind args[0] with the value args[1]. |  | `script_op_queue_selected_actor_parameter` / `func_00671D60` | skipped for others, self |
| 266 (0x10A) | unknown | Both games | none | Script command: sets bit 0 of the byte at 0x48C019; returns 0. |  | `script_op_set_global_byte_4bae89_bit1` | skipped for others, guests, self |
| 267 (0x10B) | unknown | Both games (own copies) | w0 | File 1: Script command: sets flag 0x80000 on one of the four player actors (4 means the selected one). File 2: Script command: gives player args[0] (4: ours) flag 0x80000; returns 0. |  | `script_op_set_bounded_actor_flag80000` / `Script_SetPlayerFlag80000` |  |
| 272 (0x110) | `SCR_OP_SET_VAR` | Both games | w0, w1 | script variable w0 = w1 | 4 (5) / 4 (3) | `Scr_SetVar` | skipped for guests |
| 273 (0x111) | `SCR_OP_ADD_COUNTER` | Both games | w0, w1 | adds w1 to counter w0 | 4 (12) / 4 (11) | `script_op_add_counter_four` | skipped for guests |
| 274 (0x112) | `SCR_OP_SUBTRACT_COUNTER` | Both games | w0, w1 | subtracts w1 from counter w0 | 4 (1) / 4 (4) | `script_op_subtract_counter_four` | skipped for guests |
| 275 (0x113) | `SCR_OP_IF_COUNTER` | Both games | w0, w1, w2 | (if) if-block comparing counter w0 with a value (unsigned) | 4 (14) / 4 (27) | `script_op_if_counter_unsigned_compare` | skipped for guests |
| 276 (0x114) | `SCR_OP_CLEAR_VARS` | Both games | none | clears the script variables | 1 (3) / 1 (8) | `Scr_ClearVars` | skipped for guests |
| 277 (0x115) | unknown | File 2 only | none | Clears four bytes of a counter table. | - / 1 (4) | - / `Script_ClearPlayerTally` | skipped for guests |
| 278 (0x116) | unknown | File 2 only | w0 | Script command: sums four counters into a session variable. | - / 2 (4) | - / `Script_SumPlayerTally` | skipped for guests |
| 279 (0x117) | `SCR_OP_CLEAR_FACTS` | File 2 only | none | clears the four fact words at 0x491188 | - / 1 (1) | - / `Scr_ClearFacts` | skipped for guests |
| 280 (0x118) | `SCR_OP_SET_LAST_PICKED_ITEM` | File 2 only | w0 | sets the id of the item picked last | - / 2 (1) | - / `Scr_SetLastPickedItem` | skipped for guests |
| 288 (0x120) | `SCR_OP_TIMER_ON` | Both games | w0 | starts timer w0 | 2 (46) / 2 (161) | `Scr_TimerOn` | skipped for others, guests, self |
| 289 (0x121) | `SCR_OP_TIMER_OFF` | Both games | w0 | stops timer w0 | 2 (24) / 2 (17) | `Scr_TimerOff` | skipped for others, guests, self |
| 290 (0x122) | unknown | Both games | w0 | Byte 0x295 = args[0]; when it changes, byte 0x294 = 0xFF. | 2 (18) / 2 (23) | `script_op_change_global_byte` | skipped for others, guests, self |
| 291 (0x123) | `SCR_OP_IF_TIMER_RUNNING` | File 2 only | w0, w1 | (if) if-block on timer w0's running bit against w1 | - / 4 (4) | - / `Scr_IfTimerRunning` | skipped for others, guests, self |
| 304 (0x130) | unknown | Both games | w0, w1, w2 | The kind-5 zones with id args[0]: armed (unk3C), with args[1] for its slot args[2] & 7. |  | `Scr_ArmZoneSlot` | skipped for others, guests, self |
| 305 (0x131) | unknown | Both games (own copies) | w0, w1, w2, w3 | File 1: The kind-5 zones with id args[0]: armed (unk3C) with args[1..3]. File 2: Script op: switches on the kind 5 zones with id args[0], starting their periodic effect when they were off, and sets their three halfwords from args[1] to args[3]; the second gets a random part limited by the top byte of args[2]. |  | `Scr_ArmZoneEffect` / `Script_StartRandomContactZone` | skipped for others, guests, self |
| 306 (0x132) | `SCR_OP_SHOW_TEXT` | Both games | w0.h | shows a text message for 60 frames | 2 (1) / - | `Script_ShowTimedText` | skipped for others, guests, self |
| 307 (0x133) | `SCR_OP_DRAW_TICK_TIMER` | Both games | w2 | draws the MM:SS:CC countdown of a timer |  | `ScriptOp_DrawTickTimer` | skipped for others, guests, self |
| 308 (0x134) | unknown | Both games | w0, w1, w2, w3, w4 | Script op: like script_op_restart_kind5_zone with the full parameter set. |  | `Scr_RestartKind5ZoneFull` | skipped for others, guests, self |
| 309 (0x135) | unknown | Both games | w0, w1, w2, w3, w4 | The kind-5 zone with id args[0] armed with one of args[1..4] (picked at random by the difficulty's table): none when it's -1, already among the scene's (up to 8) or meant for another character (high half: 8 any). | 8 (1) / - | `Scr_ArmZoneRandom` | skipped for others, guests, self |
| 310 (0x136) | unknown | Both games | w0, w1 | The kind-5 zones with id args[0]: armed (unk3C) with args[1], byte 0x6E set. |  | `Scr_ArmZoneA` | skipped for others, guests, self |
| 320 (0x140) | unknown | Both games | w0, w1, w2 | Script command: stores a halfword in the banked table. |  | `script_op_store_banked_halfword_4ba420` | skipped for others, guests, self |
| 336 (0x150) | `SCR_OP_IF_PLAYER_IN_ROOM` | Both games | w0, w1, w2 | (if) if-block on character w0 (4: ours) being or not being (w2) player w1, and alive | 4 (53) / 4 (55) | `Scr_IfPlayerInRoom` | skipped for guests |
| 337 (0x151) | `SCR_OP_IF_ALL_PLAYERS_IN_ROOM` | Both games | w0, w1 | (if) if-block on every player in the game being (w1 1) or not being (0) in room w0; false when nobody is left | 4 (4) / 4 (1) | `Scr_IfAllPlayersInRoom` | skipped for guests |
| 338 (0x152) | `SCR_OP_IF_NOBODY_OUT` | Both games (own copies) | w0 | (if) if-block: with w0 1 it runs when no player is out of the game, with w0 0 when some player is |  | `script_op_if_any_player_out_of_game` / `Scr_IfAllPlayersIn` | skipped for guests |
| 339 (0x153) | `SCR_OP_IF_PLAYER_COUNT` | Both games (own copies) | w0, w1, w2 | (if) if-block comparing a number of players (in a room in File 1, with an id in File 2) with a wanted number | 4 (18) / 4 (4) | `Scr_IfPlayerCountInRoom` / `Scr_IfPlayerCount` | skipped for guests |
| 341 (0x155) | `SCR_OP_IF_OUR_CHARACTER` | Both games | w0.b, w1 | (if) if-block on our character being (w1 1) or not being (0) w0 | 4 (19) / 4 (2) | `Scr_IfOurKind` | skipped for guests |
| 342 (0x156) | `SCR_OP_IF_PLAYER_TEST` | Both games (own copies) | w0, w1, w2, w3, w4 | (if) if-block on a player passing test w2 with value w3 (File 2 adds test 8) | 8 (82) / 8 (66) | `Scr_IfPlayerTest` / `Scr_IfPlayerTestF2` |  |
| 343 (0x157) | `SCR_OP_SET_FLAG_WHEN_IN_ZONE` | Both games | w0, w1, w2, w3, w4 | arms kind 12 zone w0 and raises a flag when the chosen player stands in it |  | `Scr_SetFlagWhenInZone` | skipped for others, guests, self |
| 344 (0x158) | `SCR_OP_IF_TRUE` | Both games (own copies) | w0 / none | (if) opens an if-block that always passes (only counts the depth) |  | `Scr_IfRoomOwner` / `Script_EnterAlwaysTrueIf` | skipped for guests |
| 345 (0x159) | unknown | Both games (own copies) | w0 | (if) File 1: Script condition: skips the false branch when the selected actor has flag 0x80 set. File 2: Script condition: skips the following block unless our character has status 0x20 (when args[0] is 0: unless it has not); returns 2 when it skips. | - / 2 (6) | `script_op_condition_selected_actor` / `Script_IfPlayerStatus20` | skipped for guests |
| 346 (0x15A) | `SCR_OP_IF_NPC_ANSWER` | File 2 only | w0, w1, w2, w3, w4 | (if) if-block on an NPC's answer | - / 8 (1) | - / `Scr_IfNpcAnswer` |  |
| 352 (0x160) | `SCR_OP_MOVE_ENEMY` | Both games (own copies) | w0, w1, w2, w3, w4 / w2, w3, w4 | moves the enemy of set bytes w0, w1 to the position from w2 on, heading w5 |  | `Scr_ArmType33Enemies` / `Scr_MoveEnemy` | skipped for others, guests, self |
| 353 (0x161) | unknown | File 1 only | w0.b | returns 0. |  | `script_op_disarm_type33_records` / - | skipped for others, guests, self |
| 354 (0x162) | unknown | File 1 only | w0.b, w1.b | Script command: switches the armed type 0x33 enemies with the given id on or off, in the room's records and in the things placed from them. |  | `script_op_set_armed_type33_toggle` / - | skipped for others, guests, self |
| 355 (0x163) | unknown | Both games | w0, w1, w2, w3 | Script command: arms every type 0x35 slot and actor that belongs to the given owner id with a health and two values; returns 0. |  | `script_op_arm_type35_records` | skipped for others, guests, self |
| 356 (0x164) | `SCR_OP_SET_ENEMY_GROUP_GONE` | Both games (own copies) | w0 | sets bit w0 of the enemy group set (gEnemyGroupsGone): that group is gone | 2 (96) / 2 (101) | `Scr_SetEnemyGroupGone` / `Script_SetBit` | skipped for others, guests, self |
| 357 (0x165) | `SCR_OP_BRING_BACK_ENEMY_GROUP` | Both games | w0 | clears bit w0 of the enemy group set and queues its roaming enemies to come back | 2 (53) / 2 (61) | `Scr_ReleaseEnemyGroup` | skipped for others, guests, self |
| 358 (0x166) | unknown | Both games (own copies) | w0, w1, w2 | File 1: (no description) File 2: Script command: sets the first matching record with the three given values. | 4 (168) / 4 (42) | `script_op_three_byte_adapter_5a8f40` / `func_00673B40` | skipped for others, guests, self |
| 359 (0x167) | `SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE` | Both games | w0, w1, w2, w3, w4 | raises a flag when the enemies of scene flag w3 are in a zone |  | `Scr_SetFlagWhenEnemiesInZone` | skipped for others, guests, self |
| 360 (0x168) | unknown | Both games | w0, w1, w2, w3, w4, w5 | Script op: rewrites the position and one word of the first scene record that matches the given two bytes. |  | `script_op_update_record_transform` | skipped for others, guests, self |
| 361 (0x169) | unknown | File 1 only | w0.b | (no description) | 2 (8) / - | `ScriptOp_MoveEnemySetToPlayer` / - | skipped for others, guests, self |
| 362 (0x16A) | unknown | File 2 only | w0, w1, w2 | Script command: runs a routine with three byte arguments. | - / 4 (313) | - / `func_00673B70` | skipped for others, guests, self |
| 368 (0x170) | `SCR_OP_SET_ITEM_COUNT` | Both games (own copies) | w0.h, w1.h | sets how many of item w0 are left to w1, at most a full stack | 4 (1) / - | `script_op_set_item_count_capped` / `Script_SetItemCount` | skipped for guests, self |
| 369 (0x171) | unknown | Both games (own copies) | w0.h / w0.h, w1.b | File 1: Script command: sets or clears the glint on an item place. File 2: Script command: runs a second routine with a halfword and a byte from the command. |  | `script_op_resource_signed_byte_adapter` / `Script_SetItemNoGlint` | skipped for guests, self |
| 370 (0x172) | `SCR_OP_FLAG_IF_HOLDING_ITEM` | Both games (own copies) | w0, w1 / w0.h, w1 | raises or clears flag w1 by whether our player holds item w0 | 4 (2) / 4 (2) | `Scr_SetFlagIfHasItem` / `Scr_FlagIfHoldingItem` | skipped for others, guests, self |
| 371 (0x173) | unknown | Both games (own copies) | w0, w1 / (assembly only) | Gives the player playing character 7 (if she has item 0x19D) args[1] of item args[0] (0x12C-0x12E), up to 3 in all (op 0x173). | 4 (15) / 4 (33) | `Scr_GiveCindyExtraItems` / `func_00673FC0` | skipped for guests, self |
| 372 (0x174) | unknown | Both games | w0.h, w1.h | Script command: puts an item back in its place. | 4 (1) / 4 (28) | `Script_PutBackItem` | skipped for guests, self |
| 375 (0x177) | unknown | File 2 only | none | Script command: runs a routine. |  | - / `func_00674190` | skipped for guests, self |
| 376 (0x178) | `SCR_OP_IF_ITEM_IN_ROOM` | File 2 only | w0.b, w1.h, w2 | (if) if-block on item w1 lying in room w0 (w2 0: on none lying there) |  | - / `Scr_IfItemInRoom` | skipped for guests, self |
| 377 (0x179) | `SCR_OP_TAKE_ITEM_FROM_PLAYER` | File 2 only | w0, w1 | takes item w1 from player w0's inventory (4: ours) |  | - / `Script_RemoveItemFromPlayer` |  |
| 384 (0x180) | `SCR_OP_IF_PLAY_MODE` | Both games | w0 | (if) if-block on is_session_offline: w0 0 runs the block in single play only, 1 only online | 2 (51) / 2 (28) | `Scr_IfOffline` | skipped for guests |
| 400 (0x190) | unknown | Both games (own copies) | none | File 1: 0x190 (does nothing in the release) File 2: Script command: runs a routine (calls func_001B3800). |  | `script_op_file1_return_only` / `func_00674360` | skipped for guests |
| 401 (0x191) | unknown | Both games (own copies) | none | File 1: (does nothing in the release either) File 2: Script command: runs a routine (calls func_001B3810). |  | `script_op_call_1b3c40` / `func_00674380` | skipped for guests |
| 402 (0x192) | unknown | File 1 only | none | Returns 0. |  | `script_op_secondary_noop_192` / - | skipped for guests |
| 403 (0x193) | unknown | File 1 only | none | Script command: clears the local player's ownership in the registry. |  | `Script_InvalidateRegistryOwnership` / - | skipped for guests |

**Count:** 233 opcodes have a handler in at least one game: 144 named, 10 leads, 79 unknown.

## Where the names come from

- Each name comes from what the handler's C does (the matched function in src/game/scripts or wherever the table points).
  `config/enums/script_op.tsv` gives each name's evidence; `tools/enums.py --emit include/enums --family script_op`
  writes the header from it.
- caprado's File 2 format notes (credited in THIRD_PARTY.md) describe 31 opcodes. For 29 of them our C agrees, and the
  evidence column says so; where our name differs, ours follows the C (opcode 13 ends the routine and the thread moves to
  the next one, so it is `SCR_OP_NEXT_ROUTINE_AND_YIELD`). His 23 and 55 do not agree with our C and are not used.
- Opcodes 56 and 57: File 2's handlers were named the wrong way round. 56 gives to one player (its first word is a player
  number: `ItemSlot_NewOwned(who, ...)`, then `gPlayers[who]`); 57 gives to every active player whose character is the
  first byte. They are now `Scr_GiveItemToPlayer` and `Scr_GiveItemToCharacter`.
- File 2's copies of the empty handler and of opcodes 2 and 10 were `func_0066C200`, `func_0066C270` and `func_0066C520`
  (described as "copies a session value"); their code is File 1's `Scr_Nop`, `Scr_LoopBack` and `Scr_LoopBackAndYield`
  (opcode 2 sets the pc to the loop point that `Scr_LoopStart` stored), so they are now `Scr_NopF2`, `Scr_LoopBackF2`
  and `Scr_LoopBackAndYieldF2`.
- The four tables have names now: `gScriptOpHandlers`, `gScriptOpHandlersPerPlayer`, `gScriptIfOpcodes` and
  `gScriptBuiltInRoutine` (the routine threads 1 to 3 start on). In C they are written with the opcode names
  (src/menus/in_game/game_ptr_tables_f1.c and _f2.c, hud_param_tables_f1.c and _f2.c).

## Not settled

- Rows 164/356 and 183/184 in File 2: the shared C functions `Scr_SetEnemyGroupGone` and
  `script_op_condition_strided_halfword` (src/game/scripts/scripts.c) compile, for File 2, to the handlers of a
  different row than in File 1 (164 instead of 356, 183 instead of 184): the `#ifdef VERSION_F2` inside each picks
  another array. In File 2 those names stand for File 1's `script_op_set_extended_flag_bit` and
  `script_op_condition_strided_plus4`. The opcode names here follow the rows, not the function names.
- Row 100's byte: File 1's C writes player byte 0x54D, File 2's C `unk54D`, caprado's notes say 0x549.
