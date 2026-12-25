# Game session

**You are in:** [start](../../README.md) > [src](../..) > [online](..) > **game session**

**This folder:** An online game while it runs: joining it, passing messages, who owns which item.

## How it works

- An online game in progress: who is the host, which player is in which room, and the messages the consoles send each other.
- The host's console decides things all players share (items, the time, places, flags); the others send it requests and apply its answers.
- Each player has a user id (8 bytes) and a handle, the name they go by online (16 bytes). Up to 4 players are numbered 0 to 3.
- The server never reads the game messages; it copies them to everyone in the game (docs/NETWORK.md).

Built into GAME.BIN, NETAQ.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Folders here

| Folder | What it is | Functions in C |
|---|---|---|
| [keeping_players_in_step/](keeping_players_in_step) | Telling the other players of an online game what happens here, and acting on what they tell | 55 |

## Files here

### [aq02.c](aq02.c)

| Function | What it does |
|---|---|
| `init_AQWork` | init_AQWork: empties the lists of commands received from one sender, before an online game starts (AQ: the message queue between consoles) |

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `dispatch_received_gameplay_message` | Acts on one gameplay message m that came in on channel n from player m[2]: this is how you see the other players move, pick things up, change rooms and fight |
| `set_other_data` | Copies the data in control message m (a request from another console for the host: an item, the time, a place, a flag or a room change; at most 32 bytes) into ... |
| `dispatch_received_control_channel` | Acts on one control message d that came in on channel id during an online game: channels 1 to 4 and 7 carry a request for the host (an item, the time, a place, ... |

### [aq_items_f2.c](aq_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_007D3170` | Moves player a into room row of the map |
| `get_room_first_player` | Answers the first player listed in the room table (gRoomPlayers) for the room this console's player is in (gOptionsRoom, the room we are in; the table gives ... |
| `repeat_room_announcement` | Each frame of an online game: on the host, while gGame's byte 0x28 (a mark not known yet) is clear and the game runs (gGame's first byte is 2), when ... |
| `MatchPlayer_HasCode` | Answers 1 when one of the four match player places in use (the players of this online match) holds the code; the results text then reads that place's values |
| `MatchPlayer_GetNamesByCode` | Copies the user id (8 bytes) and handle (the name the player goes by online, 16 bytes) of the match player place (one of the four players of this online match) ... |
| `MatchPlayer_SetStateByCode` | Writes state into every match player place in use found by code (by player number id when code is 0) |
| `MatchPlayer_GetStateByCode` | Answers the state of the match player place in use found by code (by player number id when code is 0): whether the player can still be shown, as ... |

### [aq_labels.c](aq_labels.c)

### [aq_leaf.c](aq_leaf.c)

