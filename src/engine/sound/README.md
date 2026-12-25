# Sound

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **sound**

**This folder:** Sound effects and music.

Built into the main executable, SUBMAIN.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [camq0.c](camq0.c)

| Function | What it does |
|---|---|
| `request_card_confirm_sound` | request_card_confirm_sound: plays the menu's "chosen" sound (sound 0 of sound set 0) |
| `Sound_PlayCursor` | Sound_PlayCursor: plays the menu's "cursor moved" sound (sound 2 of sound set 0) |

### [delay_thread_f2.c](delay_thread_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `SdrDelayThread` | SdrDelayThread: makes the sound code wait for a short time without holding the rest of the game up (Sdr: sound driver) |

### [enemy_sound_files_f1.c](enemy_sound_files_f1.c)

**File 1 only.**

### [enemy_sound_files_f2.c](enemy_sound_files_f2.c)

**File 2 only.**

### [enemysnd.c](enemysnd.c)

| Function | What it does |
|---|---|
| `clear_enemy_sound_state` | clear_enemy_sound_state: starts the loading of enemy sounds over from its first step |
| `load_enemy_sounds_step` | load_enemy_sounds_step: loads the sounds of the enemies in the room being entered, one step a call |

### [motion_sound_choices_f1.c](motion_sound_choices_f1.c)

**File 1 only.**

### [motion_sound_choices_f2.c](motion_sound_choices_f2.c)

**File 2 only.**

### [sdr.c](sdr.c)

