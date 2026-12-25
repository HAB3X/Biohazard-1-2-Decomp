# Offline mode

**You are in:** [start](../README.md) > [src](..) > **offline mode**

**This folder:** Playing offline: the game's messages without a network. The partners' AI is in game/partner_ai.

Built into SINGLE.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [aq09.c](aq09.c)

| Function | What it does |
|---|---|
| `Single_ForwardControlMsg` | Single_ForwardControlMsg: passes on another player's data when this console is the host |

### [item_request_f2.c](item_request_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_00821D60` | Code note: the request is read through a cast at each use, as the original does it |

### [single.c](single.c)

| Function | What it does |
|---|---|
| `clear_single_room_navigation_banks` | Clears the offline game's table of links between rooms and each room's route notes (memory banks: fixed blocks of memory) |
| `reset_offline_session` | Sets up the offline game's stand-in session from nothing |
| `func_008201D0` | Starts the offline game's stand-in session and notes in the options (sessionReady) that it is up |
| `func_00820200` | Runs the offline game's stand-in session, once a frame while playing offline |
| `mark_players_in_session` | Marks the first gCharacterCount players as in the session (gPartnerWork.unk38, one byte per player) and answers how many that is |
| `activate_single_local_peer_zero` | Starts the offline session with us as player 0: marks it running (unk4), turns on passing room changes (unk5), sets the free send buffers to 5 (unk3), notes ... |
| `drain_single_control_packet_slots` | Delivers the control messages waiting for player n: each goes to the control message handler, then the queue is emptied |
| `drain_single_gameplay_packet_slots` | Delivers the gameplay messages waiting for player n: each goes to the gameplay message handler, then the queue is emptied |
| `drain_nine_single_local_channels` | Empties the control queues (which 1) or the gameplay queues (which 0) of players 1 to 9, handing each message on |
| `flush_and_reset_single_peer_accumulators` | Sends what the four small outgoing buffers (one per player, D_0083B930) collected this frame, each as one message, then empties them |
| `func_00820820` | While the session runs: sends what the players' buffers hold, and adds the frame's byte count to the total |
| `func_00825E30` | Sets up the offline game's rooms from the room script (the r%03d.sgl file) |
| `get_script_room_table` | Where the room script's table of rooms is (word 2 of the script holds its distance from the start) |
| `get_script_room_count` | How many rooms the room script's table lists |
| `get_script_room_entry` | Entry i of the room script's table of rooms (NULL past the end) |
| `get_script_room_block` | The data block of room entry i (NULL when it has none) |
| `find_script_room_entry` | The room script's entry for room a, variant b (NULL when there is none) |
| `get_single_resource_variant_or_minus_one` | The variant chosen for room a's entry b (its unk8), or -1 when there is no such entry |
| `select_single_resource_variant` | Chooses variant n (0-3) for room a's entry b, and has every partner (a computer-run character) think again |
| `get_script_place_count` | How many places (64 bytes each) room entry i's block holds |
| `get_script_room_offset_table` | Room entry i's table of 16 distances, from the second word of its block |
| `func_008263B0` | Each room's table holds 16 distances: how many bytes from the start of the script each of its parts begins |
| `get_script_link_table` | Where the room script's table of links between rooms is (word 1 of the script holds its distance from the start) |
| `get_script_link_count` | How many links the table holds |
| `get_script_links` | Where the link records (12 bytes each) start |
| `get_script_links_end` | Where the link records end |
| `get_script_link_matrix` | What follows the link records: a table of count x count bytes (which room links to which), in whole words |
| `get_script_places` | Where room entry i's places start (12 bytes into its block) |
| `get_script_places_end` | Where room entry i's places end (its routes follow) |
| `get_script_switch_count` | How many switches room entry i has |
| `get_script_switches` | Where room entry i's switches start: two words (8 bytes) into the second part of its block, just after their count |
| `get_script_second_part` | Where the second part of room entry i's block starts (just after the first part, whose size in bytes is the block's first word) |
| `append_single_packet_to_fixed_local_slot` | Puts a message record in its receiver's queue: the gameplay queue for flags 0, else the control queue |
| `wrap_and_append_single_outgoing_message` | Sends a message offline: it is put in the receiver's queue and delivered next frame |
| `emit_single_room_owner_deltas` | Tells the other players which rooms' player lists changed since last time |
| `func_00821750` | Answers whether this session passes room changes between the players (gPartnerWork.unk5) |
| `func_00821D00` | Answers whether player i is in the session |
| `func_00821D20` | Which player is in a room, or -1 when nobody is |
| `enqueue_single_local_actor_transform` | Sends our player's place and heading to player to |
| `apply_single_addressed_actor_transform` | Takes a place message meant for us: puts its sender there |
| `Single_IgnoreChannel6Message` | Does nothing: offline there is no player list to take in (channel 6, kind 1, in state 7) |
| `SaveNetFile_init` | Ends the offline session: clears the options' sessionReady (the session is up) and unk3B (set to 2 as it starts) |
| `func_00821C30` | Answers whether player p (0-3) is the first one in the current room |
| `func_00821C80` | Answers whether player p (0-3) is in the current room |
| `func_00821170` | Sends message m to player to |
| `coalesce_single_outgoing_peer_message` | Adds message m to player to's small outgoing buffer, so several small messages go as one at the end of the frame (flush_and_reset_single_peer_accumulators) |
| `func_00821950` | Player p enters a room |
| `dispatch_single_gameplay_message` | Acts on a gameplay message that arrived on channel n (1 to 9), as the online code would; m[2] is who sent it |
| `dispatch_single_control_channel` | Acts on a control message that arrived on channel n: channels 1 to 4 and 7 go on to Single_ForwardControlMsg; channel 8 is ignored |
| `send_item_request_reply` | Answers another player's item request, as the server would online |
| `func_00821D60` | Answers an item request offline, as the server would online |
| `apply_single_received_owner_deltas` | Takes the rooms' four players from a message: entries of a room number and its 4 player bytes |
| `sync_host_sub` | Acts on a message passed on from player to, by its type (data[3]): 0 an item request (answered), 1 a time request (answered with the time), 2 a request for our ... |
| `func_00821B10` | Player 0 leaves a room |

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
