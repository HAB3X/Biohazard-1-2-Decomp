# Sound

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **sound**

**This folder:** Sound effects and music.

## How it works

- Plays sound effects and music by sending commands to the sound driver, a program on the console's second processor.
- The game queues commands (up to 32) during a frame, packs them into bytes, and sends them all at once each frame.
- Commands set the effects' loudness (0 silent to 256 full, from the options), stop or mute every sound, pick stereo or mono, and set the echo (reverb).
- Sound banks (a room's set of effects) are loaded from ADXSND.AFS into numbered places; disc partition 3 lists 420 bank names.
- Music (BGM.AFS) and voices (PL00_VO.AFS) are read from disc as they play; CRI's ADX sound library is in libraries/cri/adx. What some driver commands do (0x35, state value 0x10) is not known yet.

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
| `wake_thread_on_alarm` | SdrDelayThread's alarm: when the time is up, wakes the job ("thread") that is sleeping there, then lets the processor take interrupts (signals from the ... |
| `SdrDelayThread` | Waits a short time by putting the calling job to sleep until an alarm wakes it |
| `sdr_initDev` | Connects the remote call channel id to cd, trying again (a line's wait at a time) until the IOP's side of the sound driver is up |
| `SdrInit` | Starts the sound driver: empties the queue, connects both channels (ClientData sends commands, D_00292F40 asks for the state) and makes their two locks ... |
| `cb_sifRpc` | Runs when a remote call has finished: opens its lock again (the lock's number comes as the parameter) |
| `SdrGetStateSend` | Asks the driver for one of its state values (cmd), sending arg with it |
| `init_sdr_audio_control` | Starts the sound driver at power-on, asks for its state value 0x10 (what that value holds is not known yet), turns the sound on (not muted) and empties the ... |
| `init_engine_audio_and_banks` | Starts the sound driver and the sound bank load queue (init_sdr_audio_control) |
| `clear_sound_bank_queue` | Empties the sound bank load queue and points its load buffer (D_00295B48 is gSoundBankQueue.buffer) 512 KB (0x80000 bytes) into the work memory |
| `query_sound_bank_request_state` | Answers whether sound bank i has loaded: 0 when no load was ever queued for it (its sounds play at once), 1 when its load has finished (state 2 in the queue's ... |
| `close_sound_bank_loader` | Closes the sound bank file being read (if one is open) and empties the load queue |
| `SdrSeReq` | Queues a sound effect to play |
| `SdrSeCancel` | Stops a sound effect: drops its requests still in the queue and queues a stop (command 8), unless a stop for it is already queued |
| `SdrSeChg` | Queues a change to a playing sound's volume, pan or pitch (below 0: leave it as it is) |
| `SdrSeMasterVol` | Queues a change of the loudness of all sound effects (command 0x29): vol 0 silent to 256 full, from the OPTIONS menu's effect volume (set_sound_effect_volume) |
| `SdrMasterVol` | Queues a change of the loudness of one of the driver's channels ch (command 0x4C), vol as in SdrSeMasterVol |
| `SdrAllStop` | Queues a command that stops every sound (command 0x40) |
| `SdrAllMute` | Queues a command that silences every sound (mute not 0) or lets them play again (0) (command 0x41) |
| `SdrSetOutputMode` | Queues the sound output: stereo (1) or mono (0) (command 0x42) |
| `pack_sdr_se_command_with_optional_fields` | Packs a sound effect command into the send bytes: its 4-byte word, then only the parts its command number says are given (a the volume, b the pan, c a 2-byte ... |
| `pack_sdr_word_and_payload` | Packs command 0x35 (what it asks the driver to do is not known yet) into the send bytes: its 4-byte word and three more bytes, then the end mark |
| `makebuff8` | Packs a command of up to 8 bytes into the send bytes: up to 4 bytes of its word, then up to 4 more, then the end mark |
| `makebuff` | Packs the first len bytes (up to 4) of a command word into the send bytes, then the end mark |
| `makebuff_ext` | Packs the first len bytes of a command that goes on for total bytes, with no end mark yet (the caller adds the rest) |
| `sending_req` | Packs one queued command into the send bytes; its command number says how many bytes it takes |
| `SdrSendReq` | Sends the queued commands to the driver, once a frame: packs every queued command, then sends the bytes in one remote call; the call's end opens the lock again |
| `flSndControll` | Sends the queued sound commands to the driver (SdrSendReq) |
| `SdrPortClr` | Queues a command (0x4A) that empties the driver's numbered place `port` (where a sound bank sits), so a new bank can go in |
| `sdr_dmaadr_set` | Queues the three blocks of a sound bank (command 0x4F each: its place in main memory and its size), which the driver then copies across itself |
| `SdrDmaLoadReq` | Queues the load of sound bank `bank` from main memory: its header, its sound table and its sounds (each on a 16-byte boundary, under 2 MB) |
| `SdrChkSendReq` | Answers whether the last send has finished: 0 when it has; with nowait, 1 when it has not (else it waits) |
| `SdrGetStateReceive` | Answers the state value SdrGetStateSend asked for, once it has come (with nowait, -1 when it has not yet) |
| `SdrGetState` | Asks the driver for state value cmd and waits for the answer |
| `SdrSetRev` | Queues the echo (reverb) settings of core 0 to 2 of the sound chip (the SPU2): the echo's kind (0 to 9), depth (how loud the echo is, a 16-bit number), delay ... |

### [sebank.c](sebank.c)

| Function | What it does |
|---|---|
| `find_archive_name_in_table` | Finds a file's place in a disc partition's list of names |
| `lookup_sound_archive_name` | Answers a sound or movie file's place in the disc's list of sound names, or -1 when it is not listed |
| `find_sound_archive_member` | Answers a sound bank file's place in disc partition 3's list of 420 names, or -1 when it is not there |
| `enqueue_sound_bank_load` | Adds a request to the queue of banks to load: load the sound bank file `name` into the driver's numbered place `slot`. Only the name's first 15 letters are kept |
| `pop_sound_bank_queue_slot` | Takes the next request off the bank queue (eight places, used round and round) |
| `queue_sound_bank_transfers` | Sends a loaded .snd file to the sound driver as bank `slot`, and keeps the bank's table of sounds for the game to play from |
| `SoundBank_ServiceQueue` | Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver, a step at a time, so loading a bank never stops the ... |
| `SoundBank_ServiceQueueF2` | Once a frame, works on the bank queue: reads the next queued bank's file and sends it to the sound driver |
| `adxm_lock_counted` | While a movie plays, takes CRI's sound library lock (ADXM_Lock: while held, CRI's code that streams the movie and its sound waits), so a disc read or a sound ... |
| `adxm_unlock_counted` | Undoes adxm_lock_counted: counts one call down and lets go of CRI's sound library lock on the last one (the count never goes below 0) |
| `install_sound_bank_and_wait` | Sends a loaded bank to the sound driver as place `slot` and waits until the driver has it; the game stops for that time |
| `read_snd_file_and_install_bank` | Reads a bank's .snd file into the work memory and installs it in the given place now, waiting for both |
| `load_common_sound_bank` | Installs the bank "common" (the menu sounds) in place 0 |
| `flSndSetRev` | Sets the echo (reverb) of one of the sound chip's cores: its kind, depth (how loud the echo is), delay and feedback (how long it rings on), in the driver's own ... |
| `load_front_end_sound_bank` | Loads a menu screen's own sounds into place 12 and sets the echo (reverb kind 4 on core 1) for it |
| `load_start_sound_bank` | Loads the start screens' sounds (bank "start") |
| `play_bank_sound` | Plays sound `id` of sound effect bank `bank`, then each sound chained after it in the bank's table |
| `change_bank_sound` | Changes sound `id` of bank `bank` (and those chained after it) while it plays: used for sounds that move, such as a room sound as the camera turns |
| `request_sound_default_params` | Plays a sound effect with the volume and pan (left-right place) its table gives |
| `attenuate_spatial_sound_and_request` | Plays a sound effect at place pos, as loud and as far left or right as the listener hears it from there |
| `request_bank12_actor_sound` | Plays sound id of bank 12 (on a menu screen, that screen's sounds) at a character's place |
| `request_bank12_random_actor_sound` | Plays at character o's place one of the two bank 12 sounds of that character, picked at random: sounds 10 and 11 for Kevin, Mark, George and David, 12 and 13 ... |
| `play_other_room_character_sound` | Lets you hear another player who is in a different room from yours but no more than 2000 game units away |
| `reserve_room_sound_record` | Starts a sound placed in the room: takes the first free one of the four room sound records for sound id at pos |
| `service_room_sound_following_actor` | Runs one room sound that follows an object: starts the record's bank 2 sound at the object's place (the object is in unk24; copy_sound_source_position gives ... |
| `request_bank8_sound_at_pos` | Plays sound id of player `bank`'s weapon sounds (bank 8 + player) at pos |
| `request_class1_actor_sound` | Plays sound id of bank 13 (the NPCs' sounds) at an NPC's place; for anyone else nothing plays |
| `request_bank2_sound_unremapped` | Plays sound id of bank 2 at pos, or unplaced when pos is none, without the scenario's own sound numbers |
| `request_bank1_sound_at_pos` | Plays a bank 1 sound at a position (with fall-off table 2), or with its table's settings when no position is given |
| `test_actor_sound_selector_not_one` | Answers 1 when the kind of floor under the actor is anything but kind 1, else 0 |
| `request_spatial_actor_sound_bank12` | Plays sound se of bank 12 (the room's enemies' sounds) at o's place, when either of two numbers in o is set: its first unk554 byte (passed on as the sound's ... |
| `play_bank_sound_default` | Plays sound id of the given bank with the settings its table gives |
| `request_bank_zero_sound_event_zero` | Plays the menu's "chosen" sound (sound 0 of bank 0, the menu sounds) |
| `request_bank_zero_sound_event_one` | Plays the menu's "back" sound (sound 1 of bank 0) |
| `request_bank_zero_sound_event_two` | Plays the menu's "cursor moved" sound (sound 2 of bank 0) |
| `request_bank_zero_sound_event_three` | Plays the menu's "not allowed" sound (sound 3 of bank 0) |
| `request_bank_zero_sound_event_four` | Plays sound 4 of bank 0, the item menu's sound for its swap and store choices |
| `request_bank_twelve_sound_by_event` | Plays sound id of bank 12 (on a menu screen, that screen's own sounds) with its table's settings |
| `request_bank12_sound_by_event` | Plays sound id of bank 12 with its table's settings: a second copy of request_bank_twelve_sound_by_event, built from the same code (the original program has ... |
| `remap_sound_event_by_scenario` | Swaps a bank 2 sound number for the one the current scenario uses: each scenario has its own table (D_73D0D0 and the others), giving for each sound number the ... |
| `request_bank2_sound_remapped` | Plays scenario sound id: bank 2's sound for it in this scenario (remap_sound_event_by_scenario; 0xFF: none, so nothing plays), at pos if given, else unplaced |
| `request_random_actor_sound_variant` | Plays one of two sounds at random at a character: for a player, sound 1 or 2 of their own bank (4 + player); for an NPC, sound 0 or 1 of the NPC bank 13 ... |
| `request_class0_actor_sound` | Plays a player's own sound se (from their bank, 4 + player) at their place; for anyone else nothing plays ("class 0" in the name is the player type) |
| `get_footstep_sound_offset` | Answers where a character's own footstep sounds start in bank 3: the step's sound number is added to it |
| `play_footstep_sound` | Plays a character's footstep from bank 3 at its feet |
| `install_merged_sound_bank_and_wait` | Puts the room's enemy sound pieces together into one bank in work (combine_sound_payloads) and sends it to the driver as place `slot`, waiting until the driver ... |
| `combine_sound_payloads` | Builds the room's enemy sound bank and sends it to the driver as place `slot`. The staged file in the work memory (stage_enemy_sound_bank_data) gives the sound ... |
| `stage_enemy_sound_bank_data` | Sets up the staged enemy sound file in the work memory from the two shared files just read (src holds both): first a 64-byte header, then enemy.tq (size bytes) ... |
| `flSndJointInit` | Starts a merged sound bank (the room's enemy sounds) by recording where the sound headers and the waves go and clearing the counts |
| `load_s01_npc00_sound_bank_slot13` | Loads the NPC sound bank s01_npc00 (the sounds of the people who are not players) into place 13, waiting for it |
| `flSndAllStop` | Stops every sound on the sound driver |
| `merge_sound_bank_metadata` | Combines the headers of several sound banks (one per enemy kind in the room) into the single header of the merged bank |
| `install_room_sound_bank_3` | Sends a loaded bank into place 3 (the footsteps' bank) and waits until the driver has it |
| `install_room_sound_bank_2` | Sends a loaded bank into place 2 (the scenario's sound effects) and waits until the driver has it |
| `request_bank1_sound_no_owner` | Plays sound id of bank 1 (the game's own effects) at pos when one is given, else with its table's settings; "no owner" because no character is passed |
| `request_class1_actor_sound_bank13` | Plays sound se of bank 13 (the NPC sounds) at an NPC's place; anyone else makes no sound |
| `request_actor_sound_or_class1_remap` | Plays the sound se of a character's weapon |
| `request_actor_sound_by_type` | Plays a character's sound se at its place |
| `dispatch_packed_actor_sound` | Plays the sound a packed sound number ev asks for |
| `play_collection_picture_sound` | Plays track i of the COLLECTION's soundtrack window (the tracks you have bought) |
| `route_packed_sound_byte` | Plays packed sound number ev (as dispatch_packed_actor_sound reads it) for o |
| `play_health_state_sound` | Plays a bank 1 sound that depends on how hurt our character is: a 0 plays sound 0, any other a sound 1; when health is under 40% of its most, sound 2 and 3 ... |
| `load_download_sound_bank` | Loads the download screen's sounds (bank "download") |
| `FrontEnd_LoadSoundBank2` | Loads the results screen's sounds (bank "result") |
| `load_shop_sound_bank` | Loads the shop's sounds (bank "shop") |
| `service_room_sound_retrigger` | Runs one repeating room sound, such as a call heard now and then (room sound kind 1: thingdef.c's table D_002170D0 gives it to a record, which runs it every ... |
| `is_owner_active` | Answers 1 when the actor an attack's owner reference names (the first pair, else the second) is still there and active; 0 when it is missing, when a player or ... |
| `lookup_room_part_name` | Answers a file's place in the list of 1,397 room part names (gRoomPartNames), or -1 |

### [sebank_tables_f1.c](sebank_tables_f1.c)

**File 1 only.**

### [sebank_tables_f2.c](sebank_tables_f2.c)

**File 2 only.**

### [sound_p.c](sound_p.c)

| Function | What it does |
|---|---|
| `Sound_StageBank` | Sound_StageBank: sets a loaded sound file aside to be joined with the others |

Made by `tools/signs.py`.
