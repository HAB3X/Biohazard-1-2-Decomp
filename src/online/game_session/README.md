# Game session

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **game session**

**This folder:** An online game while it runs: joining it, passing messages, who owns which item.

Built into GAME.BIN, NETAQ.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [keeping_players_in_step/](keeping_players_in_step) | Telling the other players of an online game what happens here, and acting on what they tell | 55 |

## Files here

### [aq02.c](aq02.c)

| Function | What it does |
|---|---|
| `init_AQWork` | init_AQWork: empties the lists of commands received from one other player, before an online game starts (AQ: online packet queue) |

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `dispatch_received_gameplay_message` | Acts on a gameplay message that arrived on channel n (1 to 9) from player m[2]: bundles (1 to 4), flags (5), game setup while the game starts (6, state 7) and ... |
| `set_other_data` | Copies another player's data out of message d (at most 0x20 bytes) and, unless flag is set, passes it to the host sync for that player |
| `dispatch_received_control_channel` | dispatch_received_control_channel: deals with one message that came from another player during an online game |

### [aq_items_f2.c](aq_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D3170` | Moves player a into room `row` (File 1's copy in aq_msg.c does the same) |
| `get_room_first_player` | The first player listed for the current room (gOptionsRoom) in the room table gRoomPlayers |
| `repeat_room_announcement` | While gGame is 2, gGame+0x28 is clear and the current room has no player listed, announces this console's room (the call to func_007D3170 with `on` clear) once ... |
| `MatchPlayer_HasCode` | 1 when the code's low 12 bits are not zero and a used coded match player slot holds the code's low byte; the result text then reads the slot's values |
| `MatchPlayer_GetNamesByCode` | Copies the user id and handle from the used match player slot found by code (by player id when code is 0); 1 when found |
| `MatchPlayer_SetStateByCode` | Writes the state of every used match player slot found by code (by player id when code is 0) |
| `MatchPlayer_GetStateByCode` | The state of the used match player slot found by code (by player id when code is 0), or 0 |

### [aq_labels.c](aq_labels.c)

### [aq_leaf.c](aq_leaf.c)