| Function | What it does |
|---|---|
| `sdr_initQue` | Empties the command queue: clears the read, write and send places and marks all 32 slots free |
| `wake_thread_on_alarm` | SdrDelayThread's alarm: wakes the thread that is waiting there |
| `SdrDelayThread` | Waits `hsync` lines of the TV picture (horizontal blanks: about 15,700 a second) by sleeping until an alarm wakes it |
| `sdr_initDev` | Connects the remote call channel id to cd, trying again (a line's wait at a time) until the IOP's side of the sound driver is up |
| `SdrInit` | Starts the sound driver: empties the queue, connects both channels and makes their two locks |
| `cb_sifRpc` | Runs when a remote call has finished: opens its lock again (the lock's number comes as the parameter) |
| `SdrGetStateSend` | Asks the driver for one of its state values (cmd); the answer arrives in D_00292FC0 |
| `init_sdr_audio_control` | Starts the sound driver at boot, asks for its state, turns the sound on and empties the sound bank load queue |
| `init_engine_audio_and_banks` | Starts the sound driver and the sound bank load queue (init_sdr_audio_control) |
| `clear_sound_bank_queue` | Empties the sound bank load queue and points its buffer at the load area in the work memory |
| `query_sound_bank_request_state` | Answers whether sound bank i has loaded: 0 when no load was ever queued for it (its sounds play at once), 1 when its load has finished, -1 while it is still ... |
| `close_sound_bank_loader` | Closes the sound bank file being read (if one is open) and empties the load queue |
| `SdrSeReq` | Queues a sound effect to play: key is bank &lt;&lt; 16 \| sound &lt;&lt; 8 \| a third byte |
| `SdrSeCancel` | Stops a sound effect: drops its requests still in the queue and queues a stop (command 8), unless a stop for it is already queued |
| `SdrSeChg` | Queues a change to a playing sound's volume, pan or pitch (below 0: leave it as it is) |
| `SdrSeMasterVol` | Queues a change of the loudness of all sound effects |
| `SdrMasterVol` | Queues a change of the loudness of channel ch |
| `SdrAllStop` | Queues a command that stops every sound |
| `SdrAllMute` | Queues a command that silences every sound (mute not 0) or lets them play again (0) |
| `SdrSetOutputMode` | Queues the sound output: stereo (1) or mono (0) |
| `pack_sdr_se_command_with_optional_fields` | Packs a sound effect command into the send bytes: its 4-byte word, then only the parts its command number says are given (volume, pan, a 2-byte pitch), then ... |
| `pack_sdr_word_and_payload` | Packs command 0x35 into the send bytes: its 4-byte word and three more bytes, then the end mark |
| `makebuff8` | Packs a command of up to 8 bytes into the send bytes: up to 4 bytes of its word, then up to 4 more, then the end mark |
| `makebuff` | Packs the first len bytes (up to 4) of a command word into the send bytes, then the end mark |
| `makebuff_ext` | Packs the first len bytes of a command that goes on for total bytes, with no end mark yet (the caller adds the rest) |
| `sending_req` | Packs one queued command into the send bytes; its command number says how many bytes it takes |
| `SdrSendReq` | Sends the queued commands to the driver, once a frame: packs every queued command, then sends the bytes in one remote call; the call's end opens the lock again |
| `flSndControll` | Sends the queued sound commands to the driver (SdrSendReq) |
| `SdrPortClr` | Queues a command that clears sound port `port`. Name: from the game's own text ("SDR: SdrPortClr: Warning: sndque") |
| `sdr_dmaadr_set` | Queues the three blocks of a sound bank (command 0x4F each: its place in main memory and its size), which the driver then copies across itself |
| `SdrDmaLoadReq` | Queues the load of sound bank `bank` from main memory: its header, its sound table and its sounds (each on a 16-byte boundary, under 2 MB) |
| `SdrChkSendReq` | Answers whether the last send has finished: 0 when it has; with nowait, 1 when it has not (else it waits) |
| `SdrGetStateReceive` | Answers the state value SdrGetStateSend asked for, once it has come (with nowait, -1 when it has not yet) |
| `SdrGetState` | Asks the driver for state value cmd and waits for the answer |
| `SdrSetRev` | Queues the echo (reverb) settings of core 0 to 2 of the sound chip (the SPU2): the echo's kind (0 to 9), depth, delay and feedback |

### [sebank.c](sebank.c)

| Function | What it does |
|---|---|
| `find_archive_name_in_table` | Looks a file name up in a partition's name table (stored XORed with 0xFF) |
| `lookup_sound_archive_name` | Returns the index of a sound archive member in the game's name table, or a negative number when it is not listed |
| `find_sound_archive_member` | Looks a sound archive member name up in partition 3's table of 420 names |
| `enqueue_sound_bank_load` | Queues loading sound bank name into slot (-1 if it can't now) |
| `pop_sound_bank_queue_slot` | Takes the next request off the bank queue (eight places, used round and round) |
| `queue_sound_bank_transfers` | Send a loaded .snd file to the driver as bank `slot`; keeps its sound table for the game |
| `SoundBank_ServiceQueue` | Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver, a step at a time, so loading a bank never stops the ... |
| `adxm_lock_counted` | Takes the ADXM lock on the first call and counts each nested call |
| `adxm_unlock_counted` | Counts one nested lock down and releases the ADXM lock on the last one |
| `install_sound_bank_and_wait` | Sends a loaded bank to the sound driver as slot `slot` and waits until the driver has it |
| `read_snd_file_and_install_bank` | Reads a bank's .snd file into the load buffer and installs it in the given sound slot |
| `load_common_sound_bank` | Installs the common sound bank, in slot 0 |
| `flSndSetRev` | Sets the reverb mode, depth, delay and feedback of one sound core |
| `load_front_end_sound_bank` | The sound bank and reverb of a front-end screen |
| `load_start_sound_bank` | Loads front-end sound bank 0 |
| `play_bank_sound` | Plays sound `id` of sound effect bank `bank`, then the sounds chained after it |
| `change_bank_sound` | Changes sound `id` of bank `bank` (and those chained after it) as it plays: volume (scaled from the table's) and pan (-1: the table's), with the table's random ... |
| `request_sound_default_params` | Plays a sound effect with the volume and pan (left-right place) its table gives |
| `attenuate_spatial_sound_and_request` | Plays a sound effect at place pos: as loud and as far left or right as the listener hears it from there (falloff table k), once, or (once 0) with flag |
| `request_bank12_actor_sound` | Plays a sound from bank 12 at an actor's position |
| `request_bank12_random_actor_sound` | Plays at o one of two sounds of bank 12, picked at random from the pair of o's character |
| `play_other_room_character_sound` | Plays a nearby player's sound se (0: the one their held item asks for) when it isn't ours and is within 2000 of us |
| `reserve_room_sound_record` | Takes a free one of the four sound slots for bank 2's sound id at pos; a non-zero low byte of a sets unk3 to 3 |
| `service_room_sound_following_actor` | A slot's bank 2 sound: starts it at the position copy_sound_source_position gives for unk24, then keeps its volume and pan up to date every fifth frame |
| `request_bank8_sound_at_pos` | Plays a sound from bank 8 plus the given bank number at a position |
| `request_class1_actor_sound` | Plays a bank 13 sound at a type-1 actor's position; other actors make no sound |
| `request_bank2_sound_unremapped` | Plays sound id of bank 2, at pos when there is one |
| `request_bank1_sound_at_pos` | Plays a bank 1 sound at a position, or at default settings when no position is given |
| `test_actor_sound_selector_not_one` | Tells whether the floor sound under the actor (the low byte of func_5445D0's answer) is anything but 1 |
| `request_spatial_actor_sound_bank12` | Sound se of bank 12 at o's position, when o has a voice (unk554) or a flag (unk31[2], byte 0x33) |
| `play_bank_sound_default` | Plays a sound from the given bank with default settings |
| `request_bank_zero_sound_event_zero` | Plays sound 0 of bank 0 (a menu sound) with default settings |
| `request_bank_zero_sound_event_one` | Plays sound 1 of bank 0 with default settings |
| `request_bank_zero_sound_event_two` | Plays sound 2 of bank 0 with default settings |
| `request_bank_zero_sound_event_three` | Plays sound 3 of bank 0 with default settings |
| `request_bank_zero_sound_event_four` | Plays sound 4 of bank 0 with default settings |
| `request_bank_twelve_sound_by_event` | Plays sound id of bank 12 (a voice) with default settings |
| `request_bank12_sound_by_event` | Plays sound id of bank 12 with default settings; the same as request_bank_twelve_sound_by_event |
| `remap_sound_event_by_scenario` | File 2's scenarios and tables |
| `request_bank2_sound_remapped` | Plays a sound effect of bank 2 (remap_sound_event_by_scenario picks it; 0xFF: none), at pos if given |
| `request_random_actor_sound_variant` | One of two sounds at random: a player's own (1 or 2), or an enemy's (request_class1_actor_sound_bank13, 0 or 1) |
| `request_class0_actor_sound` | A player's own sound se (their bank, 4 + player) at their position |
| `get_footstep_sound_offset` | The footstep sound's offset for a character (NPCs by model, players by character and costume) |
| `play_footstep_sound` | A character's footstep (kind 0/1 left and right foot, 2, 3, 4): bank 3's sound for it (players add their floor's, get_footstep_sound_offset) at its feet, plus ... |
| `install_merged_sound_bank_and_wait` | Merges the pieces into work and sends them as bank slot (waiting until the driver has it) |
| `combine_sound_payloads` | Builds a bank's sound info table from two payloads and prepares the combined bank for the sound driver; returns -1 for a slot above 15 |
| `stage_enemy_sound_bank_data` | Gets the enemy sound bank ready to send: the bank's table and its first piece's waves, at the places its header gives (the table at 0x18, its size at 0x1C, the ... |
| `flSndJointInit` | Starts a merged sound bank by recording where the sequence and wave data go and clearing the counts |
| `load_s01_npc00_sound_bank_slot13` | Loads the sound bank s01_npc00 (from its name, the voices of the people who are not players) into slot 13 |
| `flSndAllStop` | Stops every sound on the sound driver |
| `merge_sound_bank_metadata` | Combines the headers of several sound banks into the single header of the merged bank: the waves, samples, sample sets and programs of each bank after the ones ... |
| `install_room_sound_bank_3` | Sends a bank into slot 3 (the room's) |
| `install_room_sound_bank_2` | Sends a bank into slot 2 |
| `request_bank1_sound_no_owner` | Plays sound id of bank 1: at pos when one is given, else with default settings |
| `request_class1_actor_sound_bank13` | Plays a bank 13 sound at a type-1 actor's position |
| `request_actor_sound_or_class1_remap` | A hit's sound se: an enemy's own (se 0, 6, 0x19: its sounds 6, 8, 9), or for a player the item in hand's (bank 8 + kind) when func_00584790 knows the item |
| `request_actor_sound_by_type` | A character's sound se at its position: a player's from its bank (8 + player; with rnd 1, se or the one after it at random), an NPC's or enemy's (types 2 and ... |
| `dispatch_packed_actor_sound` | Plays the sound a motion event asks for: bit 0x40 a player's own (request_class0_actor_sound), else request_actor_sound_by_type with bit 0x80 as its random ... |
| `play_collection_picture_sound` | Plays the sound of picture i of the collection's record viewer (entry i of D_557C00): stops every sound, then by the entry's kind plays a bank 12 sound (1), an ... |
| `route_packed_sound_byte` | Motion event ev for o, or for the thing it carries when o is a kind 9 |
| `play_health_state_sound` | Plays sound 0 (a = 0) or 1 of bank 1, or sound 2 or 3 when our character's health is under 40 % of its maximum |
| `load_download_sound_bank` | Loads front-end sound bank 1 |
| `FrontEnd_LoadSoundBank2` | Loads front-end sound bank 2 |
| `load_shop_sound_bank` | Loads front-end sound bank 3 |
| `service_room_sound_retrigger` | Runs one looping room sound: plays it, then replays it at fixed intervals until it is cleared |
| `is_owner_active` | Returns 1 when the actor the reference names exists and is not hidden or disabled: 0 when it is missing, has status bit 8 set (types 0 and 1), or has ... |
| `lookup_room_part_name` | Looks a file name up in the table of 1397 names at gRoomPartNames (the movie player's lookup) |

### [sebank_tables_f1.c](sebank_tables_f1.c)

**File 1 only.**

### [sebank_tables_f2.c](sebank_tables_f2.c)

**File 2 only.**

### [sound_p.c](sound_p.c)

| Function | What it does |
|---|---|
| `Sound_StageBank` | Sound_StageBank: sets a loaded sound file aside to be joined with the others |

Made by `tools/signs.py`.
