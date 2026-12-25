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
| `dispatch_received_gameplay_message` | Acts on one gameplay message m that came in on channel n from player m[2]: this is how you see the other players move, pick things up, change rooms and fight |
| `set_other_data` | Copies the data in control message m (at most 0x20 bytes) into a passed-on message and, when flag is 0, hands it to sync_host_sub, which answers item and time ... |
| `dispatch_received_control_channel` | Acts on one control message d that came in on channel id during an online game: channels 1 to 4 and 7 carry a request for the host (an item, the time, a place, ... |

### [aq_items_f2.c](aq_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D3170` | Moves player a into room `row` of the map |
| `get_room_first_player` | Answers the first player listed in the room table (gRoomPlayers) for the room this console's player is in (gOptionsRoom) |
| `repeat_room_announcement` | Each frame of an online game, on the host while the game runs (gGame 2, gGame byte 0x28 clear): when the room table lists no player for the room this console's ... |
| `MatchPlayer_HasCode` | Answers 1 when a match player slot in use holds the code (the code's low 12 bits not zero, and the slot's code equals their low byte); the results text then ... |
| `MatchPlayer_GetNamesByCode` | Copies the user id (8 bytes) and handle (16 bytes) of the match player slot in use found by code (by player number id when code is 0) into name and second |
| `MatchPlayer_SetStateByCode` | Writes state into every match player slot in use found by code (by player number id when code is 0) |
| `MatchPlayer_GetStateByCode` | Answers the state of the match player slot in use found by code (by player number id when code is 0), or 0 when there is none |

### [aq_labels.c](aq_labels.c)

### [aq_leaf.c](aq_leaf.c)

| Function | What it does |
|---|---|
| `send_peer_action_result_message` | Tells the other consoles the result of an action this player took: message 0, 7 bytes, with the three values a + 1, b and c |
| `unpack_bundled_messages` | Unpacks a bundle of character updates another console sent: hands each one to Char_ReceiveUpdate, which moves that console's character |
| `func_00820F20` | Answers 1 once this console is the session's host (receive_session_packets sets D_00825CF5 on the first frame the library says so) |
| `func_00820F30` | Does nothing |
| `apply_room_table_update` | Takes a room table update another console sent: each 5-byte entry names a room and the four players now in it |
| `func_008214A0` | Answers 1 when player i (0 to 3) is the first player listed in the room this console is in (gOptionsRoom), 0 otherwise or when i or the room is out of range |
| `func_008214F0` | Answers 1 when player i (0 to 3) is one of the four players listed in the room this console is in, else 0 |
| `func_00821570` | Answers whether player i is in the session (D_00825D28[i]; aq_msg.c clears it when that console drops out) |
| `func_00821590` | Answers the first player listed in room i, or -1 when the room is empty or i is out of range |
| `count_nonempty_peer_roster_slots` | Counts the players in the match: the entries of gPeerCharacters (of 4) in use (not 0xFF) |
| `save_players_to_boot_info` | Writes the match's players into gBootInfo, the record the game is started from: the first n players' character, costume and model; the other places are cleared |
| `reset_aq_session_state` | Clears the AQ session before a match: its state, the room table and its two copies (0xFF: nobody) and each player's list of messages still to run |
| `start_online_session` | Asks the library to join the online session and counts the attempt |
| `poll_session_up` | Checks each frame whether the session is up yet |
| `copy_room_table_to_snapshots` | Copies the room table into its two copies: D_00825410, which joins and leaves change, and D_00825610, which holds what was last sent (send_room_table_changes ... |
| `get_next_received_command` | Gets the next message from another console that is due by now (from its second list when bit 7 of mode is set); 0 when none is due |
| `func_00822760` | Sends this frame's packet to the other consoles: when the session runs and this frame queued anything, it first adds the bundled messages, then sends |
| `refresh_joined_player_flags` | Notes which of the four players have joined (the AQ state's bytes 0x38 to 0x3B: 1 joined, 0 not) and returns how many have |
| `func_008229C0` | Leaves the session through the library's plain exit (leave_online_session uses its online exit) and clears the "session ready" flags |
| `leave_online_session` | Leaves the online session and clears the "session ready" flags |
| `configure_network_backend` | Starts the PlayStation 2's network module |
| `set_session_time_clamped` | Stores the time t in gSessionTime, kept between 0 and 0x405F76F8 (which time it is has not been proven) |
| `func_00822DC0` | Copies the 0x800 bytes at D_008B4C40 to dst (the joined room screen copies them into its page) |
| `clamp_time_value` | Stores t in gClampedTime, at most 999,999,999 (which time it is has not been proven) |
| `get_stored_times` | Gives the two stored times: gSessionTime in \*a, gClampedTime in \*b |
| `count_result_record_lines` | Counts the lines of text the result records need, over up to 128 records of 16 bytes: a record of kind 1 takes one line, one of kind 2 the number D_00824640 ... |
| `format_aq_record_text` | Writes a record as one line of text: the hours (at most 99) and minutes it happened at, and the name of the event |
| `Result_FormatRecordLines` | Writes the three lines of text the results screen shows for record r: when it happened (hours, at most 99, and minutes), and what happened, by the record's ... |
| `copy_record_label_one_line` | Copies the map label id (a place name) into dst with its line breaks turned into spaces, so it fits on one line; dst is empty when there is no such label |
| `MatchPlayer_IsCoded` | Answers 1 when the match player whose id byte is id is a computer player ("coded": in use, with its coded byte set), else 0 |
| `MatchPlayer_Set` | Fills match player slot id (0 to 3): in use, state 1, its code, the user id (8 bytes) and handle (0x14 bytes) |
| `MatchPlayer_Get` | Copies match player slot id's code, coded byte, user id and handle out, and returns its flag |
| `MatchPlayer_GetNames` | Copies the user id and handle of the match player whose id byte is id out |
| `MatchPlayer_SetState` | Sets the state of the match player in use whose id byte is id |
| `MatchPlayer_GetState` | Answers the state of the match player in use whose id byte is id, or 0 when there is none |
| `set_network_auxiliary_flag_byte` | Stores v in gNetAuxFlag (only get_network_auxiliary_flag_byte reads it; what it is for is not proven) |
| `get_network_auxiliary_flag_byte` | Answers the byte set_network_auxiliary_flag_byte stored |
| `clear_saved_session_record` | Clears slot list i of the top menu (12 bytes each at 0x4154 in the system save, gSystemSave) |
| `count_free_name_rows` | Counts the free rows of the settings file's table of 50 names (CNFile) |
| `lookup_session_name` | Looks a player up in the table of 50 names by their user id (8 bytes) |
| `MatchPlayer_SetFlag` | Sets the flag of the match player whose id byte is id |
| `func_008244F0` | Stores v in D_008B910C (game_start.c sets it to 1, lobby_server_connect.c to 3; what it stands for is not proven) |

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
| `Result_FormatRecordLines` | Hands its four inputs on to Result_FormatRecordLinesFromTexts, File 2's writer of a record's three lines |
| `Result_FormatRecordLinesFromTexts` | Writes the three lines of text for results record r into line1, line2 and line3; the room's detail page shows them (get_result_text_line asks for them) |
| `NetAuxFlag_GetF2` | Always answers 0 (File 1's get_network_auxiliary_flag_byte answers the byte its setter stored) |

Made by `tools/signs.py`.