| Function | What it does |
|---|---|
| `send_peer_action_result_message` | Sends message 0 (7 bytes) from this console's player: three values |
| `unpack_bundled_messages` | Hands each gameplay update bundled in msg (after its 4-byte header, each padded to a whole word) to Char_ReceiveUpdate |
| `func_00820F20` | 1 when this console is the session's host: receive_session_packets sets D_00825CF5 when the library says so |
| `func_00820F30` | Empty |
| `apply_room_table_update` | Applies the room table update a message carries: each 5-byte entry names a room and gives its four players |
| `func_008214A0` | Whether player i (0 to 3) is the first player listed for the current room (gOptionsRoom) |
| `func_008214F0` | Whether player i (0 to 3) is one of the four players listed for the current room |
| `func_00821570` | Byte i of D_00825D28 |
| `func_00821590` | The first player listed for room i, or -1 (none, or i out of range) |
| `count_nonempty_peer_roster_slots` | Counts the entries of gPeerCharacters (of 4) that are in use (not 0xFF) |
| `save_players_to_boot_info` | Copies the first n of the three-byte entries gPeerCharacters into gBootInfo's players (character, costume, model), clears the other slots |
| `reset_aq_session_state` | Clears the AQ session's state, the room player tables (0xFF for no player) and the pending message lists |
| `start_online_session` | Joins the online session and counts the attempt |
| `poll_session_up` | Once the session is up, takes its connection id and whether this console hosts it; 1 when up |
| `copy_room_table_to_snapshots` | Copies the room player table gRoomPlayers (128 rooms of four players) into its two copies: D_00825410, which joins and leaves change, and D_00825610, which ... |
| `get_next_received_command` | Fetches the next received command due by now from a sender's lists (the second list when bit 7 of mode is set); 0 when none is due |
| `func_00822760` | When the session runs and this frame queued anything: sends the peers' buffers and then the frame's packet |
| `refresh_joined_player_flags` | Marks the joined players (the AQ state's bytes 0x38 + i), clears the rest of the four; returns the number joined |
| `func_008229C0` | Leaves the offline session and clears the session flags |
| `leave_online_session` | Leaves the online session and clears the session flags |
| `configure_network_backend` | Sets the network device module up |
| `set_session_time_clamped` | Sets the time gSessionTime, clamped to 0 .. 0x405F76F8 (which time it is has not been proven) |
| `func_00822DC0` | Copies the 0x800 bytes at D_008B4C40 to dst |
| `clamp_time_value` | Stores t in gClampedTime, at most 999,999,999 (it returns nothing; which value it is has not been proven) |
| `get_stored_times` | Returns the two stored times (gSessionTime, then gClampedTime) |
| `count_result_record_lines` | Counts over up to 0x80 entries of 16 bytes: 1 for each of kind 1 and the table D_00824640's value for each of kind 2; any other kind ends the list |
| `format_aq_record_text` | Writes a record as text: hours (at most 99), minutes of the rest, and the name decode_event_list_text gives |
| `Result_FormatRecordLines` | Writes the three lines of text of result record r: the time (hours, at most 99, and minutes) and what happened, by its id, with the names and map label it ... |
| `copy_record_label_one_line` | Copies the record label of id into dst with its line breaks turned into spaces; empty when there is none |
| `MatchPlayer_IsCoded` | 1 if the match player slot (of 4) whose id byte is id is in use and coded |
| `MatchPlayer_Set` | Fills match player slot id (0 to 3): marks it used, with state 1, its code, the user id and the handle (0x14 bytes) |
| `MatchPlayer_Get` | Copies match player slot id's code and coded bytes, its user id and handle out; returns its flag |
| `MatchPlayer_GetNames` | Finds the match player slot (of 4) in use by id and copies its user id and handle out; 0 when there is none |
| `MatchPlayer_SetState` | Writes the state of the in-use match player slot (of 4) whose id byte is id |
| `MatchPlayer_GetState` | The state of the in-use match player slot whose id byte is id, or 0 when there is none |
| `set_network_auxiliary_flag_byte` | Stores v in gNetAuxFlag (only get_network_auxiliary_flag_byte reads it; what it is for is not proven) |
| `get_network_auxiliary_flag_byte` | The byte set_network_auxiliary_flag_byte stored in gNetAuxFlag |
| `clear_saved_session_record` | Clears entry i of the 12-byte records at 0x4154 in gSystemSave |
| `count_free_name_rows` | Counts the free rows of the table of 50 names |
| `lookup_session_name` | Looks a name up in the table of 50: 1 if its entry's second string matches too, 2 if not, 0 if the name is absent |
| `MatchPlayer_SetFlag` | Sets the flag of the match player slot (of 4) whose id byte is id |
| `func_008244F0` | Stores v in D_008B910C (game_start.c sets it to 1 and the results code to 3; what it stands for is not proven) |

### [aq_msg.c](aq_msg.c)

| Function | What it does |
|---|---|
| `sync_host_sub` | Acts on a message another console passed on, by its type (data[3]): 0 an item request (answered), 1 a time request (answered with the time), 2 a request for ... |
| `route_outgoing_gameplay_message` | Sends a message from this console to the others |
| `coalesce_outgoing_peer_message` | Adds a message to player chan's small outgoing buffer (D_00825CC0), so several small messages go as one at the end of the frame ... |
| `flush_peer_message_accumulators` | Sends what the four small outgoing buffers collected this frame, each as one message, then empties them |
| `send_room_table_changes` | The host tells the other consoles which rooms' player lists changed |
| `func_00821130` | Player enters room row |
| `func_008212F0` | Player leaves room a1 |
| `func_00821400` | Tells the other consoles that any player (0 to 3) leaves their room, when a2 is 0: the room owner message (type 4, sub-kind 1, 8 bytes: type, size, sender, ... |
| `remove_player_from_room` | Takes a player (0 to 3) out of their room's four places in the room lists (gRoomPlayers): the later places move up and the last becomes empty (0xFF) |
| `handle_shared_object_request` | Answers an item request from another console, as the host |
| `apply_addressed_peer_actor_transform` | Takes a place message meant for us: puts its sender's character there, facing the way it gives |
| `func_00821B50` | Starts the online game session |
| `func_00821D60` | Runs the online session once a frame, before the game's own work |
| `func_00822180` | Runs the online session's receiving part once for each new frame count (read_vblank_counter), when the main step has not |
| `receive_session_packets` | Receives what came in over the network |
| `process_received_messages` | Hands on one waiting message from each of the nine senders |
| `enqueue_outgoing_net_message` | Puts a message in the library's send buffer |
| `func_007D4B30` | File 2's copy of build_play_statistics: fills the player's play summary from File 2's save (gSystemSave), for the lobby |
| `build_play_statistics` | Fills the player's play summary from the save (gSystemSave), for the lobby |
| `get_result_text_line` | Writes line n of the results text into out |

### [lb_by89_f1.c](lb_by89_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Lb_shop_init` | Lb_shop_init: wipes the record of the four players of an online game before a new game is set up (Lb: lobby code from Monster Hunter) |

### [netaq_ptr_tables_f1.c](netaq_ptr_tables_f1.c)

**File 1 only.**

### [netaq_ptr_tables_f2.c](netaq_ptr_tables_f2.c)

**File 2 only.**

### [netaq_table_data_f1.c](netaq_table_data_f1.c)

**File 1 only.**

### [netaq_table_data_f2.c](netaq_table_data_f2.c)

**File 2 only.**

### [own1_f2.c](own1_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D4EC0` | func_007D4EC0: keeps two of the online option screen's values (D_0062E298 and D_0062E299 there, given in by option_screen_f2.c) for the online game to read ... |
| `func_007D4ED0` | func_007D4ED0: gives back the two option values func_007D4EC0 kept, each lowered by 1 (so a kept 1 comes back as 0) |
| `MatchPlayer_GetCharacterName` | MatchPlayer_GetCharacterName: gives the name of a player's character, for the lines of the online game's records (stubs_f2.c) |
| `MatchPlayer_ClearAll` | MatchPlayer_ClearAll: wipes the record of the four players of an online game and the values kept with it, before a new game is set up |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Result_FormatRecordLines` | Passes its four arguments on to Result_FormatRecordLinesFromTexts |
| `Result_FormatRecordLinesFromTexts` | Writes the three lines of text of result record r, as File 1's Result_FormatRecordLines does, but File 2 takes the words from the current language's text table ... |
| `NetAuxFlag_GetF2` | File 2's get_network_auxiliary_flag_byte: always 0 (File 1's returns the byte its setter stored) |

Made by `tools/signs.py`.
