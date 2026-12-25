# Conditions

**You are in:** [start](../../../README.md) > [src](../../..) > [game](../..) > [talk](..) > **conditions**

**This folder:** Conditions that decide which line or event is allowed.

## How it works

- **In the game:** why a character says one line and not another: their health, the items they hold, the room, timers, how near other players are.
- **How:** each line names a condition; a switch runs it (`TalkCond_Check` in File 1). Examples: another player within 800 or 200 game units, the character's own health as a percentage, how many enemies are shown.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [conditions.c](conditions.c)

| Function | What it does |
|---|---|
| `condition_compare_actor_unsigned_d14` | Talk condition 0x03: compares a number the character keeps at 0xD14 (0 to 65535; no code we have sets it for a player yet, so what it holds in the game is not ... |
| `condition_compare_actor_unsigned_d16` | Talk condition 0x04: compares a number the character keeps at 0xD16, just after condition 0x03's (0 to 65535; no code we have sets it yet, so what it holds is ... |
| `condition_compare_indexed_actor_d18` | Talk condition 0x05: compares number c->arg of a list of numbers the character keeps at 0xD18 (each 0 to 65535; no code we have fills it for a player yet, so ... |
| `condition_count_others_in_room` | Talk condition 0x06: compares how many other shown players are in our player's room with c->val, by operator c->not (the file top lists them) |
| `condition_compare_active_other_actor` | Talk condition 0x07: compares how many other players are in play with c->val, by operator c->not (the file top lists them) |
| `condition_player_is_out_of_game` | Talk condition 0x08: answers 1 when player c->arg is still in the game (c->not 0) or is out of it (c->not 1) |
| `condition_compare_nonnegative_fixed` | Talk condition 0x0B: answers 1 when the player character p talks to is c->val (c->not 0) or is not (c->not 1); 0 while p talks to a non-player character or to ... |
| `condition_find_nonnegative_linked_target` | Talk condition 0x0D, the same code as TalkCond_TalksToNpc: finds the non-player character p talks to and answers 1 when its model is c->val (c->not 0) or is ... |
| `condition_event_flag_set` | Talk condition 0x0F: answers 1 when event flag c->arg (bank 6) is set |
| `TalkCond_MotionKindIs` | Talk condition 0x19: answers 1 when character o's motion kind is c->val |
| `TalkCond_CompareNumPlayers` | Talk condition 0x1B: compares the number of characters in play (gCharacterCount) with c->val, by operator c->not (the file top lists them) |
| `TalkCond_FiredIs` | Talk condition 0x1D: answers 1 when whether the character has fired since the room started (fired) is c->arg (c->not 0), or is not (c->not 1) |
| `condition_compare_actor_unsigned_d30` | Talk condition 0x1E: compares a number the character keeps at 0xD30 (0 to 65535; what it holds in the game is not known yet) with c->val, by operator c->not ... |
| `condition_other_actor_distance_800` | Talk condition 0x1F: answers 1 when another shown player in my room is within 800 game units across the floor (operators 0, 2 and 4) or farther (1, 3 and 5); ... |
| `condition_other_actor_distance_200` | Talk condition 0x20: condition_other_actor_distance_800 with 200 game units: another shown player in my room within 200 (operators 0, 2 and 4) or farther (1, 3 ... |
| `condition_compare_active_enabled_linked` | Talk condition 0x21: counts the shown enemies (gEnemyList) that are not tilting to the ground (the value 1 of their action flags, which Char_TiltToGround uses) ... |
| `condition_compare_indexed_actor_fb0_byte` | Talk condition 0x22: compares how many rooms with enemy type c->arg the character has entered (the character keeps one count per enemy type, from 0xFB0; each ... |
| `condition_compare_indexed_actor_d34` | Talk condition 0x24: compares number c->arg of a list of numbers the character keeps at 0xD34 (each 4 bytes; what it holds in the game is not known yet) with ... |
| `condition_compare_indexed_actor_d54` | Talk condition 0x26: compares number c->arg of a second list of numbers the character keeps at 0xD54 (each 4 bytes; what it holds in the game is not known yet) ... |
| `condition_compare_inventory_selector` | Talk condition 0x23: answers whether the character carries an item of sort c->arg (Char_HasItemOfSort: eight sorts picked by the items' flags; which kinds of ... |
| `condition_compare_actor_d33_to_word` | Talk condition 0x25: answers 1 when a number the character keeps at 0xD33 (one byte; what it holds in the game is not known yet) is c->val (c->not 0), or is ... |
| `condition_compare_actor_packed_status` | Talk condition 0x27: answers 1 when the character's health code, plus 0x40 when it carries an item of sorts 2 to 4 (see condition 0x23), is c->val |
| `condition_compare_actor_packed_bit` | Talk condition 0x28: as condition 0x27 above, with the second health code (pack_actor_health_d14_and_hundred) |
| `condition_compare_actor_bit` | Talk condition 0x29: as condition 0x27 above, with the third health code (pack_actor_health_d14_hundred): the number at 0xD14 split at 200 and 800, and 0x200 ... |
| `condition_health_and_held_bit_equals` | Talk condition 0x2A: as condition 0x27 above, with the fourth health code (pack_actor_health_hundred): the number at 0xD14 split at 400 and 800, and 0x300 added |
| `TalkCond_CompareTalkGap` | Talk condition 0x2B: compares the frames between the character's last two lines (talkGap, 30 a second) with c->val, by operator c->not (the file top lists them) |
| `condition_compare_unbounded_byte_bank` | Talk condition 0x2F: answers 1 when flag c->arg of the flag bank (FlagBank_Test, 1 on) equals c->val (c->not 0) or differs (any other c->not) |

### [conditions_f2.c](conditions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_005CB440` | Talk condition 0x03 (File 1's condition_compare_actor_unsigned_d14): compares a number the character keeps at 0xD18 (0 to 65535; File 1 keeps it at 0xD14; what ... |
| `func_005CB4F0` | Talk condition 0x04 (File 1's condition_compare_actor_unsigned_d16): compares a number the character keeps at 0xD1A, just after condition 0x03's (0 to 65535; ... |
| `TalkCond_CountOthersInRoom` | Talk condition 0x06 (File 1's condition_count_others_in_room): compares how many other shown players are in our player's room with the record's value, by its ... |
| `TalkCond_ListenerCharacter` | Talk condition 0x0A (File 1's TalkCond_TalksToPlayer): answers 1 when the player character this one talks to is the record's value (operator 0) or is not (1); ... |
| `func_005CBA60` | Talk condition 0x0B (File 1's condition_compare_nonnegative_fixed): the same code as TalkCond_ListenerCharacter (condition 0x0A) |
| `TalkCond_TalksToNpcF2` | Talk condition 0x0C (File 1's TalkCond_TalksToNpc): finds the non-player character p talks to and answers 1 when its model is c->val (c->not 0) or is not ... |
| `TalkCond_ListenerIsNpc` | Talk condition 0x0D (File 1's condition_find_nonnegative_linked_target): the same code as TalkCond_TalksToNpcF2 (condition 0x0C), with the same @bug |
| `func_005CC6C0` | Talk condition 0x17 (File 1's condition_compare_actor_unsigned_d28): compares how long ago the character was last hit with c->val, by operator c->not (the file ... |
| `func_005CC760` | Talk condition 0x18 (File 1's condition_compare_actor_unsigned_d2c): compares how long ago the character last hit an enemy with c->val, by operator c->not (the ... |
| `func_005CC800` | Talk condition 0x19 (File 1's TalkCond_MotionKindIs): answers 1 when the character's motion kind is c->arg (c->val not 0), or is not (c->val 0) |
| `TalkCond_ListenerMotionKindIs` | Talk condition 0x1A (File 1's TalkCond_ListenerMotionKind): answers 1 when the motion kind of the one this character talks to (a player, or a non-player ... |
| `func_005CC9D0` | Talk condition 0x1E (File 1's condition_compare_actor_unsigned_d30): compares a number the character keeps at 0xD34 (0 to 65535; what it holds in the game is ... |
| `func_005CCFD0` | Talk condition 0x24 (File 1's condition_compare_indexed_actor_d34): compares number c->arg of a list of numbers the character keeps at 0xD38 (each 4 bytes; ... |
| `func_005CD0C0` | Talk condition 0x26 (File 1's condition_compare_indexed_actor_d54): compares number c->arg of a second list of numbers the character keeps at 0xD58 (each 4 ... |
| `pack_actor_health_d14_and_ba0_status` | Makes the second health code for the talk conditions: one number that holds three things, so one condition can ask for all of them |
| `pack_actor_health_d14` | Makes the third health code for the talk conditions: as pack_actor_health_d14_and_ba0_status above, but from 0x200, with the number at 0xD18 split at 200 and ... |
| `pack_actor_health_d14_and_ba0_hundred` | Makes the fourth health code for the talk conditions: as pack_actor_health_d14_and_ba0_status above, but from 0x300, with the number at 0xD18 split at 400 and ... |
| `func_005CD590` | Talk condition 0x27 (File 1's condition_compare_actor_packed_status): answers 1 when the character's health code (pack_health_band_by_counter_300_700: the ... |
| `func_005CD640` | Talk condition 0x28 (File 1's condition_compare_actor_packed_bit): as condition 0x27 above (func_005CD590), with the second health code ... |
| `func_005CD6F0` | Talk condition 0x29 (File 1's condition_compare_actor_bit): as condition 0x27 above, with the third health code (pack_actor_health_d14): the number at 0xD18 ... |
| `func_005CD7A0` | Talk condition 0x2A (File 1's condition_health_and_held_bit_equals): as condition 0x27 above, with the fourth health code ... |
| `func_005CDB80` | Talk condition 0x30, new in File 2: always answers 0 (never allowed) |
| `TalkCond_EnemyKindPresent` | Talk condition 0x31, new in File 2: answers 1 when a shown enemy of the record's kind (enemy type) is in play; enemies the players' aim skips (the value 1 in ... |
| `TalkCond_OpenFileGroupIs` | Talk condition 0x32, new in File 2: answers 1 when the player is reading a file (document) in the in-game menu and its number (get_open_file_page gives the ... |
| `func_005CDC80` | Talk condition 0x33, new in File 2: compares the record's value with a number about the map the player is looking at (func_006BBCB0, not decompiled yet, gives ... |
| `TalkCond_GlobalValueIs` | Talk condition 0x34, new in File 2: answers 1 when a number the game keeps at the fixed place 0x3B31FC (0 to 65535; what it holds is not known yet) is c->val ... |
| `TalkCond_OpenFilePage` | Talk condition 0x35, new in File 2: answers 1 when the page of the file the player is reading (the part of get_open_file_page's answer below 65536) is the ... |

### [conditions_4_f2.c](conditions_4_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `TalkCond_CountOthers` | File 2's talk condition 0x07 (File 1's condition_compare_active_other_actor): compares how many other players are in play with c->val, by operator c->not (0 ... |
| `TalkCond_OtherWithin800` | File 2's talk condition 0x1F (File 1's condition_other_actor_distance_800): answers 1 when another shown player in my room is within 800 game units across the ... |
| `TalkCond_OtherWithin200` | File 2's talk condition 0x20: TalkCond_OtherWithin800 with 200 game units |

### [conditions_health_checks_f2.c](conditions_health_checks_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `check_health_percent_condition` | File 2's talk condition 0x13: compares the character's health as a percentage of its full health with c->val, by operator c->not (0 equal, 1 different, 2 less, ... |
| `check_target_health_condition` | File 2's talk condition 0x14: compares the health percentage of the one the character talks to (a player, or a non-player character found by Npc_FindByModel) ... |
| `check_visible_actor_count_condition` | File 2's talk condition 0x21 (File 1's condition_compare_active_enabled_linked): counts the shown enemies that the players' aim does not skip (no value 1 in ... |

### [conditions_partner_and_health.c](conditions_partner_and_health.c)

| Function | What it does |
|---|---|
| `TalkCond_Random` | Talk condition 0x0E: rolls a random number from 0 to 9 and compares it with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at ... |
| `TalkCond_PartnerAction` | Talk condition 0x16: tests the state of the one character p talks to (a player, or a non-player character found by Npc_FindByModel) by its status ... |
| `TalkCond_Health` | Talk condition 0x13: compares character p's health points (hp) with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at least) |
| `TalkCond_TimerRunning` | Talk condition 0x00: answers whether game timer c->arg is running (1) or not (0) is c->val (c->not 0) or is not (c->not 1) |
| `TalkCond_TimerValue` | Talk condition 0x01: while game timer c->arg runs, compares its time in whole seconds (its frames divided by 30 at 30 a second, or by 60 in the 60-a-second ... |
| `condition_compare_actor_unsigned_d28` | Talk condition 0x17: compares how long ago the character was last hit with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at ... |
| `condition_compare_actor_unsigned_d2c` | Talk condition 0x18: compares how long ago the character last hit an enemy with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 ... |
| `TalkCond_TalksToNpc` | Talk condition 0x0C: answers 1 when the non-player character p talks to has model c->val (c->not 0) or not (c->not 1); 0 while p talks to a player or no one |
| `TalkCond_TalksToPlayer` | Talk condition 0x0A: answers 1 when the player character p talks to is c->val (c->not 0) or is not (c->not 1); 0 while p talks to a non-player character or no ... |
| `TalkCond_ListenerMotionKind` | Talk condition 0x1A: answers 1 when the motion kind of the one p talks to (a player, or a non-player character found by Npc_FindByModel) is c->val; 0 when p ... |
| `TalkCond_PartnerHealth` | Talk condition 0x14: compares the health points of the one p talks to with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at ... |
| `TalkCond_HasItem` | Talk condition 0x02: answers 1 when character p carries item c->arg (Char_FindItemSlot) and c->val is not 0, or carries none and c->val is 0 |
| `TalkCond_InRoom` | Talk condition 0x10: answers 1 when character p's room number is c->val (c->not 0) or is not (c->not 1) |
| `TalkCond_Action` | Talk condition 0x15: tests character p's own state by its status (person_fields.h lists the values: 1 bleeding, 2 poisoned, 8 and 0x10 dying, 0x20 dead): ... |
| `TalkCond_PartnerActionF2` | File 2's talk condition 0x16: TalkCond_PartnerAction (the state of the one p talks to) with File 2's status values: 0x6B for none (well), 8 (dying) for 4, 0x40 ... |
| `TalkCond_CommandTarget` | Talk condition 0x30: the talk commands are the short calls the player makes to the others with the ad-lib buttons (Talk_CheckInput reads them) |
| `TalkCond_CharacterNear` | Talk condition 0x2C: answers 1 when another shown player in p's room is within c->arg game units across the floor (operators 0, 2 and 4) or farther (1, 3 and ... |
| `TalkCond_ActorWithin800` | Talk condition 0x11: answers 1 when whether a shown enemy (gEnemyList) is within 800 game units of p across the floor (operators 0, 2 and 4) or farther (1, 3 ... |
| `TalkCond_ActorWithin` | Talk condition 0x12: TalkCond_ActorWithin800 with the distance c->arg (game units) in place of 800; the same enemies do not count (skipped ones, and those with ... |
| `TalkCond_TalkCommand` | Talk condition 0x2E: answers 1 when the talk command the player gave (talkCmd: the ad-lib call picked with the buttons, see condition 0x30) is c->val (c->not ... |
| `TalkCond_Check` | Checks one talk condition (8 bytes, its number first) for character p and answers 1 (allowed) or 0: runs the function for its number (0x00 to 0x30, listed in ... |
| `TalkCond_CheckF2` | Whether condition c of a line of talk holds for p: by its kind (c[0]), with five kinds File 1 does not have (0x31 to 0x35: an enemy kind in the room, the open ... |

### [pack_actor_health_bands.c](pack_actor_health_bands.c)

| Function | What it does |
|---|---|
| `Identity_S32` | Gives back the number it is handed; TalkCond_NpcOutOfGame reads c->not through it so the code rebuilds the same |
| `AddHealthBand` | Adds a health step to a health code: nothing below 2% of full health, 3 below 20%, 6 below 50%, 9 above |
| `pack_actor_health_d14_and_hundred` | Makes the second health code for talk condition 0x28: 0x100 plus 0, 1 or 2 for the number the character keeps at 0xD14 (below 400, below 600, above; no code we ... |
| `pack_actor_health_d14_hundred` | Makes the third health code for talk condition 0x29: 0x200 plus 0, 1 or 2 for the number at 0xD14 (below 200, below 800, above), plus 3, 6 or 9 for its health ... |
| `pack_actor_health_hundred` | Makes the fourth health code for talk condition 0x2A: 0x300 plus 0, 1 or 2 for the number at 0xD14 (below 400, below 800, above), plus 3, 6 or 9 for its health ... |
| `TalkCond_NpcOutOfGame` | Talk condition 0x09: finds the non-player character with model c->arg and answers 1 when it is out of the game (c->not 1) or still in it (c->not 0); 0 when ... |

### [pack_actor_health_status.c](pack_actor_health_status.c)

| Function | What it does |
|---|---|
| `AddHealthBand` | Adds a health step to a health code: nothing below 2% of full health, 3 below 20%, 6 below 50%, 9 above |
| `pack_health_band_by_counter_300_700` | Makes the first health code for talk condition 0x27: 0, 1 or 2 for the number the character keeps at 0xD14 (below 300, below 700, above; no code we have sets ... |

Made by `tools/signs.py`.
