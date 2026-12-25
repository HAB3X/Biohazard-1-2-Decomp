# Inventory map and files

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **inventory map and files**

**This folder:** The file, map, message and inventory screens.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [cell_kind_and_room_parts_f2.c](cell_kind_and_room_parts_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemMenu_GetCellListKind` | Which list of choices a cell of the menu opens: 0 when it is empty, or when its item cannot be used while the character is held |
| `list_room_map_parts` | Lists the parts of the map that belong to the room we are in |

### [combine_selected_items.c](combine_selected_items.c)

| Function | What it does |
|---|---|
| `combine_selected_items` | Combines the item in hand (slot) with the item picked in the list, as the player asked from the item screen, and applies the result Item_Combine gives: 0 the ... |

### [file_icon_upload.c](file_icon_upload.c)

| Function | What it does |
|---|---|
| `get_file_icon_row` | get_file_icon_row: finds where one of the files page's pictures starts in memory |
| `append_file_icon_sprite` | append_file_icon_sprite: adds the drawing commands for one of the files page's pictures to this frame's list, and marks that there is something to send |

### [file_reader_found_f2.c](file_reader_found_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FoundFile_OpenF2` | Opens the nth file that was found in the file reader, or the nth of all in a game that shows them all |

### [file_reader_page_f1.c](file_reader_page_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_file_text_page` | Draws the open file's text page: the title, the page counter ("2/5"), then the page's text with its line breaks and colour tags (&lt;c0> grey, &lt;c1> green), and ... |
| `draw_file_reader_page` | Draws the file list page each frame: the frame, then the open file (its icon and text page) when one is open (menu step 3), or else up to six file names from ... |
| `Inventory_DrawVirusPercent` | Draws the chosen player's virus percentage at the bottom right of the item screen ("12.34%"), as picture digits: the whole part 14 by 24 pixels, the dot and ... |
| `update_file_reader_page` | update_file_reader_page: the file list and the file reader, one frame at a time |
| `draw_special_item_list_page` | Draws the special item list page each frame: the frame, then either the chosen item's name and description (menu step 3) or up to six names from the scroll ... |

### [file_reader_page_f2.c](file_reader_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FileReader_DrawTextPageF2` | Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the &lt;c0> and &lt;c1> colour tags, and the arrows for the ... |

### [file_screen_pages_f2.c](file_screen_pages_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_file_reader_page` | Draws the file reader page, every frame while it is up: the frame, then the open file's icon and text (page step 3), or else up to six file titles taken from ... |
| `Inventory_DrawVirusPercent` | Draws the item screen's background (unless gMenuDrawRegistered is set), then the local player's virus percentage as digit pictures, right-aligned to end near x ... |
| `draw_special_item_list_page` | Draws the file list page, every frame while it is up: the frame, then either the chosen entry's name and description (page step 3) or up to six names of the ... |

### [files_and_map.c](files_and_map.c)

| Function | What it does |
|---|---|
| `on_text_window_ended` | An empty function the original calls when a text window ends (clear_text_window and the subtitle code call it) |
| `Map_LoadFile` | Reads the room's map file into buf, from the disc folder or the scenario archive |
| `open_map_view` | Opens the map when the player looks at it: loads the map file (once per room), reads its header, notes which floors the player may see, and starts on the floor ... |
| `list_room_map_parts` | Lists the map parts (byte 1 of each) on the floor of the room that belong to the room the player is in, for the five scenarios whose rooms have such parts |
| `copy_up_to_sixteen_map_view_identifier` | Copies each floor's level number into out (at most 16) |
| `read_selected_map_view_float_scale` | Gives floor n's map scale |
| `append_palette_uploads` | Adds one upload packet for each palette of the map or of the files background |
| `append_map_psm4_texture_upload_reference` | Adds the upload packet for the map's picture |
| `set_files_background_draw_list` | Remembers where the files background's draw list starts (0x50 bytes into the background) |
| `find_npc_model_name_index` | Finds a character id in gNpcIdRecords |
| `MapData_SaveSnapshot` | Saves the in-game menu's data for a restore: clears a 0x800-byte record and copies three blocks into it (the first cut to 0x5C0 bytes) |
| `reload_map_if_loaded` | Loads the map again when one is open |
| `String_CopyInverted` | Copies text with every byte flipped (each bit turned over), then an end mark |
| `load_loading_message` | Sets up the text window for a room |
| `clear_text_window` | Clears the text window: no text, no area, and the message closed |
| `copy_controller_to_menu_input` | Copies the pad (held buttons, repeats, both sticks) into the menu's state each frame, first swapping the two buttons the chosen button layout ... |
| `reset_ui_state_for_previous_subpage` | On the item, special item and file pages (D_00723F9F 0 to 2), clears the menu state's first four bytes and byte 0x33B4 |
| `func_006AC490` | Says whether a menu page is open (1) or not (0) |
| `Menu_IsOptionsPageOpen` | Says whether the options page is the open page |
| `hide_virus_meter` | hide_virus_meter: takes the virus meter off the screen |
| `update_virus_meter` | Shows the virus meter by itself each frame during play: when the virus percent reaches 95, or one of the marks of D_006FFCB0 (unless something holds the virus ... |
| `close_status_menu` | Closes the open page of the in-game menu: frees the item picked up, takes the shown item away and resets the menu |
| `get_item_cell_text` | Fills the item cell text for item a into D_007205E0 |
| `count_row_entries_in_use` | Counts how many of row n's four entries of D_006FFC30 are in use (not -1) |
| `start_item_selection` | Starts picking an item: back to the page's first part, with picking switched on |
| `selected_cell_differs` | Says whether the picked item cell (gItemCellA) differs from (a, b, c): its bytes 0 and 1 and its word at 2 |
| `draw_held_item_marker` | Draws the 40 by 16 marker at the place the table gives for item cell n |
| `format_selected_item_text` | Writes the picked record's text into D_007204E0 (its name, or D_0070DDE8 when none is picked) and gives it |
| `count_found_files` | Counts how many of the room's files the player has found |
| `draw_menu_backdrop` | Draws the menu's backdrop: a full-screen colour and the scrolling background, then Loading_Request (empty), each with its drawing settings |

Drafts that do not match the game yet: `load_files_screen_data`, `init_files_background`, `initialize_map_texture_three_palettes`, `find_floor_of_room`, `gameplay_ui_update_dispatch`.

### [files_and_map_f1.c](files_and_map_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `load_menu_icon_images` | Loads the menu's two icon pictures (D_0070D9E0 for the item icons, D_0070DA10 for the file icons) into the memory at D_00306620 the first time and sets up ... |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `append_sprite_blend_state` | Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value |
| `append_sprite_texture_setup` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, optionally preceded by a texture flush; ... |
| `bounce_spark_in_box` | Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is put back on it and turns round on that axis |
| `MapData_SaveSnapshot` | Clears a 0x800-byte record and fills it with a snapshot of the three inventory menu data blocks, the first capped at 0x5C0 bytes |
| `MapData_LoadSnapshot` | Copies three blocks of inventory menu data from a record into their work areas |
| `set_window_text_en` | set_window_text_en: puts a short text into a message window's name line |
| `run_item_confirm_screen_a` | Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_item_confirm_screen_b` | Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_room_item_take_request` | run_room_item_take_request: picking an item up off the floor in a game where the items are shared between players, so the game must ask before it hands one over |
| `find_next_listed_player` | Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping empty entries) after the selected one, or -1 when ... |
| `draw_item_screen_item_model` | When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or gItemCellA when the local player's byte 0x54F is not 9), and if its first ... |

Drafts that do not match the game yet: `Menu_DrawVirusPicture`.

### [files_and_map_f2.c](files_and_map_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `prepare_message_demo_stream_f2` | Starts the stream channel for the scene named by the current scenario and scene key, when it has a sound file |
| `Enemy_RunActionAndRestorePos` | Runs the handler for the enemy's action, sets flag 4 when it has no unk1A8 or no health left, and puts it back where it was this frame after queueing it |
| `Enemy_RunVariantHandler` | Runs the handler for the enemy's variant and, when its health is gone, sends it to action 2 and passes event 2 on |
| `Actor_KillOnEventFlag` | Kills the actor (health 0) when we own its room and the event flag in its byte at 0xBCC is up |
| `func_006B5390` | Empty function |
| `start_files_background` | Clears the 0x594-byte block whose address is in D_0076A70C, remembers it in gFilesBackground and starts init_files_background on the 64-aligned end of the block |
| `scenario_silences_map_close` | Tells whether the current scene is none of 0, 6, 0xA, 0xF, 0x14, 0x1A and 0x28 |
| `MapView_DiffersFromCurrent` | Whether map view id is not the current one: 1 for id 0xB in room 0xA, when the view's entry differs from the current one (0x68), or when it has none (0xFF) |
| `is_jim_in_underbelly_room_4` | Returns 1 in room 0xA variant 4 when the local player is character 2 |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `get_first_screen_pack` | Returns the start of the loaded scenario data: the first of its ten entries |
| `test_room_seen` | Tells whether the map is loaded and has seen the given room |
| `copy_map_room_name` | Copies the name of the current room (gOptionsRoom) from the map's room records (0x58 bytes each; the second form of the name when D_003137DD is set) into the ... |
| `copy_controller_to_menu_input_f2` | Copies the local player's held buttons (or the first player's when the session is not mode 1 or 2) and the current controller state into the menu's input record |
| `func_006BBCB0` | Returns the 16-bit value at offset 6 of the current map view record when its check passes and gOpenMenuPage is 2, otherwise -1 |
| `Char_PlayVoiceStream` | Calls start_object_stream with the D_00740AD0 entry of the actor's character, or with 0xBD when it has an NPC model (0xBC8) other than 0x5B. Name: worked out ... |
| `split_text_at_tag` | Finds the first &lt;xy> tag of the text that equals tag, copies the text after it to out and cuts the text there; out is empty when no tag matches |
| `func_006BDE30` | Clears 0x174 bytes of an object, marks it as in use and sets its id to -1 |
| `item_shows_count` | Whether an inventory entry's detail is shown (File 1's version of the same name, plus item 0x13, which never is, and 0x9B) |
| `draw_menu_border` | Draws four opaque black 16-pixel border rectangles (top, bottom, left, right) around the 640x448 screen |
| `draw_menu_backdrop_and_border` | Runs draw_menu_backdrop, then draws the 16 pixel border of the screen |
| `empty_context_callback` | Empty function |
| `mark_own_items_changed` | Marks the local player's item work: sets bit 0x80 of what it did with items this frame and the byte at 0x491340 |
| `clear_position_records_f2` | Clears a 0x200-byte work area |
| `collect_item_positions` | Collects the positions of the room's flagged items that nobody owns |