| Function | What it does |
|---|---|
| `send_peer_action_result_message` | Sends the host's answer to another player's request for a shared thing (an item to reserve, a place to take or put back): message 0, 7 bytes long |
| `unpack_bundled_messages` | Unpacks a bundle of character updates another console sent: hands each one to Char_ReceiveUpdate, which moves that console's character on this screen |
| `func_00820F20` | Answers 1 once this console is the session's host |
| `func_00820F30` | Does nothing |
| `apply_room_table_update` | Takes a room table update the host sent: which players are in which room |
| `func_008214A0` | Answers 1 when player i (0 to 3) is the first player listed in the room this console's player is in (gOptionsRoom, the room we are in), 0 otherwise, or when i ... |
| `func_008214F0` | Answers 1 when player i (0 to 3) is one of the four players listed in the room this console's player is in, else 0 (also for a room out of range: there are 128) |
| `func_00821570` | Answers whether player i is still in the online game: 1 yes, 0 no |
| `func_00821590` | Answers the first player listed in room i, or -1 when the room is empty or i is out of range (the map has 128 rooms) |
| `count_nonempty_peer_roster_slots` | Counts the players in the match: of the four places in the list of players' characters (gPeerCharacters), those in use (0xFF marks an empty place) |
| `save_players_to_boot_info` | Writes the match's players into gBootInfo, the record the game is started from: the first n players' character, costume and model; the other places are ... |
| `reset_aq_session_state` | reset_aq_session_state (aq: the message queue between consoles) |
| `start_online_session` | Asks the online library to join the online session and counts the try |
| `poll_session_up` | Checks each frame whether the session is up yet, while the game waits for the other players as an online game starts (GamePhase_WaitForOnlinePlayers calls it ... |
| `copy_room_table_to_snapshots` | Copies the room table (which players are in which of the 128 rooms) into its two copies: D_00825410, which joins and leaves change, and D_00825610, which holds ... |
| `get_next_received_command` | Gets the next message from another console that is due by now (from its second list when mode has its top mark, 0x80); 0 when none is due |
| `func_00822760` | Sends this frame's packet to the other consoles: when the session runs (D_00825CF4) and this frame queued anything (the session's message count, gAqState's ... |
| `refresh_joined_player_flags` | Notes which of the four players have joined, one mark each in the session notes (gAqState's bytes 0x38 to 0x3B: 1 joined, 0 not), and returns how many have |
| `func_008229C0` | Leaves the session through the library's plain exit, which leaves the online library switched on, and clears the "session ready" marks; leave_online_session ... |
| `leave_online_session` | Leaves the online session, switches the online library off and clears the "session ready" marks |
| `configure_network_backend` | Starts the PlayStation 2's network programs (the modules for the network hardware) and reads the list of network devices |
| `set_session_time_clamped` | Stores the time t in gSessionTime, kept between 0 and 1,079,998,200 (0x405F76F8: just under 10,000 hours in 30ths of a second, the same top the game uses for ... |
| `func_00822DC0` | Copies the 2,048 bytes (0x800) at D_008B4C40 to dst |
| `clamp_time_value` | Stores t in gClampedTime, at most 999,999,999 |
| `get_stored_times` | Gives the two stored values: gSessionTime (a time, see set_session_time_clamped) in \*a, gClampedTime (the score) in b |
| `count_result_record_lines` | Counts the lines of text the result records need |
| `format_aq_record_text` | format_aq_record_text (aq: the message queue between consoles) |
| `Result_FormatRecordLines` | Writes the three lines of text the results screen shows for result record r (one thing that happened in the match): when it happened (hours, at most 99, and ... |
| `copy_record_label_one_line` | Copies the map label id (a place name) into dst with its line breaks turned into spaces, so it fits on one line; dst is empty when there is no such label |
| `MatchPlayer_IsCoded` | Answers 1 when the match player with this id (the number that stands for the player in the match's records) is marked "coded" (in use, with its coded mark set; ... |
| `MatchPlayer_Set` | Fills match player slot id (0 to 3) as an online match is set up from the lobby's list of players (File 1's lobby calls it by its address, func_823FF0, in ... |
| `MatchPlayer_Get` | Copies match player slot id's code, coded mark, user id and handle out, and returns its flag (1 when the player was marked for the address book on the online ... |
| `MatchPlayer_GetNames` | Copies the user id and handle of the match player with this id out |
| `MatchPlayer_SetState` | Sets the state of the match player in use with this id |
| `MatchPlayer_GetState` | Answers the state of the match player in use with this id (see MatchPlayer_SetState), or 0 when there is none |
| `set_network_auxiliary_flag_byte` | Stores v in gNetAuxFlag (only get_network_auxiliary_flag_byte reads it; what it is for is not proven) |
| `get_network_auxiliary_flag_byte` | Answers the byte set_network_auxiliary_flag_byte stored |
| `clear_saved_session_record` | Clears the system save's 12-byte record for character i (12 bytes each, from byte 0x4154 of gSystemSave); what the record holds is not known yet, so the name, ... |
| `count_free_name_rows` | Counts the free rows of the address book: the settings file's table of 50 players (CNFile), each a user id and a handle |
| `lookup_session_name` | Looks a player up in the address book (the table of 50 players) by their user id (8 bytes) |
| `MatchPlayer_SetFlag` | Sets the flag of the match player with this id: the player was marked for the address book on the online results screen (ResultScreen_RunOnline) |
| `func_008244F0` | Stores v in D_008B910C (game_start.c sets it to 1, lobby_server_connect.c to 3; what it stands for is not proven) |

### [aq_msg.c](aq_msg.c)

| Function | What it does |
|---|---|
| `sync_host_sub` | Acts on a message another console passed on, by its type (data[3]): 0 an item request (answered), 1 a time request (answered with the time), 2 a request for ... |
| `route_outgoing_gameplay_message` | Sends a message from this console to the others |
| `coalesce_outgoing_peer_message` | Adds a message to player chan's small outgoing buffer (D_00825CC0), so several small messages go as one at the end of the frame ... |
| `flush_peer_message_accumulators` | Sends what the four small outgoing buffers collected this frame, each as one message with a 4-byte heading (its kind, length, sender and channel), then empties ... |
| `send_room_table_changes` | The host tells the other consoles which rooms' player lists changed |
| `func_00821130` | A player enters a room |
| `func_008212F0` | A player leaves a room |
| `func_00821400` | Tells the other consoles that any player (0 to 3) leaves their room, when the third number is 0: the "left a room" message (type 4, sub-kind 1, 8 bytes: type, ... |
| `remove_player_from_room` | Takes a player (0 to 3) out of their room's four places in the room lists (gRoomPlayers): the later places move up and the last becomes empty (0xFF) |
| `handle_shared_object_request` | Answers a request from another console for a shared thing, as the host |
| `apply_addressed_peer_actor_transform` | Takes a place message meant for us (the one send_my_position sends): puts its sender's character there, facing the way it gives (gPlayers' 0x92, the heading), ... |
| `func_00821B50` | Starts the online game session |
| `func_00821D60` | Runs the online session once a frame, before the game's own work |
| `func_00822180` | Keeps the online session going while the game loads a file (archive_files.c's service_online_file_load calls it by its address, func_822180): once for each new ... |
| `receive_session_packets` | Receives what came in over the network |
| `process_received_messages` | Hands on one waiting message from each of the nine senders (the channels 1 to 9 messages travel on: the four players and the session's own) |
| `enqueue_outgoing_net_message` | Puts a message in the library's send buffer |
| `func_007D4B30` | File 2's copy of build_play_statistics: fills the player's play summary from File 2's save (gSystemSave), which the lobby sends to the lobby server for other ... |
| `build_play_statistics` | Fills the player's play summary from the save (gSystemSave), which the lobby sends to the lobby server for other players to see (at log-in, ... |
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
| `func_007D4EC0` | func_007D4EC0: keeps two of the online option screen's values (the screen's own D_0062E298 and D_0062E299, passed in when the options are applied, ... |
| `func_007D4ED0` | func_007D4ED0: gives back the two option values func_007D4EC0 kept, each lowered by 1 (so a kept 1 comes back as 0), the way a screen's choices counted from 1 ... |
| `MatchPlayer_GetCharacterName` | MatchPlayer_GetCharacterName: gives the name of a player's character, as the online results screen writes the lines of the match's records ... |
| `MatchPlayer_ClearAll` | MatchPlayer_ClearAll: wipes the record of the four players of an online game and the values kept with it, before a new game is set up |

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Result_FormatRecordLines` | Hands its four inputs on to Result_FormatRecordLinesFromTexts, File 2's writer of a record's three lines |
| `Result_FormatRecordLinesFromTexts` | Writes the three lines of text for results record r into line1, line2 and line3; the room's detail page shows them (get_result_text_line asks for them) |
| `NetAuxFlag_GetF2` | Always answers 0 (File 1's get_network_auxiliary_flag_byte answers the byte its setter stored) |

Made by `tools/signs.py`.
