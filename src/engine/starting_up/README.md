# Starting up

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **starting up**

**This folder:** Starting the game, the options and running each frame.

## How it works

- Starts the game, keeps the options, and runs each frame.
- Start-up shows the boot picture on the 640 by 448 screen, then one step a frame (30 a second): the controller check, the hard disk check, the memory card check and the opening.
- It loads the title and select pictures (demo_com.tex, select.tex) into a texture cache of 256 slots, and unpacks the online update patch (up to 32 KB of fixes) when there is one.
- It also loads each room's .rdt file (roomdata.c), which holds the room's fixed cameras, sound banks, lights and trigger areas: from caprado's notes, not checked against our code (docs/FORMATS.md).
- Many pictures are packed with the game's own LZ scheme and unpacked here.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [boot.c](boot.c)

| Function | What it does |
|---|---|
| `init_boot_graphics_and_image` | Resets the graphics hardware, clears all of video memory, sets up the 640 by 448 screen and shows the boot picture near the bottom left (x 16, y 400) |

### [boot_f2.c](boot_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Boot_DrawNotice` | Draws the notice that is up while the game starts |
| `Boot_SequenceStep` | File 2's start-up sequence, one step a frame (30 a second): the pad check, the hard disk check, the memory card check, the violence warning, the two notice ... |

### [bootinit.c](bootinit.c)