### [files_and_map_2.c](files_and_map_2.c)

| Function | What it does |
|---|---|
| `MenuPage_SetShown` | Marks the menu page as shown (v 1, when its draw hook is set up) or gone (0, when the menu closes) in gMapScreen.shown; it stays 0 when the item icon area ... |
| `find_npc_floor` | Answers the map floor that holds the character's room at its height (n->pos[1], game units); the map screen calls it, with your character, to show your floor |
| `find_next_map_view` | Answers the map's next floor after the one shown (of its 16 slots, going round past the last) that exists (not 0xFF) and is not the one shown, or -1 when there ... |
| `write_background_scroll_uv` | Writes the picture places (texture coordinates, in the picture's dots) of the item message window's scrolling backdrop: across from scrollU to 512 dots ... |
| `advance_background_scroll` | Moves the item message window's backdrop on by 16 dots, going back round once past 512 (its width) |
| `build_file_icon_packet` | Builds the drawing packet for a file's icon on the files page: it copies the 128 by 128 dot picture at src into the graphics chip's memory (at icon->fileTbp), ... |
| `write_dma_tag` | Writes the 4-word header of a block of n quadwords (16-byte pieces) for the graphics chip: a "copy n" tag for the DMA (the chip's copier) and a "pass straight ... |
| `update_files_background_tint` | Keeps the menu's backdrop tinted for your virus level (0 to 3): it sets the tint's steps (4, 16, 24 or 32) and recolours the backdrop only when the steps ... |
| `reset_files_background_tint` | Sets the menu's backdrop tint for your virus level (as update_files_background_tint does, but always recolours) and starts the sparks' frame count again |
| `load_door_records` | Loads the scenario's door file (door%03d.dat, numbered by gOptions.scenario) into gOptions.door when a scenario starts, and turns the file's offsets (places ... |
| `reset_item_screen_marks` | Clears three bytes of the menu's state (gMenu.ui.step and the two after it) and three halfwords (from unk3044) |
| `show_obtained_file` | Opens the menu through its opener (func_006AE420) in mode 3 for your player, with a in the upper half |
| `reset_item_screen_state` | Resets the item page's cursor, choices and pop-ups to their start, and plays a menu sound |
| `draw_local_extra_storage_icon` | Draws the icon of the first extra storage cell (at D_0023B218, D_0023B21A) when o is your character and no choice is being made |
| `is_item_page_ready` | Answers 1 when four of the item page's state bytes hold 1, 1, 1 and 0x10 (D_00720BE1, D_00720BE2, D_00389744 and D_00720BE5; what each is not known yet), else 0 |
| `is_countable_item` | Answers 1 for these items: pesticide spray, flame spray, firebomb, the coloured bottles (File 2 also the empty bottle), recovery medicine, hemostat, antidote, ... |
| `draw_item_message` | Draws the item page's short message (20-dot letters, at 154, 370) while its time lasts, and takes one frame off the time; when it runs out the message is ... |
| `draw_menu_page_five` | Draws the menu's sprite table (D_006FF560: pictures and plain boxes) for page 5, then turns depth writing (the record of what is in front) back on and sets the ... |
| `draw_item_file_pages` | draw_item_file_pages: draws whichever page of the in-game menu is showing |
| `unregister_menu_draw` | Takes the menu page's draw hook (draw_menu_page) off the frame's draw list when it is on, so the page stops being drawn; the menu calls it when it closes |
| `remove_first_position_record_id` | Takes an item's mark off the map: finds the first in-use place record (of 64) with this id (the item's slot), marks it free and moves every record after it up ... |

### [files_and_map_3.c](files_and_map_3.c)

| Function | What it does |
|---|---|
| `project_integer_world_xz` | Turns a place in the world (x, z) into a place on the map screen, by the scale and corner of the floor the map shows |
| `append_sprite_geometry` | Writes the drawing commands for one picture of an item message (a 0x40-byte packet: its texture, then two corners with their texture places) and gives the end ... |
| `get_or_mark_marker_group` | Finds the map's index-th group of room marks |
| `draw_message_subtitle` | Draws the current message as subtitles |
| `load_storage_cells` | Fills the item box panel's 32 cells from the owner's stored items, for our own player only: each cell gets its item, text and details (an empty cell, or an ... |
| `test_same_content_inventory_pair` | Says whether two item entries hold the same item in a way that lets them go together: two stackable items (flag 2) of the same kind, or the same item among a ... |
| `count_sprites` | Counts the pictures in a list (it ends with a negative id) |
| `draw_options_screen` | Draws File 2's OPTIONS page |
| `deactivate_type_four_position_records` | Frees every place record of type 4, then packs the 64-record pool so the records in use come first |
| `update_options_screen` | Runs one frame of the in-game OPTIONS page |
| `SuspendScreen_Run` | Runs one frame of File 1's suspend question (menu page 5): "Suspend the game?" On yes it saves the game to the memory card and marks it suspended; on no it ... |

Drafts that do not match the game yet: `mark_room_seen`.

### [files_background_f2.c](files_background_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `append_sprite_blend_state` | Writes the registers for how a sprite is drawn: mode chooses the clamp and test set-up, blend (0 to 5) the ALPHA value |
| `append_sprite_texture_setup` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, after a texture flush if asked; the log2 ... |
| `append_sprite_geometry` | Writes the two corners of a sprite, and in uv where its texture coordinates are |
| `write_dma_tag` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `append_background_sprite` | Appends one sprite of the background to its packet: how it blends, its texture and its corners, scaled to the screen's width |
| `write_background_scroll_uv` | Writes the scrolling texture coordinates of the open tab |
| `draw_screen_tab_strip` | Draws the strip of three tabs across the top of the screen, then the open one over it with its scrolling picture |
| `bounce_spark_in_box` | Keeps spark i inside the box of the virus picture: one that reaches an edge is put back on it and turns round |
| `Menu_MoveVirusSparks` | Lets the 32 sparks of the virus picture drift for a frame: each sways across its way, takes another way every 64 frames, and stays in the box |
| `Menu_DrawVirusPicture` | Draws the virus picture: its background, the colour of the virus level, as many sparks as the level has, and its frame |

### [inventory_drawing_f2.c](inventory_drawing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_item_count_digits` | Draws a row of digit pictures (10 by 16 pixels each) from a string of digits, skipping leading zeros; an all-zero string still draws one zero |
| `draw_item_atlas_icon` | Draws one item icon from the item icon sheet (texture 0x2604: five icons a row, 48 pixels square), n icons wide, at (x, y); mode 1 draws it solid, any other ... |
| `draw_inventory_screen` | Draws the whole item screen while a player's items are shown: the backdrop pieces (the two player-coloured ones half see-through), each listed player's tab, ... |
| `draw_item_counts` | Draws, for the local player, the count beside each listed item that shows one (and beside the spare place), and the mark on the item in hand |

Drafts that do not match the game yet: `combine_selected_items`.

### [item_asking_notices_f2.c](item_asking_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemNotice_ShowCharacterLine` | Shows help line 0x13 (mode 0) or 0x16 with the character's name in it, in the middle of the screen |
| `ItemNotice_SendOrShow` | Tells another player about an item: with a message online, on this machine's own screen otherwise |

### [item_cursor_and_tab_strip_f1.c](item_cursor_and_tab_strip_f1.c)

**File 1 only.**

Drafts that do not match the game yet: `place_inventory_cursor`, `draw_screen_tab_strip`.

### [item_icon_packets.c](item_icon_packets.c)

| Function | What it does |
|---|---|
| `send_item_icon_packets` | Sends the buffered map icon packet (gMapScreen) to the drawing chip once a frame, ended with an END tag, through the DMA queue, then swaps the two packet ... |
| `enqueue_file_icon_packet` | Sends the buffered file icon packet to the drawing chip once a frame, as send_item_icon_packets does the map's, then swaps the two packet buffers |
| `reset_selected_player_if_unlisted` | Puts the item page back on the player's own items, unless the player chosen now is still one of the four listed (the others in the room) |
| `close_menu_if_not_usable` | Closes the player's own item page when it can no longer stay open: status bits 0x120 (File 1) or 0x140 (File 2) are set, the motion kind is not 9 (unless ... |
| `update_item_page` | update_item_page: runs the item screen (the bag the player opens during play) for one frame |
| `move_bounded_byte_cursor` | Moves a menu cursor over a two-column grid by the held direction: up and down by 2 (one row), right and left by 1, within 0 to limit - 1 |
| `move_item_cursor` | Moves the cursor over the chosen player's two-column item grid by the held direction, stepping over both halves of a wide slot (bit 0x80 of present), and plays ... |

Drafts that do not match the game yet: `append_item_icon_sprite`.

### [item_icon_uploads.c](item_icon_uploads.c)

| Function | What it does |
|---|---|
| `flAdjustScreen` | Sets the screen offset (x, y in pixels) the next sprite packets are drawn at |
| `set_item_icon_palette` | Sets which palette (colour set) the next map or icon packet uses: on the map, 0 a room not yet seen, 1 a room seen, 2 the room the player is in |
| `set_item_icon_color` | Sets the colour word (red, green, blue, alpha) of the next map or icon packets: 0x80808080 is full strength, 0x40808080 half see-through |
| `get_item_icon_row` | Answers where row y of the picture's pixels starts |
| `append_consecutive_item_icon_uploads` | Adds count item icons to the item message's drawing, one after another from left to right, starting at picture row first, with that palette and screen offset; ... |
| `Map_DrawFloor` | Draws floor `floor` of the map at (x, y) on screen, its rooms' sizes times `scale` (`size` is not used): the rooms the player has seen, the room they are in ... |

### [item_list_draw_f2.c](item_list_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemScreen_DrawPlayerItems` | Draws a player's items in a column of the item screen, under that player's name: the icons two by two, and the item carried apart |

### [item_menu_control.c](item_menu_control.c)

| Function | What it does |
|---|---|
| `end_item_selection` | Ends the picking of an item on the item screen |
| `find_free_extra_item_slot` | Finds the first empty slot of one group of a character's extra items (their bag) |
| `ItemMenu_RunBox` | Runs the box of actions on an item for one frame, while it is open on the item page: the list of what can be done with the item (gItemActionLists), and then, ... |
| `reset_selected_player_if_unlisted` | Keeps the item screen on the player picked, unless the character shown is still one of its four listed players |
| `takes_two_cells` | Says whether an item is a wide one, drawn across two cells side by side: the top bit (0x80) of a cell's first byte (present) |
| `ItemMenu_Run` | Runs the item page of the in-game menu for one frame: the cursor over the carried items and over the bag, and the box of actions of the item chosen ... |

### [item_message_files_f1.c](item_message_files_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `test_room_seen` | Answers 1 when the map is loaded and the player has seen room (gMapData.seen), else 0; the map screen draws only the rooms you have been in |
| `load_item_message_files` | Loads the item message files: itmsg.dat (into D_0023BFC0), the scenario's itmsg&lt;number>.dat (D_0023BFC4; from the room archive when the game reads archives) ... |
| `SpecialItem_CopyName` | Answers the name of special item n from spitem.dat: the file keeps it with every byte inverted (each bit flipped), so it is decoded into D_00720770 |
| `copy_special_item_description` | As SpecialItem_CopyName, for the entry's second text (at byte 0x18), decoded into D_00720680 |
| `Char_PlayVoiceStream` | Starts a character's voice (a sound streamed from the disc), picked by which character it is (D_006FFCE0) |
| `remember_far_player_position` | Keeps another player's room and position (not ours) for the map, with a 90-frame count (3 seconds) (wait) the map reads |
| `func_006AE3D0` | Clears an object's 0x174 bytes and marks it in use (byte 4 at 1) |
| `MenuPage_GetIndex` | Answers the open menu page's number, counted from 0 |
| `ItemMenu_GetCellListKind` | Answers which list of actions an item cell has (byte 0x10 of its item's info: the row of D_006D8AB0 the action box shows), 0 for an empty cell, and keeps it in ... |
| `item_shows_count` | Whether the item page draws an item's count (draw_item_counts asks it) |
| `draw_menu_backdrop_and_border` | Draws the in-game menu's background and its border (four strips 16 dots wide) |
| `empty_context_callback` | Does nothing; the game keeps it in a table of scene callbacks (functions a scene calls at set times) |
| `collect_item_positions` | Gathers the places of the items nobody holds, for the map (collect_unowned_flagged_item_positions) |

Drafts that do not match the game yet: `store_position_record`.

### [item_msg_step_background.c](item_msg_step_background.c)

| Function | What it does |
|---|---|
| `queue_menu_background` | queue_menu_background: draws the moving backdrop behind the in-game menu |

### [item_notice_f1.c](item_notice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_item_name_text` | Answers the name of item number itemId, decoded into a shared buffer (D_00723FA2; empty when there is none): items from 10000 up from the scenario's room ... |
| `fill_item_cell_text` | Fills an item text record from an item entry: whose it is, its id, its place, its name and its description |
| `show_item_notice_lines` | Shows the two-line notice of a character asking for an item, centred near the bottom of the screen (y 380 and 402, letter size 20, for 90 frames), after taking ... |

### [item_notices_f2.c](item_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `show_item_notice_lines` | Shows the two-line notice of a character asking for an item, centred near the bottom of the screen (y 380 and 402, letter size 20, for 90 frames), after taking ... |
| `fill_item_cell_text` | Fills an item cell record for the item screen from an item slot: its id, its count, its name and its description, decoded from the scenario's block for a ... |
| `close_status_menu` | Closes the open page of the in-game menu and resets the menu's state |

### [item_pickup_prompt_f2.c](item_pickup_prompt_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_item_prompt` | update_item_prompt: the question "pick this item up?" that comes up when the player's bag is open on an item lying in the room |

### [item_screen_f2.c](item_screen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `set_actor_visible_a` | Makes the actor visible |
| `set_actor_visible_b` | Makes the actor visible |
| `copy_file_title_text` | Copies the first string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `copy_file_description_text` | Copies the second string of a message table entry into a buffer (an empty one when there is none) and returns the buffer |
| `get_item_name_text` | Returns the readable name of an item in a shared buffer (an empty string when it has none) |
| `update_file_pages_menu` | update_file_pages_menu: the file list and the file reader, one frame at a time |
| `draw_item_action_buttons` | Draws the item screen's action buttons: a box for each action of the item (a list ended by 0xFF), a highlight on the chosen one and the action's label centred ... |
| `draw_yes_no_question` | Draws a two-line question with Yes and No, the picked answer (D_00720BE1) in red |

Drafts that do not match the game yet: `place_inventory_cursor`.

### [item_screen_actions_f2.c](item_screen_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `remember_far_player_position` | Stores another player's room and position in the table of remembered positions with a 90-frame wait (the map shows it) |
| `run_item_confirm_screen_a` | The item screen's confirm question, kind A (giving an item to the chosen player) |
| `run_item_confirm_screen_b` | The item screen's confirm question, kind B: as kind A (run_item_confirm_screen_a), but the hand-over helpers get 1 as their last argument and this character ... |
| `run_room_item_take_request` | run_room_item_take_request: picking an item up off the floor in a game where the items are shared between players, so the game must ask before it hands one over |
| `find_next_listed_player` | Answers the next player in the item screen's list of four after the chosen one: forward when pad bit 8 (right) is held, else backward, skipping empty places ... |
| `draw_item_screen_item_model` | Draws the chosen item's 3D model on the item screen, lit by the screen's three lights from a fixed camera: the item in the screen's extra cell (0x1CA0) when ... |

### [item_screen_control.c](item_screen_control.c)

| Function | What it does |
|---|---|
| `ItemMenu_RunScreen` | Runs the box of actions on one of a character's carried items: the player moves over the actions, chooses one and, to combine, picks the other item |

### [item_screen_icons_f1.c](item_screen_icons_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `setup_image_packet_buffers` | Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload the picture's colour tables, whose alpha ... |
| `setup_file_image_packet_buffers` | The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the first free address after the buffer, aligned ... |
| `MapView_ProjectPlayer` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |
| `cycle_ui_subpage` | Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page, resets the state of the page it leaves, ... |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred, when the item went to the local player |
| `draw_item_atlas_icon` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `draw_item_icon_entry` | For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with append_consecutive_item_icon_uploads, or ... |
| `draw_item_count_digits` | Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading zeros; an all-zero string still draws one zero |
| `draw_item_counts` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |
| `draw_item_action_buttons` | Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the chosen one |
| `draw_inventory_screen` | Draws the whole item screen when a player is picked: the backdrop pieces, the player tabs, each player's list, the action buttons, the icons, the counts, the ... |
| `open_found_file` | Like open_file_by_number, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always returns 0 here, so that branch is the one ... |
| `open_file_by_number` | Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its text range to decode_message_text_range; returns 0 when no ... |

### [item_window_page_f1.c](item_window_page_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | draw_menu_page: draws the in-game menu, once a frame while it is open |

### [item_window_page_f2.c](item_window_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | draw_menu_page: draws the in-game menu, once a frame while it is open |

### [map_doors_draw.c](map_doors_draw.c)

| Function | What it does |
|---|---|
| `Map_DrawDoors` | Draws the doors of the rooms you have seen on floor floor of the map screen |

### [map_screen_control.c](map_screen_control.c)

| Function | What it does |
|---|---|
| `stick_speed` | Answers how far the right stick moves the map this frame: up to 4 map units, by how far the stick is pushed (0 to 127) |
| `Map_RunScreen` | Runs the map screen, every frame while it is up |

### [map_screen_draw.c](map_screen_draw.c)

| Function | What it does |
|---|---|
| `Map_DrawScreen` | Draws the map screen, every frame while it is up: the red cross lines through its middle, the floor shown with its doors, the position records' icons, the ... |

### [map_screen_loading_f2.c](map_screen_loading_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `load_screen_data_packs` | load_screen_data_packs: loads what the in-game menu needs to show items, files and the map |
| `load_door_records_f2` | Copies the pack's door piece into the door area (gOptions.door, 0x4000 bytes, cleared first) when a scenario starts, and turns its offsets into addresses, as ... |
| `select_loading_message_pack` | Picks the data the loading message reads (D_0023BFC8; what reads it is not known yet), clears a 0xE8-byte block and sets D_0023BFCC to 0x16000 bytes past the ... |
| `cycle_ui_subpage` | Turns the menu page when you press the page buttons: one way (D_00723FA0 1) steps on, the other (2) steps back, going round the three pages (items, special ... |
| `draw_item_icon_entry` | Draws an item's icon at x, y (dots) for an entry in use whose icon record names a picture (its byte 1 is not 0xFF): from the item icon pictures ... |
| `setup_image_packet_buffers` | Lays out the map page's picture in memory and builds its two drawing packets, one for each of the two screen images the game draws in turn |
| `setup_file_image_packet_buffers` | The same for the files page's picture: 0x80 high, 7 rows of 0x4000 bytes, seven palettes (to clutBase), the halved see-through part while the packs load, and ... |
| `start_screen_data_load` | start_screen_data_load: makes sure the right data is in memory for the menu page about to open |
| `reload_map_if_loaded` | Loads the map again when the scenario has one: points the loader back at the map's place in memory (D_0076A708) and runs it |

### [map_view.c](map_view.c)

| Function | What it does |
|---|---|
| `center_map_view_on_player` | center_map_view_on_player: opens the map with the player's own position in the middle of the screen |
| `MapView_ProjectPlayer` | MapView_ProjectPlayer: works out where a player's marker goes on the map |

### [menu_border_f1.c](menu_border_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_border` | draw_menu_border: draws the black frame round the in-game menu: four solid black bars 16 dots thick along the top, bottom, left and right of the 640 by 448 ... |
| `show_item_use_message` | show_item_use_message: after an item has been given to or used on someone, shows a line with that character's name followed by one of two of the menu's help ... |

### [menu_setup_and_item_actions.c](menu_setup_and_item_actions.c)

| Function | What it does |
|---|---|
| `init_in_game_menu` | Clears the in-game menu's state (gMenu) and the item notices, and points gUiScreen and gMapDefinition at their work areas |
| `clear_item_message` | Takes the item message off the screen: clears its timer and its text |
| `register_menu_draw` | Starts drawing the menu every frame (draw_menu_page becomes a render hook) and marks the menu page shown; only once until it is taken off again |
| `draw_ui_sprites` | Draws n menu sprites in colour: a sprite of kind 0 is a picture from the menu's icon sheet (gMenuIcons; flip mirrors it left to right), any other kind a plain ... |
| `run_item_action_handler` | Runs item action i (equip, use, combine and the like, from the table D_006FFEB0) for character o, then sends the other players any change it made to the ... |
| `mark_own_items_changed` | For the local player's character only: marks its items as changed (item event 0x80) and sets gItemsCombined |
| `clear_position_records` | Clears all 64 position records (the map's marks) |
| `set_item_message` | Shows an item message: keeps its time v (frames at 60 a second, halved when the game runs at 30) and up to 127 bytes of its text |
| `find_room_message_block` | Answers the room message block (of the four loaded, 0x1084 bytes each) whose first byte is id; NULL when none is or nothing is loaded |
| `decode_message_text_range` | Decodes the inverted text src[from] to src[to - 1] into a (each byte XOR 0xFF) |
| `set_window_text_jp` | Sets a message window's text from an inverted text, in Japanese: when the player owns the current flag and the text's first line is the marker line ... |
| `deactivate_first_position_record` | Takes one mark off the map: clears the in-use bit (0x80) of the first of the 64 position records with this id in its second byte |

### [menu_sprite_packets_f1.c](menu_sprite_packets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_item_prompt` | update_item_prompt: the question "pick this item up?" that comes up when the player's bag is open on an item lying in the room |
| `setup_item_preview_model` | Sets up the model slot that shows an item in the menu: its bones' matrices from the room model, its scale, its tilt and the spin you turn it by (itemSpin; ... |

Drafts that do not match the game yet: `append_sprite_blend_state`, `append_sprite_texture_setup`, `append_sprite_geometry`, `write_dma_tag`, `append_background_sprite`.

### [message_files_f2.c](message_files_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Item_ReservePictureBuffers` | Makes room for the item and file pictures in memory; returns the first address after them |
| `Menu_GetOpenPageNumber` | Which page of the in-game menu is open: 1 to 3 the parts of the first page, 4, 5 and 6 pages 2, 4 and 5; 0 none |
| `load_item_message_files` | Loads the item pictures and texts: of the map screen when which is 1, with the map back in the middle, else of the item screen |
| `FileReader_Open` | Opens file n in the file reader: finds it in the chain of files, decodes its title and sets its page list and page count |

### [obtained_item_notice_f2.c](obtained_item_notice_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `get_open_file_page` | get_open_file_page: says which file (document) the player is reading in the in-game menu, and which page of it |
| `show_local_player_obtained_item_text` | show_local_player_obtained_item_text: puts the line "Obtained &lt;item>" on screen when this console's player gets an item |

### [player_status_bytes.c](player_status_bytes.c)

| Function | What it does |
|---|---|
| `refresh_player_ui_status_bytes` | refresh_player_ui_status_bytes: works out what the menu shows beside one player |
| `rebuild_menu_player_list` | rebuild_menu_player_list: decides which players the menu lists, and in what order |

### [special_item_list_page.c](special_item_list_page.c)

| Function | What it does |
|---|---|
| `update_special_item_list_page` | update_special_item_list_page: the special item list, one frame at a time |

### [virus_meter.c](virus_meter.c)

| Function | What it does |
|---|---|
| `show_virus_meter` | show_virus_meter: makes the virus meter pop up on screen for five seconds (0x12C, 300 frames) |

### [window_text_f2.c](window_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_CopySavedFile` | Copies three blocks of saved menu data from record r back into the game: the map data (as long as the record's first word says), D_00767018 (128 bytes) and the ... |
| `Window_SetSpeakerTextF2` | Puts the speaker's name for a message into the window's speaker line (its one caller, LoadingText_Show, is not in C yet) |

Made by `tools/signs.py`.
