# Offline mode

**You are in:** [start](../README.md) > [src](..) > **offline mode**

**This folder:** Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `Single_ForwardControlMsg` | The message's data and player are read first, and the record is filled through rec, a second name for buf |

### [item_request_f2.c](item_request_f2.c)

**File 2 only.**

### [single.c](single.c)

| Function | What it does |
|---|---|
| `clear_single_room_navigation_banks` | Clears the offline game's table of links between rooms and each room's route notes |
| `reset_offline_session` | Sets up the offline game's stand-in session from nothing: clears its work, marks the three room tables empty (0xFF) and gives each message queue its memory |
| `func_008201D0` | Starts the offline game's stand-in session and notes in the options (sessionReady) that it is up |
| `func_00820200` | Runs the offline game's stand-in session, once a frame while playing offline |
| `mark_players_in_session` | Marks the first gCharacterCount players as in the session (gPartnerWork.unk38) and answers how many that is |
| `activate_single_local_peer_zero` | Starts the offline session with us as player 0: marks it running and notes the start time |
| `drain_single_control_packet_slots` | Hands each control message queued for player n to the control message handler, then empties the queue |
| `drain_single_gameplay_packet_slots` | Hands each gameplay message queued for player n to the gameplay message handler, then empties the queue |
| `drain_nine_single_local_channels` | Empties the control queues (which 1) or the gameplay queues (which 0) of players 1 to 9, handing each message on |
| `flush_and_reset_single_peer_accumulators` | Sends what the four outgoing message buffers hold, and empties them |
| `func_00820820` | While the session runs: sends what the players' buffers hold, and adds the frame's byte count to the total |
| `func_00825E30` | Sets up the offline game's rooms from the room script (the r%03d.sgl file); mode 2 sets them up without starting them |
| `get_script_room_table` | Where the room script's table of rooms is (word 2 of the script holds its distance from the start) |
| `get_script_room_count` | How many rooms the room script's table lists |
| `get_script_room_entry` | Entry i of the room script's table of rooms (NULL past the end) |
| `get_script_room_block` | The data block of room entry i (NULL when it has none) |
| `find_script_room_entry` | The room script's entry for room a, variant b (NULL when there is none) |
| `get_single_resource_variant_or_minus_one` | The variant chosen for room a's entry b (its unk8), or -1 when there is no such entry |
| `select_single_resource_variant` | Chooses variant n (0-3) for room a's entry b, and has every partner (a computer-run character) think again |
| `get_script_place_count` | How many places (64 bytes each) room entry i's block holds |
| `get_script_room_offset_table` | Room entry i's table of 16 distances, from the second word of its block |
| `func_008263B0` | Turns each room's 16 distances into addresses, once, when the room script is loaded |
| `get_script_link_table` | Where the room script's table of links between rooms is (word 1 of the script holds its distance from the start) |
| `get_script_link_count` | How many links the table holds |
| `get_script_links` | Where the link records (12 bytes each) start |
| `get_script_links_end` | Where the link records end |
| `get_script_link_matrix` | What follows the link records: a table of count x count bytes (which room links to which), in whole words |
| `get_script_places` | Where room entry i's places start (12 bytes into its block) |
| `get_script_places_end` | Where room entry i's places end (its routes follow) |
| `get_script_switch_count` | How many switches room entry i has, kept after the first part of its block (the block's first word is that part's size) |
| `get_script_switches` | Where room entry i's switches start (after their count) |
| `get_script_second_part` | Where the second part of room entry i's block starts: the word that holds the switch count |
| `append_single_packet_to_fixed_local_slot` | Puts a message in its receiver's queue (gameplay or control): offline, every message stays on this console |
| `wrap_and_append_single_outgoing_message` | Sends a message offline: kind 0 to one player, kind 1 to everyone |
| `emit_single_room_owner_deltas` | Tells the players which rooms changed their four players since last time, as the room owners' change message (up to 8 rooms a message) |
| `func_00821750` | Answers whether this session passes room changes between the players (gPartnerWork.unk5) |
| `func_00821D00` | Answers whether player i is in the session |
| `func_00821D20` | Which player is in a room, or -1 when nobody is |
| `enqueue_single_local_actor_transform` | Sends our player's place and heading to player to |
| `apply_single_addressed_actor_transform` | Takes a place message meant for us: puts its sender there |
| `Single_IgnoreChannel6Message` | Does nothing: offline there is no player list to take in (channel 6, kind 1, in state 7) |
| `SaveNetFile_init` | Ends the offline session: clears the options' sessionReady and unk3B. (The name is Monster Hunter's, from its symbols: "save net file init".) |
| `func_00821C30` | Answers whether player p (0-3) is the first one in the current room |
| `func_00821C80` | Answers whether player p (0-3) is in the current room |
| `func_00821170` | Sends message m to player to (1-9; 10 counts as 8): for players 1-4 (kind 0) it is queued, else sent now when there is room |
| `coalesce_single_outgoing_peer_message` | Queues m for player to (1-4), 4 bytes at a time; for any other player it is sent now |
| `func_00821950` | Player p (only 0, as written) enters a room: the room's owner adds them to that room's four players (D_0083B960) and takes them out of any other room's (take), ... |
| `dispatch_single_gameplay_message` | Acts on a gameplay message that arrived on channel n (1 to 9), as the online code would; m[2] is who sent it |
| `dispatch_single_control_channel` | Acts on a control message that arrived on channel n: 1 to 4 and 7 go on to Single_ForwardControlMsg; 8 is ignored |
| `send_item_request_reply` | Answers player to's item request req with r, as the server would online |
| `func_00821D60` | Answers an item request offline, as the server would online: reserve an item, take it, or let it go, by the kind in the message |
| `apply_single_received_owner_deltas` | Takes the rooms' four players from a message: entries of a room number and its 4 player bytes |
| `sync_host_sub` | Acts on a message passed on from player to, by its type (data[3]): 0 an item request (answered), 1 a time reply, 2 another player's place, 3 a scenario flag ... |
| `func_00821B10` | Player 0 leaves a room: tells the others which room they are in (gone 0), or takes them out of the room's list (D_0083B960) when room changes are passed on |

### [single_const_tables_f1.c](single_const_tables_f1.c)

**File 1 only.**

### [single_const_tables_f2.c](single_const_tables_f2.c)

**File 2 only.**

### [single_messages.c](single_messages.c)

### [single_ptr_tables_f1.c](single_ptr_tables_f1.c)

**File 1 only.**

### [single_ptr_tables_f2.c](single_ptr_tables_f2.c)

**File 2 only.**

### [single_table_data_f1.c](single_table_data_f1.c)

**File 1 only.**

### [single_table_data_f2.c](single_table_data_f2.c)

**File 2 only.**

### [stubs_f2.c](stubs_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Partner_DoNothingF2` | Partner_DoNothingF2: does nothing |
| `func_007EDE80` | func_007EDE80: does nothing, and nothing in the code calls it or keeps its address: an empty function left in the game |

Made by `tools/signs.py`.