| Function | What it does |
|---|---|
| `init_cached_render_mode` | Puts the drawing settings back to the game's defaults: fog off (set to run from 500 to 10000 game units away), no scissor (cut-off box), fade, scrolling or ... |
| `set_background_colour` | Paints the screen's empty background with preset colour i (0 black, 1 red, 2 green, 3 blue and so on, from gBackgroundColourPresets) and keeps the colour in ... |
| `lz_decompress_halfwords` | Unpacks a packed (LZ compressed) picture file |
| `normalize_asset_key_range` | Turns a room texture id into its place in the cache |
| `rescache_lookup_current` | Finds the loaded texture with this id (a room texture's id first turned into its cache place, normalize_asset_key_range) and returns its handle (the number the ... |
| `find_asset_handle_at_offset` | Finds the loaded texture n places after the current base id (set_current_asset_registry_key) and returns its handle; 0 when it is not loaded |
| `rescache_lookup_by_index_array` | Finds the texture of entry n (0 to 5) of a model's list of texture ids and returns its handle; 0 when the entry is past 5, is -1 (no texture) or is not loaded |
| `rescache_find_free_slot` | Returns the first empty slot of the 256-slot texture cache, or 0 (none) when the cache is full |
| `resource_release_low_high_handles` | Frees a texture handle |
| `rescache_decref_and_free` | Lets go of a cached texture once |
| `TexCache_FreeAll` | Frees every cached texture but slot 0 (the demo screens' shared picture) and clears the base id |
| `rescache_find_by_id_incref` | Finds the loaded texture with this id and counts one more user of it; 0 (none) when it is not loaded |
| `rescache_alloc_load_variantA` | Makes a texture from a TIM2 picture (Sony's picture file format) already in memory at addr, under this id |
| `rescache_alloc_load_variantB` | The same as rescache_alloc_load_variantA for a BMP picture (the Windows picture format) in memory: it answers the cache slot, or 0 (none) when the cache is ... |
| `load_demo_common_texture` | Loads the menus' shared picture (texture id 0, from the demo screens' picture file) unless it is loaded already |
| `reset_front_end_graphics` | Gets the screen ready for the menus: clears the drawing lists, paints the background black, resets the drawing settings, starts the letterbox and fade tasks ... |
| `load_demo_shared_textures` | Loads the three boot pictures from demo_com.tex as textures 1, 2 and 3 (their ids are in the table D_00218E70; their places in the unpacked file, 0, 263,232 ... |
| `PatchLoadinDNAS_Init` | Gets the update patch loading ready to start: sets its step (DR_NO_0), its two decoding counters (DP_r_no, DP_cnt) and its answer (DP_end) to 0 |
| `UpdatePatch_LoadStep` | Runs one step of unpacking the update patch: up to 32 KB (0x8000 bytes) of fixes to the game's code, downloaded online and kept in the save |
| `release_assets_by_key_range` | Lets go of the textures with ids first to first + n - 1, once each |
| `rescache2_release_by_handle` | Frees the cached texture with this handle at once, whatever its user count, and empties its slot (slot 0 is never touched) |
| `release_asset_key_range_from_pair_table` | Lets go of every texture in id range n |
| `release_common_ui_keys` | Lets go of the three boot pictures (textures 1 to 3) and packs the free memory together (flCompact) |
| `BootTask_End` | Ends the boot task: lets go of its three boot pictures |
| `load_demo_common_textures` | Loads the title screen's six pictures from demo_com.tex as textures 1 to 6 (their places in the unpacked file in the table D_00218E80, their ids in D_00218EA0) ... |
| `release_common_ui_keys_1_to_6` | Lets go of the title screen's pictures (textures 1 to 6 in File 1, 1 to 15 in File 2: the name has File 1's count) and packs the free memory together |
| `release_selection_textures` | Lets go of the n character select pictures (textures from 0x4200) and packs the free memory together |
| `set_current_asset_registry_key` | Sets the base id: the id that the next loads given id -1 use |
| `load_selection_textures_key_4200` | Loads the character select screen's pictures (data\rom\scene\pit_tex\select.tex, named by D_00238560, packed) as textures 0x4200 onward: n pictures, at the ... |
| `load_item_message_event_list` | Loads the event list (data\rom\scene\item_msg\evelist.dat) to addr, keeps its address in D_00306650 (the event list's place) and returns its size in bytes |
| `load_special_item_message_table` | Loads the special items' file (data\rom\scene\item_msg\spitem.dat) into buf and keeps its address in gMessageTable |
| `load_item_message_text_table` | Loads the item messages' file (data\rom\scene\item_msg\itmsg.dat) into buf and keeps its address in gLabelFile |
| `rescache_alloc_load_type4` | Makes a movie picture (a texture a movie plays into, Movie_CreateTexture(0)) under this id |
| `load_texture_file_by_id` | Loads a picture file as texture id and returns its handle |
| `build_numbered_asset_name` | Builds a numbered picture or model file name, such as DATA\ROM\TEX\PL\HIGH\HP05.TEX: kind 0 a texture, 1 a model; prefix is the folder and letters, n the ... |
| `build_numbered_asset_name_sub` | Builds a numbered picture or model file name with a second number, such as PL\LOW\P05_02 (the character and its version) |
| `build_room_texture_file_name` | Builds the file name of the current room's texture list: ST\R&lt;scenario>\R&lt;scenario>&lt;room>&lt;room variant> (.TEX for kind 0) |
| `build_room_asset_name` | Builds the file name ST\R&lt;room>\E&lt;room>&lt;a>&lt;b> (.TEX for kind 0), where n holds two numbers: a = n / 256 and b = n's remainder after dividing by 256 |
| `Effect_MakeFileName` | Builds the file name of effect n: EFFECT\ef&lt;n> (.TEX for kind 0) |
| `Effect_MakeDefFileName` | Builds the file name of effect list n: EFFECT\def&lt;n> (.TEX for kind 0) |
| `build_texture_file_name` | Returns the file name for a texture (kind 0) or a model (kind 1) by its id range; arg's low half is the number, its high half a second number |
| `Movie_GetTextureSize` | Answers whether a file is one of the two movie pictures: 0x40 (64 pixels) for MOVIE64.TM2, 0x80 (128) for MOVIE128.TM2, -1 for any other file |
| `load_texture_list_file` | Loads every picture a texture list file names, as textures id, id + 1 and on (-1: start at the base id) |
| `load_effect_texture_list` | Loads the scenario's effect pictures (texture list 0x2000) when the game reads loose files rather than its archives (the release always uses archives, so it ... |
| `load_effect_texture_list_2` | Loads the scenario's effect list pictures (texture list 0x2400) when the game reads loose files rather than its archives (the release always uses archives) |
| `load_default_texture_list_at_key_2500` | Loads the one list of the 0x2500 range (list 0; its file name is the single entry of D_0023A0A0) |
| `load_cutscene_texture_list_key_3000` | Loads cut scene n's pictures (texture list 0x3000 + n x 8) when the game reads loose files rather than its archives (the release always uses archives) |
| `register_texture_bytes` | Makes a texture from the TIM2 picture at tim under this id (-1: the base id) and returns its handle |
| `get_current_asset_registry_key` | Returns the base id: the id that loads given id -1 use |

### [bootinit_f2.c](bootinit_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Effect_MakeFileNameF2` | Effect_MakeFileNameF2: builds the disc name of an effect file (a picture or model in an EFFECT folder) from its number: the folder for the kind, then ... |
| `Effect_MakeDefFileNameF2` | Effect_MakeDefFileNameF2: the same as Effect_MakeFileNameF2, but the file's name starts "def" in place of "ef" ("EFFECT\def" and the number: ... |
| `load_event_list_to_addr` | load_event_list_to_addr: loads the event list (data\rom\scene\item_msg\evelist.dat: the texts of the events the player can find, kEventListFileName) from the ... |
| `load_event_list` | load_event_list: despite its name, loads the special items' messages (data\rom\scene\item_msg\spitem2.dat, kSpecialItemMessagesFileName) and remembers where ... |

### [bootinit_tables_f2.c](bootinit_tables_f2.c)

**File 2 only.**

### [boottask.c](boottask.c)

| Function | What it does |
|---|---|
| `run_boot_task` | The boot task's function, run once a frame by the frame loop (run_system_frame_step): the set-up on the first frame, then the boot sequence |
| `init_boot_task` | The boot task's first frame: loads SUBMAIN.BIN (overlay 0, a part of the program loaded when needed), starts the memory card code, the text and the common ... |
| `UpdatePatch_Poll` | Runs one step of loading the update patch until it gives an answer, and keeps the answer (gUpdatePatchResult) |
| `load_dnas_overlay_and_reset_patch` | Loads NETDNAS.BIN (overlay 4, the DNAS disc check's program) and starts the update patch loading from the beginning |
| `init_transition_frontend` | Sets the front end's pictures up again and loads the demo's shared pictures, ready for the title |
| `run_boot_sequence` | File 1's boot sequence, one step a frame after the boot task's first frame: the controllers, the hard disk check, the memory card check (it loads the save), ... |
| `run_boot_step` | Each frame after the boot task's first: runs the boot sequence |

### [character_motion_refs_f1.c](character_motion_refs_f1.c)

**File 1 only.**

### [empty_script.c](empty_script.c)

### [enemy_choices_f1.c](enemy_choices_f1.c)

**File 1 only.**

### [enemy_choices_f2.c](enemy_choices_f2.c)

**File 2 only.**

### [enemy_shape_lists_f1.c](enemy_shape_lists_f1.c)

**File 1 only.**

### [enemy_shape_lists_f2.c](enemy_shape_lists_f2.c)

**File 2 only.**

### [enemy_step_lists_f2.c](enemy_step_lists_f2.c)

**File 2 only.**

### [engine_const_tables_f1.c](engine_const_tables_f1.c)

**File 1 only.**

### [engine_const_tables_f2.c](engine_const_tables_f2.c)

**File 2 only.**

### [engine_param_tables_f1.c](engine_param_tables_f1.c)

**File 1 only.**

### [engine_param_tables_f2.c](engine_param_tables_f2.c)

**File 2 only.**

### [engine_table_data_f1.c](engine_table_data_f1.c)

**File 1 only.**

### [engine_table_data_f2.c](engine_table_data_f2.c)

**File 2 only.**

### [face_links_f1.c](face_links_f1.c)

**File 1 only.**

### [frame.c](frame.c)

| Function | What it does |
|---|---|
| `run_system_frame_step` | The main loop's one call per frame |
| `end_movie_playback` | Ends a movie: finishes Sofdec (CRI's movie player) and, when a movie was playing, stops the jobs ("threads") that CRI's ADX sound manager runs beside the game ... |
| `service_adx_vblank` | Runs CRI's ADX sound manager's work for the v-blank (the TV's 60-a-second signal between pictures), while a movie plays and its disc-reading jobs run |
| `flmwFlip` | Waits for the v-blank and swaps the shown picture, at the end of every frame |
| `constant_zero_leaf_1AF5C0` | Answers 0: the frame step's check for going back to the front end never fires |
| `get_frame_seconds` | Answers how many seconds the last frame took: always 0 in this build |
| `disabled_positioned_debug_text_sink` | A debug text print that prints nothing (its body was left empty) and answers 1 |
| `Frame_RunSystemFrames` | Runs `frames` frames of system work, each one a whole frame (flFlip), then keeps the v-blank count in D_003065C4 |
| `draw_frame` | Draws the frame's picture: starts the render pass, sends the draw lists (every model and sprite queued this frame), draws the screen effects (fades) and ends ... |
| `service_after_frame` | The work after each frame is sent: sound volume ramps (fades of the music), an empty step (func_001B28A0), the first controller port's pad (poll_port0_pad), ... |
| `flFlip` | One frame, start to end: draws it (draw_frame), waits for the graphics data to finish sending and for the swap (flmwFlip), restarts timer 0 (it counts the TV's ... |
| `read_vblank_counter` | Answers how many v-blanks (the TV's 60 pictures a second) have passed since the game started |
| `func_001B97C0` | Does nothing: an empty step of draw_frame, before the draw lists are sent (its name is still its address, as it holds nothing to name it by) |
| `func_001B28C0` | Does nothing: an empty step of draw_frame, after the draw lists are sent (its name is still its address, as it holds nothing to name it by) |
| `flPS2DrawPreparation` | Starts the next picture: fills in the graphics chip's start packet (the drawing area, a full-screen box in the clear colour to wipe the last picture, the depth ... |
| `bind_render_resource_in_arrays` | Gives entry i of model n's list of pictures the picture tex (set_clay_texture), so the model is drawn with it |
| `set_debug_font_cell_width_and_height` | Sets the debug text's letter size (a wide, b high, in dots), once its font exists |
| `set_debug_text_color` | Sets the debug text's colour (gDebugFont[5], the debug font's colour) from an RGBA word (red, green, blue and see-through, a byte each): each colour is halved ... |
| `set_debug_text_cursor` | Sets where the next debug text goes (a across, b down, in dots), once its font exists |
| `format_debug_text` | Writes a printf-style line (fmt with its values filled in, up to 128 letters) as debug text at the cursor |
| `draw_unit_axes` | Draws the three axes of model matrix m (the model's position and turn) as three lines, red, green and blue, each fading to a lighter shade of its colour at its ... |
| `draw_actor_node_axes` | Draws the axes of every bone of a character's model (each 20 game units long), for debugging |
| `draw_debug_text_colored` | Writes a printf-style line at x, y (dots) in colour color, in the 8 by 12 dot letters, then sets the debug text back to 8 by 8 and white |
| `printf_at_in_color` | Writes a printf-style line at x, y (dots) in colour color, in letter size number `size` (a table of sizes, each a width and height in dots), then sets the ... |
| `draw_debug_text_at_cursor` | Writes a printf-style line at x, y (dots) in white, in the 8 by 12 dot letters, then sets the size back to 8 by 8 |

### [g_mutant_motions.c](g_mutant_motions.c)

### [gamedata.c](gamedata.c)

| Function | What it does |
|---|---|
| `reset_packet_groups_in_use` | Marks all 700 entries of the list of packet groups in use (a model part's ready-made drawing commands) as free (-1) |
| `reset_memory_handles_in_use` | Marks all 64 entries of the list of memory handles in use (the memory blocks of loaded skeletons and motions; the same list as gMemoryHandlesInUse) as free (-1) |
| `clear_640_motion_store` | Clears one of the six enemy motion stores (1,600 motions each: 0x640 in hex, the number in the name) |
| `clear_motion_set` | Clears one motion set (a character's set of animations) |
| `clear_500_motion_store` | Clears one of the six enemy extra motion stores (500 motions each) |
| `zero_motion_stores_reset_id_map` | Clears every character, player, shared and enemy motion store, and marks every enemy type as having no motion bank (0xFF) |
| `NodeBlocks_Reset` | Clears the 1,152 node blocks (400 bytes each, 0x190) and puts them all on the free stack |
| `take_node_block` | Takes a free node block off the stack |
| `Materials_Clear` | Clears the 600 materials (how each model surface is coloured and lit) and marks them all free |
| `take_material_slot` | Takes the first free material of the 600 |
| `release_scene_subsystems` | Stops and resets the game's shared parts: sound, the streams, the movie effect, the textures, the options, the fades, the movie's video memory and the text ... |
| `clr_shell_work` | Clears the game's work when leaving a game ("clear shell work") |
| `clear_two_scene_state_blocks` | Clears the running game's state (gGame) and the world state (gWorldState) |
| `clear_session_byte_3243CD` | Clears the options' byte unkD (gOptions.unkD) |
| `func_001B69A0` | Does nothing (left empty in the release; it took arguments) |
| `set_session_byte_3243CD` | Sets the options' byte unkD (gOptions.unkD) to 1 |
| `func_001CF590` | Does nothing (left empty in the release) |
| `Movie_UseTexture` | Draws with the movie picture's texture (its handle is kept in D_00320A34) from here on, and notes the handle in the second number of p |
| `clear_scene_resource_trackers` | Forgets which enemy resources the room's slots hold: clears three counters (D_0048B9BC, D_0048B9BE, and the four bytes at D_0048B9C0; what each counts is not ... |
| `clear_resource_selectors_reset_ids` | Clears the four resource counters (D_48B9B8, the player motion set loaded, and D_48B9BA, D_48B9BC, D_48B9BE, not named yet) and marks every room's enemy kinds ... |
| `release_cached_models` | Frees every packet group in use, then clears the materials, the node blocks and the model parts' memory |
| `release_all_motion_cache_tokens` | Frees every memory handle in use (the loaded skeletons and motions) |
| `add_packet_group_in_use` | Notes a packet group as in use, in the first free entry of the list; when all 700 are taken it is not noted (no warning) |
| `remove_packet_group_in_use` | Takes a packet group off the list of those in use |
| `add_memory_handle_in_use` | Notes a memory handle (a loaded skeleton's or motion's memory block) as in use, in the first free entry of the list; when all 64 are taken it is not noted (no ... |
| `remove_memory_handle_in_use` | Takes a memory handle (a skeleton's or motion's memory block) off the list of those in use |
| `is_block_free` | Says whether a node block is already on the free stack (so it must not be given back twice): 1 yes, 0 no |
| `return_node_block` | Gives a node block back to the free stack and clears it, unless it is there already |
| `recycle_model_node_arrays` | Gives a model's node blocks back to the stack and clears the model's tables of them: the bone blocks, then a second table of blocks (unk4; what it holds is not ... |
| `release_model_materials` | Frees the materials a model owns |
| `clear_model_part_span` | Clears the parts memory that starts at buf (152 bytes, 0x98, a part) and clears its owner mark (the pool's note of who has the span), when buf is one of the ... |
| `release_scene_caches_variant` | Clears the game's work as clr_shell_work does, but keeps the options (it does not start them again) |
| `return_to_front_end` | Ends a game and goes back to the title's front end |
| `destroy_model_nodes_and_parts` | Frees all of a model: its packet groups, materials, node blocks, motion handle and parts memory |
| `release_model_parts_and_motion` | Frees a model's packet groups, materials and motion handle; keeps its parts memory and node blocks |
| `release_model_storage_by_status` | Frees a model's parts and their drawing commands (packet groups), its motion handle and its parts memory |
| `release_model_and_node_ownership` | Frees a model's parts and node blocks, and its materials unless a scenario model shares its packet groups |
| `release_model_alt_status_gate` | The same as release_model_and_node_ownership, written out in one piece, asking the second copy of the test (scenario_model_shares_part_group_twin; the game has ... |
| `release_model_parts_keep_motion` | Frees a model's packet groups, materials and parts memory; keeps its motion handle and node blocks |
| `release_active_model_record` | Frees the model of what a character holds, when it holds something, and marks it empty |
| `release_motion_token_halfword_range` | Frees the motions first to first + n - 1 of a motion list (each a 2-byte motion handle, the "halfword" of the name) and clears them |
| `release_char_motion_record` | Lets go of a motion set: frees its 2000 motions and clears its table and counts |
| `release_500_motion_tokens` | Frees a 500-motion list |
| `CharMotions_ReleaseAll` | Lets go of the three shared motion sets (the first, not named yet; the player's; the shared one) and the eight characters', and marks the player's motions not ... |
| `release_global_motion_stores` | Lets go of the three shared motion sets (the first, not named yet; the player's; the shared one) and marks the player's motions not loaded |
| `CharMotionSet_Release` | Lets go of character i's motion set |
| `release_char_motion_stores` | Lets go of the eight characters' motion sets |
| `release_extra_motion_stores` | Lets go of the ten extra motion sets |
| `release_motion_store_pairs` | Lets go of the six enemy motion banks |
| `release_scene_motion_resources` | While a message scene plays (msgPlaying; outside one the scene's motions are not loaded): frees the motion of each of the 16 scene characters (records of 4,512 ... |
| `release_all_motion_handles` | Frees a 1,600-motion (0x640) list |
| `MotionSet_FreePart` | Frees one part of a motion set |
| `release_char_motion_subranges` | Frees the motions and clears the index entries that motion family mode uses in a motion set (each family's ranges are in the table D_00216910) |
| `release_motion_resource_family` | Frees one motion family in the player's and the shared motion set |
| `release_motion_family0` | Frees motion family 0 (the family freed when a message scene ends) and marks the player's motions not loaded |
| `release_motion_families_one_and_two` | Frees motion family 1 (the room's motion banks) |
| `release_all_char_motion_families` | Frees every motion family, clears the player's and the shared sets' counts, and lets go of the eight characters' sets |
| `load_model_materials` | Sets up a model's materials from its file: each gets a free material, its three colours and its shine ("power": how sharp the shiny spot is) |
| `load_model_parts` | Sets up a model's parts from its file: each part's materials, its drawing settings and its packet group (the drawing commands built from its mesh) |
| `write_part_render_commands` | Turns a part's drawing settings (0x48 bytes from the file, plAMOGetModelAttribute) into drawing states: material, shine, fog, lighting, fade, texture scroll, ... |

### [gameinit.c](gameinit.c)

| Function | What it does |
|---|---|
| `clear_heap_checkpoints` | Clears the eight heap checkpoints (the heap is the big pool of memory the game takes pieces from as it needs them) and their two "most used" counters |
| `clear_session_settings` | Clears the game's settings (gOptions, 224 bytes, 0xE0) and the heap checkpoints, at start-up |
| `push_front_arena_checkpoint` | Marks the heap's position (how much of the game's memory pool is taken, flGetFrame) in the first free one of eight checkpoint slots, so everything taken after ... |
| `alloc_front_arena_bytes` | Takes size bytes from the heap (the game's memory pool) under the newest checkpoint, counts them against it, and answers their address |
| `pop_front_arena_checkpoint` | Gives back to the heap (the game's memory pool) everything taken since checkpoint mark, and clears that checkpoint and the ones made after it |
| `empty_leaf_1AF900_preserving_v0` | Does nothing; start-up calls it (allocate_game_system_memory) |
| `initialize_small_unaligned_bump_arena` | Sets up the small arena over size bytes from base: nothing used yet |
| `alloc_small_arena_bytes` | Takes size bytes from the small arena, in order, and answers their address, or 0 when too little is left |
| `CharPads_Clear` | Sets the eight characters' pad numbers (gCharacterPads) to 0xFF: no pad yet |
| `func_001A85B0` | Answers 1, whatever it is given; File 1's start-up calls it (allocate_game_system_memory) |
| `Build_MakeStamp` | Writes the build id, "YYMMDDhhmm", into gVersionStamp from the date and time the program was built (the compiler's "Mon DD YYYY" and "hh:mm:ss" texts): the ... |
| `PatchInitCS` | Clears the update-patch buffers (two of 32 KB) and fills in the patch record's build id (8 letters of gVersionStamp) and version text (4 letters: "1000", ... |
| `init_new_game_state` | Clears the system save (unlocks and records) and sets a new game's starting values: four first unlock values (what each one unlocks is not named yet), the ... |
| `allocate_game_system_memory` | Start-up of the game's systems: resets the frame counter, the pads and the session, takes the systems' 5.75 MB block (0x5C0000) from the heap and clears it, ... |

### [gamestart.c](gamestart.c)

| Function | What it does |
|---|---|
| `init_movie_player` | Gets the movie player (CRI's Sofdec) ready: clears its 0x98-byte work area and tells it the TV shows 59.94 pictures a second |
| `Loading_Request` | Does nothing; the player sees nothing from it |
| `reset_resource_table` | Empties the texture cache (0x1000 bytes), sets gAssetKeyBase to -1 (none) and points the texture list at the start of the work memory and the texture loading ... |
| `clear_frame_callbacks` | Forgets the jobs other code asked to run every frame (up to eight) and their count, and clears D_0023BB2C (a value kept beside them; what it holds is not ... |
| `poll_cd_clock` | Reads the PlayStation 2's clock (date and time) once every 20 calls, counting down gCdClockCountdown |
| `seed_random_numbers` | Starts the game's and the sound's random numbers from the clock's seconds, so each start gives different ones |
| `SchedulerInit` | Empties the task list (tcb_w), the jobs the game runs each frame |
| `reset_game_start_state` | Puts the game in its starting state: the streamed sound, the sound volume, the saved and the session settings, the texture cache, the per-frame jobs, the ... |
| `Sound_SetFalloffTable` | Points D_0023BB50 (a pointer kept for the sound code; its readers are not worked out yet) at the sound's fall-off tables (gSoundFalloffTables: how a sound gets ... |
| `alloc_font_texture_resource` | Reserves 0x2000 bytes (8 KB) of the graphics chip's memory for the font's letters |
| `func_001B28B0` | Does nothing (its name is still its address, as it holds nothing to name it by) |
| `func_001B28A0` | Does nothing (its name is still its address, as it holds nothing to name it by) |
| `clear_fullscreen_fade` | Clears the full-screen fade (gFullscreenFade, 0x20 bytes), so no fade to or from black is under way |
| `clear_fade_work` | Clears both fades: the fade over part of the screen (gAlphaFade) and the full-screen one |
| `start_boot_systems` | Starts the game's systems at power-on: the sound and its sound banks, the files and the streamed sound, the starting state (reset_game_start_state), room for ... |
| `load_font_file` | Reads font file n into the work memory, 0xA0000 bytes (640 KB) in, makes it the font the text is drawn with and resets the text settings |

### [gamework.c](gamework.c)

| Function | What it does |
|---|---|
| `initialize_model_part_record_arena` | Takes the game's model work memory (again): a heap checkpoint (given back first when the memory was taken before: gOptions.unk10[3] is the "memory taken" ... |
| `record_pool_reserve` | Answers a part buffer of count records for owner: one handed out before and free again when there is one, else the next count records of the work memory |
| `clear_two_shared_motion_bank_cursors` | Clears the record of which player motion set is loaded (D_0048B9B8), so the next room loads its set, and a second value beside it (D_0048B9BA, not named yet) |
| `func_001B1D30` | Does nothing with the model it is given |
| `reload_motion_banks_on_room_change` | Loads the room's player motion set (the table D_0048B5B0 gives one for each room of the scenario) when it differs from the one loaded, after letting go of ... |
| `trim_model_part_arena_tail` | Tidies the model work memory: finds the last of the 100 buffer places still owned and empties every place after it, taking their records off the count in use, ... |
| `EnemyType_SharesModels` | Answers 1 when enemy type type shares its models with others (its bit in the table D_006D6150, one bit a type), else 0 |
| `RoomEnemies_CollectKinds` | Lists the enemy kinds (variants) and models the room's enemy sets have now, for the two enemy groups (two kinds of enemy can be loaded at once), keeping the ... |
| `EnemySet_IsInPlayersArea` | EnemySet_IsInPlayersArea: says whether a set of enemies belongs to the part of the level the player is in |
| `clear_model_part_arena` | Gives the model work memory back (to its heap checkpoint), when it is taken (gOptions.unk10[3], the "memory taken" mark, is not 0) |

### [main.c](main.c)

| Function | What it does |
|---|---|
| `main` | main: the whole game, from switch-on to switch-off |

### [misc2.c](misc2.c)

| Function | What it does |
|---|---|
| `begin_render_pass_once` | Opens the frame's drawing (a render pass) unless one is already open; the screens call it before they draw |
| `end_render_pass` | Closes the frame's drawing when it is open, at the end of each frame's drawing (draw_frame) |
| `flBeginRender` | Marks the drawing buffer as open for this frame's drawing (its state, bufState, 1: being drawn); always returns 1 |
| `flEndRender` | Marks this frame's drawing as finished (its state, bufState, 2: done), ready to be shown; always returns 1 |
| `disabled_feature_query_zero` | Always answers 0 (no); the game asks it whether a feature that is switched off in the released game is on (callers include drawing the characters and the ... |
| `service_sound_bank_queue` | Runs this frame's step of loading sound banks (files of sound effects), after each frame |
| `flSetRenderState` | Sets drawing setting cmd (a render state, such as how colours blend) to arg; the drawing code calls it throughout |
| `set_blend_mode` | Sets how what is drawn mixes with what is already on screen: a picks how much of the new colour, b how much of the old (each turned into the GS's setting ... |
| `Movie_DecodeFrame` | Turns the next movie picture into an image, after each frame: through SUBMAIN's movie player (update_movie) when that player is in use (gOptions.unk15 is 1, ... |
| `update_all_controllers` | Reads the controllers for this frame, after each frame: the players' controllers, then the held-direction repeat on the four menu controller records (gCtrl and ... |

### [options.c](options.c)

| Function | What it does |
|---|---|
| `clamp_saved_options` | Puts each saved option back in range, so a damaged save cannot break the game |
| `reset_saved_settings` | Puts the settings the save keeps back to their defaults: stereo, both volumes 7 (the loudest), button layout 0, vibration on, normal brightness (128, 0x80) and ... |
| `func_001B6970` | Does nothing (left empty in the release) |
| `func_001B6990` | Does nothing (left empty in the release) |
| `store_screen_adjust` | Keeps the screen shift from the OPTIONS menu where the display set-up reads it: x as given, y rounded down to an even number (the code does not say why) |
| `set_screen_adjust` | Moves the picture on the TV by the screen shift (x across, y down, each -10 to 10 steps; see store_screen_adjust for the units) |
| `set_sound_effect_volume` | Sets the sound effects' volume through the sound driver (Tamsoft's TSNDDRV, which plays the sound effects): ch -1 sets the volume of every effect, another ... |
| `queue_sdr_toggle_command_42` | Sets the sound effects to stereo (mono 0) or mono (mono 1) |
| `forward_stream_parameter_and_return_zero` | Sets the music and voice streams to mono (1) or stereo (0) in CRI's sound library |
| `apply_stereo_mono_option` | Applies the OPTIONS menu's stereo or mono setting to the sound effects and to the streams (sound 0 stereo, 1 mono) |
| `set_stream_channel_max_level` | Sets the loudest level of stream n (0 music, 1 and 2 voices and long sounds) |
| `apply_se_volume` | Sets the voice and sound streams (1 and 2) to the sound effect volume (0 to 7) from the OPTIONS menu |
| `apply_bgm_volume` | Sets the music volume (0 to 7) from the OPTIONS menu: the music stream (0) and the sound effects' master volume |
| `apply_saved_effect_gain` | Sets the sound effects' master volume ("gain", how loud they play) from the effect volume in the options, and clears the room sound records |
| `clear_all_four_room_sound_work_records` | Clears the four room sound records (gRoomSounds: each one is a sound placed somewhere in the room, whose volume follows the camera; see ... |
| `start_session_options` | Sets up the running options for a new game, as the copy below does for the other releases; the language is the one saved from the setup screen |
| `apply_saved_options` | Takes the saved settings into the running options and applies the screen shift, stereo or mono and both volumes |
| `stop_three_stream_channels` | Stops the three sound streams (music, voices, other long sounds) |
| `init_audio_streams` | Sets up the three ADX sound streams (stream 0 music, 1 and 2 voices and long sounds) |
| `pause_ADXT_channel` | Pauses stream n (0 music, 1 and 2 voices and long sounds; ADXT is CRI's name for a stream player) |
| `stop_stream_channel` | Stops stream n (0 music, 1 and 2 voices and long sounds) and clears its paused mark (File 2 also its "started" mark) |
| `Stream_StopChannel` | Stops stream n and ends its seamless playlist (a list of files CRI's library plays one after another with no gap, used for the demo scenes' sound) |
| `set_stream_channel_level` | Sets stream n's volume now and stops any fade |
| `arm_stream_start_wait` | Makes the next start of stream n wait: the file loads but does not play until release_stream_start_wait |
| `release_stream_start_wait` | Lets stream n play, at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest level (0 to 127), and that function reads its number as ... |
| `prepare_stream_channel_afs_start` | Loads an ADX sound file on stream n and holds it until conditionally_release_stream_start_wait lets it play |
| `query_stream_channel_start_ready` | Says whether stream n has loaded enough to start: 1 yes, or nothing to wait for; 0 not yet (CRI's answer) |
| `conditionally_release_stream_start_wait` | Lets stream n play when it exists (see release_stream_start_wait) |
| `select_stream_backend_afs_entry_by_name` | Adds a sound file, by name, to the end of stream slot's seamless playlist (a list of files CRI's library plays one after another with no gap) |
| `configure_stream_channel_level_ramp` | Starts a fade ("ramp") of stream n's volume to limit (at most its loudest level) over the given number of frames (30 a second: 60 frames is 2 seconds) |
| `test_stream_channel_ramp_nonzero` | Says whether stream n is fading: 1 yes, 0 no |
| `get_session_mode_byte` | Gives the game's session mode, a number kept in the options: 0 offline, 1 online |
| `is_session_submode_1_or_2` | Says whether a game session is running: 1 yes, 0 no |
| `is_session_offline` | Says whether the game is offline (SINGLE.BIN loaded): 1 offline, 0 online |
| `is_locally_controlled_actor` | Says whether character o is played on this console: offline the first character (the others are computer partners), online our own player |
| `is_secondary_actor_in_mode_zero` | Says whether character o is an offline partner (a player character other than the first, while offline; mode 0 is offline) |
| `run_pending_player_resets` | Frees the doors characters were waiting at |
| `Session_SendMessage` | Sends a message to the other players through the loaded game mode program: SINGLE.BIN offline, NETAQ.BIN online |
| `announce_own_player_left_room` | Tells the game mode program that this console's player is leaving its room |
| `is_session_up` | Says whether the session is running, from the game mode program: 1 yes, 0 no |
| `is_player_in_session` | Says whether player i is still in the session, from the game mode program: 1 yes, 0 no |
| `get_first_room_owner` | Gives the first player who is in the given room, or -1 when nobody is, from the game mode program |
| `route_session_op_8101D0_or_811BB0` | Starts the game mode program's session (offline func_008201D0, online func_00821B50; the name's addresses are where the two functions were in an earlier layout) |
| `route_session_op_810200_or_811DE0` | Runs the game mode program's start-of-frame step before the game's own (offline func_00820200, not while the map is open; online func_00821D60, which reads the ... |
| `route_session_op_810840_or_812920` | Runs the game mode program's end-of-frame step after the game's own (offline func_00820820, not while the map is open; online func_00822760, which sends what ... |
| `invoke_overlay_810F40_in_mode1` | Runs once a room has finished loading (Room_FinishLoading calls it) |
| `route_session_op_two_zero_args` | Tells the game mode program that a player is in the room now (the enter message: the player number and two zeros; offline func_00821950, online func_00821130) |
| `route_session_op_810AC0_or_812B80` | Ends the session as the scenario ends: the game phases call it just before the scenario's end (time up, a session error, a request to leave, or the scenario ... |
| `unpause_three_nonnull_stream_channels` | Unpauses every stream that is set up ("nonnull": it has a handle) |
| `service_stream_volume_ramps` | Runs the streams' volume fades, one frame of each |
| `random_number` | Gives a random number (0 to 65,362) |
| `query_stream_channel` | Tells what stream n is doing |
| `request_stream_or_prior_transition` | Plays music bgm on stream n |
| `start_ADXT_archive_member` | Starts file fid of archive part ptid (part 0 when negative) on stream n, at loudest x loudest / 127: it gives set_stream_channel_level the stream's loudest ... |
| `start_named_AFS_member` | Starts stream n on the named file from the sound archive (an AFS file, CRI's archive format; part 3 of the disc's archives), at loudest x loudest / 127: it ... |
| `request_actor_voice_stream` | Plays voice clip id for character o on stream 2, at the volume its distance from the camera gives (the second of the sound falloff tables, D_00217084, which ... |
| `clear_voice_archive_slot_bytes` | Clears the five marks that say which voice archives are loaded (one byte each, in SUBMAIN.BIN), so the next scene loads its own |
| `start_owned_e3_mix_adx_on_channel_zero` | Starts the music file "E3-Bio_Mix.adx" (D_00231B18: a mix made for the E3 trade show, by its name) on the music stream, held until ... |
| `load_voice_archive_slot` | Loads player's voice archive: kind is the character's voice set (the archive "vo001&lt;kind>.afs"); it notes kind + 1 for the player when it loaded, else 0 |
| `set_object_pad` | Gives character obj the controller (pad) number pad |
| `Players_AssignPads` | Gives each active character a controller, in order, from the connected pads |
| `compute_placed_sound_volume_pan` | Works out how a sound at pos sounds from the camera |
| `service_room_sound_spatial` | Runs one sound placed in the room: starts it, then each frame follows the camera's distance and side, easing the volume and pan over 4 frames (about an eighth ... |
| `restore_channel_level_and_unpause` | Sets stream n to its current level again (passed as a share of 127 of its loudest level, so it can come out quieter) and unpauses it |
| `announce_player_left_room` | Tells the game mode program that a player (0 to 3) is leaving its room |
| `test_first_room_owner_by_session_mode` | Says whether player is the first player in their room (the room's owner, whose console runs the room), from the game mode program: 1 yes, 0 no |
| `test_any_room_owner_by_session_mode` | Says whether player is in the current room, from the game mode program: 1 yes, 0 no |
| `Options_CopyToSave` | Copies the settings the save keeps (sound, volumes, buttons, vibration, brightness, screen shift) from the running options into gSavedOptions, ready to be saved |
| `restart_stream_backend` | Starts stream n's seamless playlist (a list of files CRI's library plays one after another with no gap) from its first file, at loudest x loudest / 127: it ... |

### [result_page_layout_f2.c](result_page_layout_f2.c)

**File 2 only.**

### [room_links_f2.c](room_links_f2.c)

**File 2 only.**

### [roomdata.c](roomdata.c)

| Function | What it does |
|---|---|
| `read_room_rdt` | Reads the current room's .rdt file (the room's data: its parts, see load_relocate_dispatch_room_sections) into the room memory area (gOptions.unk60) and keeps ... |
| `load_relocate_dispatch_room_sections` | Loads the current room's .rdt file and hands each of its parts (the room's sound banks, lights, fog and more) to the game program function that takes it in |
| `load_scenario_dm_event_file` | Loads the scenario's event file ("dm&lt;scenario>.bin", from data/edit/eve in development) into one of two memory areas: mode 1 64 KB (0x10000 bytes) into the ... |

### [scenario.c](scenario.c)

| Function | What it does |
|---|---|
| `func_001AB970` | Does nothing (left empty in the release) |
| `load_scenario_common_sound_bank_slot1` | Loads the scenario's shared sound bank (the file "s&lt;scenario>_com": the sound effects every room of the scenario uses) into sound bank place 1 |
| `load_room_lighting` | Loads the room's lights and fog, from loose files or the archive: the .lig file (its lights), handed to the game program's RoomLightSet_Load (func_67FB70), ... |
| `load_scenario_env_archive` | Opens the scenario's environment archive ("s&lt;scenario>env.afs": one big file holding many of the scenario's files) as part 4 of the disc's archives, so later ... |
| `request_voice_archive_member` | Loads voice set `kind` (one character's spoken lines, the file "vo001&lt;kind>.afs") from the sound archive into player's own voice area and waits until it is in: ... |
| `load_scenario_movie_archive` | Opens the scenario's movie archive "BIN/&lt;n>.dat" (the file holding the scenario's movies) as part 2 of the disc's archives and waits until it is open |
| `load_room_script` | Loads the scenario's script (the file "r&lt;scenario>.evb": the events its rooms run), from loose files or the archive |
| `load_single_player_script` | Loads the scenario's offline script (the file "r&lt;scenario>.sgl", read only when offline) into the offline program's memory, then hands it to two of ... |
| `decode_npc_set_file_to_spawns` | Reads the scenario's NPC file ("r&lt;scenario>.npc": where each computer-run character stands and what it does) into the 64 NPC records, gNpcRecords |
| `load_actor_weapon_sound_bank_sync` | Loads the sound bank (set of sounds) of the weapon in a character's hand into slot kind + 8, and the weapon's motions (func_00682750), waiting until they are in |
| `queue_actor_weapon_sound_bank` | Loads the sound bank of the weapon in a character's hand into slot kind + 8, and the weapon's motions, as load_actor_weapon_sound_bank_sync does, but without ... |
| `load_actor_voice_bank_slot4_plus` | Loads a character's voice sound bank (the file "pl&lt;character>_voi": the grunts and cries the character makes) into sound bank place 4 + the character's slot ... |
| `load_scenario_message_binary` | Loads the scenario's messages (the text shown on screen) from the file named by the scenario: "r&lt;scenario>.bin" for language 0, "r&lt;scenario>u.bin" for the ... |
| `load_scenario_rtp_route_buffer` | Loads the scenario's route file ("r&lt;scenario>.rtp": the paths characters walk) into its memory area (gOptions.rtp) |
| `load_scenario_enemy_placement_epp` | Loads the scenario's enemy placements (the file "r&lt;scenario>.epp": where enemies start) |
| `load_missing_lobby_textures` | Loads the online lobby's pictures (16 in File 1, 24 in File 2; gLobbyPictureFiles names them) into the picture store (the cache of loaded pictures; the lobby's ... |
| `replace_lobby_room_texture_key` | Loads the picture of the lobby room the player picked ("lobby_r&lt;number>.tm2"; the number comes from the scenario list, func_34B0C0 of c) into the picture ... |
| `load_lobby_player_textures` | Loads the pictures of up to four players (list holds four numbers into gLobbyPlayerPictureFiles; -1 for none) into the picture store's places after the lobby ... |
| `StatusScreen_LoadTextures` | Loads the status screen's pictures: it reads the packed file "cockpit.tex", unpacks it, and puts its 4 pictures into the picture store from place 0x2600 ... |
| `refresh_spk_spm_resource_tables` | Loads the room's speech files (the lines the characters say in this room) for the scene variant Room_GetSpeechVariant picks: each character's sp file and spm ... |
| `load_named_assets_pair` | Loads the two sound banks (sets of sounds) the network screens use: "s02_com" into slot 1 and "lobby" into slot 12 |
| `load_lobby_sound_bank` | Loads the chosen lobby's sound bank ("s&lt;number>_lobby"; the number comes from the scenario list, func_34B0C0) into sound bank place 12, then sets the echo ... |

### [sys.c](sys.c)

| Function | What it does |
|---|---|
| `start_embedded_iop_module` | Loads and starts one program for the second processor (the IOP, which runs the disc, sound and controllers; its programs are "modules") from the boot archive ... |
| `reset_iop_and_init_usb` | Restarts the second processor (the IOP, which runs the disc, sound and controllers), loads its programs ("modules") from the boot archive DRIVE.DAT and starts ... |
| `flPS2VramInit` | Clears the records of what is in graphics memory (the memory pictures are drawn from): the 6 blocks it is split into and the 512 picture records |
| `system_work_init` | Clears the engine's work area and takes its memory: 22 MB (0x01600000 bytes) from the program's memory store, 14 MB of it handed to a second memory keeper that ... |
| `flPS2SystemTmpBuffInit` | Takes the two 512 KB areas that hold each frame's drawing orders (one is filled while the other is drawn) and points at the first |
| `flPS2SystemTmpBuffFlush` | Points the drawing-order area (512 KB, see flPS2SystemTmpBuffInit) at this frame's half and rewinds it to its start |
| `init_iop_and_graphics_hardware` | Restarts the second processor (the IOP) with its programs, sets up the engine's memory, resets the graphics chip's input paths and the transfer unit (DMA: it ... |
| `flInitialize` | Starts the whole system: the second processor and hardware, the drawing-order areas, the graphics memory, the display, the controllers, and the frame timer ... |
| `flInitPhaseStarted` | Marks the drawing system as being set up (bufState 0: not ready to draw; 1 is a frame being drawn, 2 a frame finished) |
| `flInitPhaseFinished` | Marks the drawing system's set-up as done (bufState 2, the same mark as a finished frame) |
| `flSetFPS` | Sets the frame rate from the next frame on |
| `set_clay_buffer_address` | Stores where the model entries live (gClays: 640 "clays", Capcom's word for one model being drawn, 384 bytes each, in a 240 KB, 0x3C000-byte, area taken at ... |

### [sys_f2.c](sys_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Gs_FinishInitPhaseF2` | Marks the drawing system's set-up as done: File 2's copy of File 1's flInitPhaseFinished |

### [task.c](task.c)

| Function | What it does |
|---|---|
| `Tsk_Execute` | Starts the task fn (a task is one job the game runs once a frame, such as the title screen) in task slot number slot, the slot cleared first; it runs from the ... |
| `replace_resident_callback_slot` | Replaces the task in slot number slot with fn: runs the old task's cleanup first, clears the slot, and starts fn from the next frame |
| `remove_resident_callback_slot` | Ends the task in slot number slot (the name's "resident callback slot"): marks it free, runs its cleanup and clears the slot |
| `clear_resident_callback_slots` | Clears task slots 0 to 11, running the cleanup of each task that is running, held (state 1) or waiting |
| `set_callback_slot_cleanup` | Sets the cleanup function (onKill: the one run when the task in slot number slot is ended) |
| `request_overlays` | Asks for two program parts ("overlays": program files loaded from the disc into the same memory one at a time) to be loaded at the start of the next frame ... |
| `go_to_front_end` | Goes to the front end (the title screen and its menus): the front end's task (in DEMO.BIN) replaces the one in slot 4, and DEMO.BIN (overlay 1) is loaded |
| `start_front_end_task` | Goes to the front end as go_to_front_end does, but without running the old slot 4 task's cleanup |
| `go_to_game` | Starts a game: the game's task (GameTask_Run, in GAME.BIN) replaces the one in slot 4, and GAME.BIN is loaded with NETAQ.BIN when playing online (session mode ... |
| `go_to_network_screens` | Goes to the network screens (connecting and the lobby): their task (run_front_end_task, in NETWK.BIN) replaces the one in slot 4, and NETWK.BIN and NETAQ.BIN ... |
| `go_to_network_screens_second_task` | Goes back to the network screens through their other task (dispatch_net_frontend_reentry, in NETWK.BIN: it comes back into the network screens after a game ... |
| `get_callback_scheduler_gate` | Answers the "stop the tasks" mark (D_003063A0) |
| `run_frame_tasks` | Runs every frame (30 a second) from the main loop (run_system_frame_step): loads the overlays asked for, then runs the tasks, the per-frame drawing jobs ... |
| `func_001B69B0` | Does nothing (an empty function) |

### [task_f2.c](task_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `func_001B7A10` | func_001B7A10: gets the game ready to go to File 2's network screens |

### [zombie_step_pairs_f2.c](zombie_step_pairs_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
