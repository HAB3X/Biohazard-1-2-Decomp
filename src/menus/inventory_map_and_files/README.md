# Inventory map and files

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **inventory map and files**

**This folder:** The file, map, message and inventory screens.

## How it works

- The inventory screen, the item box, the map, the file reader and the item messages.
- The item screen shows each player's items and, at the bottom right, the virus percentage ("12.34%"), drawn with digit pictures.
- The file reader lists the files found; an open file shows its title, a page counter ("2/5") and its text with line breaks.
- Every screen runs one frame at a time and adds its drawing commands to the frame's list.
- The items are listed in docs/VALUES.md, Items.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [append_item_icon_sprite_f1.c](append_item_icon_sprite_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `append_item_icon_sprite` | Adds the drawing commands of an item icon: a copy order that sends its picture to the graphics chip, then one picture drawn scaled to the screen's width (640 ... |

### [append_item_icon_sprite_f2.c](append_item_icon_sprite_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `append_item_icon_sprite` | Adds the picture of an item to the drawing list: loads it, then draws it at its place, half as wide for shift 1 |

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
| `get_file_icon_row` | Finds where one of the files page's pictures starts in memory |
| `append_file_icon_sprite` | Adds the drawing commands for one of the files page's pictures to this frame's list, and marks that there is something to send |

### [file_reader_found_f2.c](file_reader_found_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `FoundFile_OpenF2` | Opens the nth file that was found in the file reader, or the nth of all in a game that shows them all |

### [file_reader_page_f1.c](file_reader_page_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_file_text_page` | Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the &lt;c0> and &lt;c1> colour tags, and the arrows for the ... |
| `draw_file_reader_page` | Draws the file list page each frame while it is up (draw_item_file_pages): the frame, then the open file (its icon and text page) when one is open (menu step ... |
| `Inventory_DrawVirusPercent` | Draws the chosen player's virus percentage at the bottom right of the item screen ("12.34%"), as picture digits: the whole part 14 by 24 dots, the dot and the ... |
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
| `Inventory_DrawVirusPercent` | Draws two things: the item screen's background (unless the menu's own drawing job is already set up), then the local player's virus percentage as digit ... |
| `draw_special_item_list_page` | Draws the special item list page (the special items the player has found), every frame while it is up: the frame, then either the chosen item's name and ... |

### [files_and_map.c](files_and_map.c)

| Function | What it does |
|---|---|
| `on_text_window_ended` | An empty function the original calls when a text window ends (clear_text_window and the subtitle code call it) |
| `init_files_background` | Sets the files page's background up from its picture: 16 colour tables (palettes: the lists of colours a picture's dots pick from) after the picture, two lists ... |
| `Map_LoadFile` | Reads the scenario's map file (its name built from the scenario number) into buf, from the disc folder or the scenario archive |
| `open_map_view` | Opens the map when the player looks at it: loads the map file (once per room), reads its header, notes which floors the player may see, and starts on the floor ... |
| `initialize_map_texture_three_palettes` | Sets the map screen (gMapScreen) up from the opened map: its tables, its picture size, three palettes (the second colour is dark green in the second and dark ... |
| `list_room_map_parts` | Lists the map parts (the shapes the map draws) on the room's floor that belong to the room the player is in |
| `copy_up_to_sixteen_map_view_identifier` | Copies each floor's level number into out (at most 16) |
| `read_selected_map_view_float_scale` | Gives floor n's map scale: how far the map is zoomed for that floor |
| `append_palette_uploads` | Adds one copy order (an upload packet: a list of commands that sends data to the graphics chip) for each colour table of the map or of the files background |
| `append_map_psm4_texture_upload_reference` | Adds the copy order that sends the map's picture to the graphics chip |
| `set_files_background_draw_list` | Remembers where the files background's list of drawing commands starts (80 bytes into the background's notes) |
| `find_npc_model_name_index` | Finds a character's look number in the list of other characters' looks (the list ends at 999) |
| `MapData_SaveSnapshot` | Saves the in-game menu's data so the game can put it back later: clears a 2 KB record and copies the menu's three blocks of notes into it (the first cut to ... |
| `reload_map_if_loaded` | Loads the map again when one is open |
| `String_CopyInverted` | Copies text with every byte flipped (each of its eight on/off places turned over), then an end mark: the game keeps its texts flipped in the files, and this ... |
| `load_loading_message` | Sets up the text window's loading text |
| `clear_text_window` | Clears the text window: no text, no work area, its notes emptied, and two options bytes (unk2A and unk3E, not named yet) set back to 0, which closes the message |
| `copy_controller_to_menu_input` | SLES_515.89 has File 2's form: the held buttons are the local player's (the first player's when the session is not mode 1 or 2), and no two buttons are swapped |
| `reset_ui_state_for_previous_subpage` | On the item, special item and file pages (page 0 to 2 of the item screen), puts the page back at its start: clears the menu's step and the three counters after ... |
| `func_006AC490` | Says whether a menu page is open (1) or not (0) |
| `Menu_IsOptionsPageOpen` | Says whether the options page is the open page |
| `gameplay_ui_update_dispatch` | Runs the in-game menu for one frame during play: reads the pad, updates the virus meter, then acts on the open page (see the file's top) |
| `hide_virus_meter` | hide_virus_meter: takes the virus meter off the screen |
| `update_virus_meter` | Shows the virus meter by itself each frame during play: when the virus percent reaches 95, or one of the marks of a table of 12 marks (unless something holds ... |
| `close_status_menu` | Closes the open page of the in-game menu: frees the item picked up, takes the shown item away and resets the menu |
| `get_item_cell_text` | Fills the item text record (whose item it is, its name and its description) for item a, and gives its description |
| `count_row_entries_in_use` | Counts how many of character n's four bag places (a table of each character's own item places) are in use (not -1) |
| `start_item_selection` | Starts picking an item: back to the page's first part, with picking switched on |
| `selected_cell_differs` | Says whether the picked item cell differs from (a, b, c): its first two bytes and the number after them |
| `draw_held_item_marker` | Draws the 40 by 16 dot marker at the place a table gives for item cell n |
| `format_selected_item_text` | Writes the picked record's name (its text from 8 bytes in) into a text line and gives it, or a stand-in text when none is picked |
| `count_found_files` | Counts how many of the scenario's files the player has found |
| `draw_menu_backdrop` | Draws the menu's backdrop: a full-screen colour and the scrolling background, then calls Loading_Request, which does nothing here (an empty function left in ... |

### [files_and_map_f1.c](files_and_map_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `load_menu_icon_images` | Loads the menu's two icon pictures (D_0070D9E0 for the item icons, D_0070DA10 for the file icons) into the memory at D_00306620 the first time and sets up ... |
| `append_item_icon_clut_upload_reference` | Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet |
| `append_file_clut_upload_reference` | Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet |
| `MapData_SaveSnapshot` | Clears a 0x800-byte record and fills it with a snapshot of the three inventory menu data blocks, the first capped at 0x5C0 bytes |
| `MapData_LoadSnapshot` | SLUS_207.65 v2.00: a record other than the fixed one first has its three places set to its own blocks |
| `set_window_text_en` | set_window_text_en: puts a short text into a message window's name line |
| `run_item_confirm_screen_a` | Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_item_confirm_screen_b` | Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on cancel and 1 otherwise |
| `run_room_item_take_request` | run_room_item_take_request: picking an item up off the floor in a game where the items are shared between players, so the game must ask before it hands one over |
| `find_next_listed_player` | Returns the next player in the menu's player list (forward when button bit 3 is held, else backward, skipping empty entries) after the selected one, or -1 when ... |
| `draw_item_screen_item_model` | When byte 0 of the menu state is 0: picks the record at 0x1CA0 of the menu state (or gItemCellA when the local player's byte 0x54F is not 9), and if its first ... |

### [files_and_map_f2.c](files_and_map_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `prepare_message_demo_stream_f2` | Gets the voice of the message on screen ready to play, as File 1's prepare_message_demo_stream does: it builds the message's key from three numbers of the ... |
| `Enemy_RunActionAndRestorePos` | One frame of an enemy that does not move by itself: runs the step of its current action (from a table of actions), marks it to be left alone by the movement ... |
| `Enemy_RunVariantHandler` | One frame of an enemy by its kind: runs the step for its kind (from a table), and when its health is gone sends it to action 2 (dying) and tells the other ... |
| `Actor_KillOnEventFlag` | Kills the actor (health 0) when this console looks after its room (online, the first player in a room runs its enemies) and the story mark the actor names is ... |
| `func_006B5390` | An empty function: it does nothing |
| `start_files_background` | Sets up the files page's moving background: clears the background's notes (1,428 bytes, at a place the scenario's loaded data gives), remembers them, and ... |
| `scenario_silences_map_close` | Tells whether the map closes without its sound in this scenario: 1 for every scenario except scenario 0, Wild Things, End of the Road, Desperate Times, ... |
| `MapView_DiffersFromCurrent` | Says whether the map's floor id cannot be chosen now: 1 for floor 11 in the Underbelly scenario (always), when the floor belongs to another group of floors ... |
| `append_item_icon_clut_upload_reference` | Adds copy orders that send an item icon's colour lists (palettes) to the graphics chip, one block of 16 by 16 colours each, and gives where the next order goes |
| `append_file_clut_upload_reference` | Adds copy orders that send a file picture's colour lists (palettes) to the graphics chip, one block of 16 by 16 colours each, and gives where the next order ... |
| `get_first_screen_pack` | Returns the start of the loaded scenario screen data: the first of its ten parts (which part is what is not known yet) |
| `test_room_seen` | Tells whether the map is loaded and has seen the given room |
| `copy_map_room_name` | Copies the name of the current room from the map's room records (88 bytes each) into dest; the name in the second language when the player's language is not ... |
| `copy_controller_to_menu_input_f2` | Copies the local player's held buttons (or the first player's, when the game is in neither of its online modes, 1 and 2) and the current controller state into ... |
| `func_006BBCB0` | Returns a number kept in the map's notes (2 bytes, from byte 6; what it is is not known yet) while the map page is open, otherwise -1 |
| `Char_PlayVoiceStream` | Starts a character's voice (a sound read from the disc as it plays): the voice its character set has, or sound 189 (0xBD) when it wears another character's ... |
| `split_text_at_tag` | Finds the first mark in the text of the form &lt;xy> that equals tag (such as &lt;I>, where an item's name goes), copies the text after it to out and cuts the text ... |
| `func_006BDE30` | Clears an object's notes (372 bytes), marks it in use and sets its id to -1 (none yet) |
| `item_shows_count` | Whether an item cell shows its count, as File 1's item_shows_count, with two changes: item 0x13 never shows one, and the empty bottle (0x9B) does |
| `draw_menu_border` | Draws four solid black strips, 16 dots wide, along the top, bottom, left and right edges of the 640 by 448 dot screen |
| `draw_menu_backdrop_and_border` | Draws the menu's backdrop (draw_menu_backdrop), then the 16-dot black border of the screen |
| `empty_context_callback` | An empty function: it does nothing |
| `mark_own_items_changed` | Notes that the local player's items changed this frame: sets mark 0x80 of what the player did with items, and one more menu mark (the byte at 0x491340, not ... |
| `clear_position_records_f2` | Clears the map's item place records (512 bytes: the places of items the map marks) |
| `collect_item_positions` | Collects the places of the room's marked items that nobody owns, for the map's item marks |

### [files_and_map_2.c](files_and_map_2.c)

| Function | What it does |
|---|---|
| `MenuPage_SetShown` | Marks the menu page as shown (v 1, when the page's drawing job is added to the frame) or gone (0, when the menu closes); it stays 0 when the item pictures' ... |
| `find_npc_floor` | Answers the map floor that holds the character's room at its height (n->pos[1], game units); the map screen calls it, with your character, to show your floor |
| `find_next_map_view` | Answers the map's next floor after the one shown (of its 16 places, going round past the last) that exists (an empty place holds 255) and is not the one shown, ... |
| `advance_background_scroll` | Moves the item message window's backdrop on by 16 dots, going back round once past 512 (its width) |
| `build_file_icon_packet` | Builds the list of drawing commands (a packet) for a file's icon on the files page: it copies the 128 by 128 dot picture at src into the graphics chip's own ... |
| `update_files_background_tint` | Keeps the menu's backdrop tinted for your virus level (0 to 3): it sets the tint's steps (4, 16, 24 or 32) and recolours the backdrop (colours 1 to 15 of its ... |
| `reset_files_background_tint` | Sets the menu's backdrop tint for your virus level (as update_files_background_tint does, but always recolours) and starts the sparks' frame count again |
| `load_door_records` | Loads the scenario's door file (door%03d.dat, numbered by gOptions.scenario) into gOptions.door when a scenario starts (Scenario_LoadAllResources) |
| `reset_item_screen_marks` | Puts the item screen's page back at its start: clears the menu's step and the two counters after it, and three of the item screen's numbers (from unk3044, not ... |
| `show_obtained_file` | Opens the menu on its files page for your player (through the menu's opener, Menu_Open, in mode 3), with a (the file's number, as a guess) passed along in the ... |
| `reset_item_screen_state` | Resets the item page's cursor, choices and pop-ups to their start, and plays a menu sound |
| `draw_local_extra_storage_icon` | Draws the icon of the first extra storage cell (the spare place for an item beside the inventory) at its place on screen, when o is your character and no ... |
| `is_item_page_ready` | Answers 1 when four of the item page's state bytes hold 1, 1, 1 and 16 (what each is not known yet), else 0 |
| `is_countable_item` | Answers 1 for these items: pesticide spray, flame spray, firebomb, the coloured bottles (File 2 also the empty bottle), recovery medicine, hemostat, antidote, ... |
| `draw_item_message` | Draws the item page's short message (20-dot letters, at 154 across, 370 down) while its time lasts |
| `draw_menu_page_five` | Draws the menu's table of pieces (pictures and plain boxes) for page 5 of the menu, then turns depth writing (the record of what is in front) back on and sets ... |
| `draw_item_file_pages` | Draws whichever page of the in-game menu is showing |
| `unregister_menu_draw` | Takes the menu page's drawing job (draw_menu_page) off the frame's list of drawing jobs when it is on, so the page stops being drawn; the menu calls it when it ... |
| `remove_first_position_record_id` | Takes an item's mark off the map: finds the first in-use place record (of 64) with this id (the item's slot), marks it free and moves every record after it up ... |

### [files_and_map_3.c](files_and_map_3.c)

| Function | What it does |
|---|---|
| `project_integer_world_xz` | Turns a place in the world (x, z, in game units) into a place on the map screen: it measures from the corner of the floor the map shows, divides by 100 (the ... |
| `get_or_mark_marker_group` | Finds the map's index-th group of door marks (the doors the map draws for a room) |
| `mark_room_seen` | Marks a room as seen on the map (reloading the map first when it is loaded) and marks every door mark of the room's groups |
| `draw_message_subtitle` | Draws the current message as subtitles |
| `load_storage_cells` | Fills the item box panel's 32 cells from the owner's stored items, for our own player only: each cell gets its item, text and details (an empty cell, or an ... |
| `test_same_content_inventory_pair` | Says whether two item cells hold the same item in a way that lets them go together: two items marked stackable (the cell's mark 2) with the same id, or the ... |
| `count_sprites` | Counts the pictures in a list (it ends with a negative id) |
| `draw_options_screen` | Draws File 2's OPTIONS page |
| `deactivate_type_four_position_records` | Frees every map place record of type 4 (one kind of map mark; which is not known yet), then closes the gaps in the pool of 64 records: for each free record it ... |
| `update_options_screen` | Runs one frame of the in-game OPTIONS page |
| `SuspendScreen_Run` | Runs one frame of File 1's suspend question (menu page 5): "Suspend the game?" On yes it saves the game to the memory card and marks it suspended; on no it ... |

### [files_background_f1.c](files_background_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `append_sprite_blend_state` | Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value |
| `append_sprite_texture_setup` | Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its palette at cbp, optionally preceded by a texture flush; ... |
| `append_sprite_geometry` | Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet |
| `write_dma_tag` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `append_background_sprite` | Appends one sprite of the files background to its draw packet: the alpha mode, the texture setup and the textured quad, scaled to the screen width |
| `write_background_scroll_uv` | Writes the scrolling texture coordinates of the item message background |
| `draw_screen_tab_strip` | Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the background's scrolling picture |
| `Menu_DrawItemPagePanels` | Queues the inventory screen's background sprites: the ECG scrolling strip tinted for the local player's health level, the four player pocket backdrops, the ... |
| `bounce_spark_in_box` | Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is put back on it and turns round on that axis |
| `Menu_MoveVirusSparks` | Steps the 32 sparks of the files background unless the local player is busy in D_00477974: turns and rescales each spark's step every 16 frames, picks a new ... |
| `Menu_DrawVirusPicture` | Queues the files screen's four background sprites (D_006FFB70) after Menu_MoveVirusSparks, unless D_0048C00E is clear or this player's flag 0x1000 is set: the ... |

### [files_background_f2.c](files_background_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `append_sprite_blend_state` | Writes the graphics chip's see-through settings for the menu's background picture: blend (0 to 5) picks how the picture mixes with what is behind it, and mode ... |
| `append_sprite_texture_setup` | Writes the graphics chip's picture settings for a picture of width w and height h: where the picture is in the chip's memory (tbp) and where its colour list is ... |
| `append_sprite_geometry` | Writes the two corners of a sprite, and in uv where its texture coordinates are |
| `write_dma_tag` | Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command |
| `append_background_sprite` | Appends one sprite of the background to its packet: how it blends, its texture and its corners, scaled to the screen's width |
| `write_background_scroll_uv` | Writes the scrolling texture coordinates of the open tab |
| `draw_screen_tab_strip` | Draws the strip of three tabs across the top of the screen, then the open one over it with its scrolling picture |
| `Menu_DrawItemPagePanels` | Draws the panels of the item page: the moving stripes in the colour of the health, a panel for each player, the frame round the chosen cell, and the list of ... |
| `bounce_spark_in_box` | Keeps spark i of the files screen's background inside its box (x 522 to 580, y 334 to 392 on screen): a spark that reaches an edge is put back on it and turns ... |
| `Menu_MoveVirusSparks` | Lets the 32 sparks of the virus picture drift for a frame: each sways across its way, takes another way every 64 frames, and stays in the box |
| `Menu_DrawVirusPicture` | Draws the virus picture: its background, the colour of the virus level, as many sparks as the level has, and its frame |

### [find_floor_of_room.c](find_floor_of_room.c)

| Function | What it does |
|---|---|
| `is_jim_in_underbelly_room_4` | Returns 1 in the Underbelly scenario's room 4 when the local player is Jim (character 2), else 0 |
| `is_room` | Whether a room of the map is the given one |
| `find_floor_of_room` | Finds which floor of the map a room is on, given a height y (game units): it looks only at floors lower than the floor above y, and gives the first of them ... |

### [gameplay_ui_update_dispatch_f2.c](gameplay_ui_update_dispatch_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `gameplay_ui_update_dispatch` | Runs the page that is open: items, files, map, options or the suspend screen |

### [init_files_background_f2.c](init_files_background_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `init_files_background` | Sets up the moving background of the file screen in the memory at `img`: its colours, the lists that load its pictures, and 32 sparks that drift |

### [inventory_drawing_f2.c](inventory_drawing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_item_count_digits` | Draws a row of digit pictures (10 by 16 pixels each) from a string of digits, skipping leading zeros; an all-zero string still draws one zero |
| `draw_item_atlas_icon` | Draws one item icon from the item icon sheet (texture 0x2604: five icons a row, 48 pixels square), n icons wide, at (x, y); mode 1 draws it solid, any other ... |
| `draw_inventory_screen` | Draws the whole item screen while a player's items are shown: the backdrop pieces (the two player-coloured ones half see-through), each listed player's tab, ... |
| `draw_item_counts` | Draws, for the local player, the count beside each listed item that shows one (and beside the spare place), and the mark on the item in hand |

### [item_asking_notices_f2.c](item_asking_notices_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `ItemNotice_ShowCharacterLine` | Shows help line 0x13 (mode 0) or 0x16 with the character's name in it, in the middle of the screen |
| `ItemNotice_SendOrShow` | Tells another player about an item: with a message online, on this machine's own screen otherwise |

### [item_icon_packets.c](item_icon_packets.c)

| Function | What it does |
|---|---|
| `send_item_icon_packets` | Sends this frame's list of item icon drawing commands (kept in the picture notes, gMapScreen) to the graphics chip, with an end mark, through the console's ... |
| `enqueue_file_icon_packet` | Sends this frame's list of file icon drawing commands to the graphics chip, as send_item_icon_packets does for the item icons (the same "hide when the menu is ... |
| `reset_selected_player_if_unlisted` | Puts the item page back on the player's own items, unless the player chosen now is still one of the four listed (the others in the room) |
| `close_menu_if_not_usable` | Closes the player's own item page when it can no longer stay open: the player's status marks 0x120 (File 1) or 0x140 (File 2) are on (not named yet), the ... |
| `update_item_page` | update_item_page: runs the item screen (the bag the player opens during play) for one frame |
| `move_bounded_byte_cursor` | Moves a menu cursor over a two-column grid by the held direction: up and down by 2 (one row), right and left by 1, within 0 to limit - 1 |
| `move_item_cursor` | Moves the cursor over the chosen player's two-column item grid by the held direction, stepping over both halves of a wide slot (a cell whose item takes two ... |

### [item_icon_uploads.c](item_icon_uploads.c)

| Function | What it does |
|---|---|
| `flAdjustScreen` | Sets the screen offset (x, y in pixels) the next lists of picture drawing commands are drawn at |
| `set_item_icon_palette` | Sets which palette (colour set) the next map or icon packet uses: on the map, 0 a room not yet seen, 1 a room seen, 2 the room the player is in |
| `set_item_icon_color` | Sets the colour word (red, green, blue, alpha) of the next map or icon packets: 0x80808080 is full strength, 0x40808080 half see-through |
| `get_item_icon_row` | Answers where icon y of the picture starts (each row of the picture holds one icon) |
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
| `reset_selected_player_if_unlisted` | Puts the item screen back on your own player, unless the player chosen now is still one of the four listed (the others in the room) |
| `takes_two_cells` | Says whether an item is a wide one, drawn across two cells side by side: the top bit (0x80) of a cell's first byte (present) |
| `ItemMenu_Run` | Runs the item page of the in-game menu for one frame: the cursor over the carried items and over the bag, and the box of actions of the item chosen ... |

### [item_menu_fill_cells.c](item_menu_fill_cells.c)

| Function | What it does |
|---|---|
| `set_cell` | Shows an item in a cell of the item menu; item 0 empties the cell |
| `ItemMenu_FillCells` | Fills a player's cells of the item menu and our own storage cells, as the copy below does; the US and PAL discs of File 1 read the hidden mark once, and leave ... |

### [item_message_files_f1.c](item_message_files_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `test_room_seen` | Answers 1 when the map is loaded and the player has seen room (gMapData.seen), else 0; the map screen draws only the rooms you have been in |
| `load_item_message_files` | Loads the item message files: itmsg.dat (into D_0023BFC0), the scenario's itmsg&lt;number>.dat (D_0023BFC4; from the room archive when the game reads archives) ... |
| `SpecialItem_CopyName` | Answers the name of special item n from spitem.dat: the file keeps it with every byte flipped (each of its on/off places turned over), so it is decoded into ... |
| `copy_special_item_description` | As SpecialItem_CopyName, for the entry's second text (its description, 24 bytes into the entry), decoded into a text line |
| `Char_PlayVoiceStream` | Starts a character's voice (a sound streamed from the disc), picked by which character it is (D_006FFCE0) |
| `remember_far_player_position` | Keeps another player's room and position (not ours) for the map, with a 90-frame count (3 seconds) (wait) the map reads |
| `func_006AE3D0` | Clears an object's notes (372 bytes) and marks it in use |
| `MenuPage_GetIndex` | Answers the open menu page's number, counted from 0 |
| `ItemMenu_GetCellListKind` | Answers which list of actions an item cell has (its item's action list, from the item's settings: which row of the action box's table shows), 0 for an empty ... |
| `item_shows_count` | Whether the item page draws an item's count (draw_item_counts asks it) |
| `draw_menu_backdrop_and_border` | Draws the in-game menu's background and its border (four strips 16 dots wide) |
| `empty_context_callback` | Does nothing; the game keeps it in a table of scene callbacks (functions a scene calls at set times) |
| `collect_item_positions` | Gathers the places of the items nobody holds, for the map (collect_unowned_flagged_item_positions) |

### [item_msg_step_background.c](item_msg_step_background.c)

| Function | What it does |
|---|---|
| `queue_menu_background` | queue_menu_background: draws the moving backdrop behind the in-game menu |

### [item_notice_f1.c](item_notice_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `get_item_name_text` | Answers the name of item number itemId, decoded into a shared buffer (D_00723FA2; empty when there is none): items from 10000 up from the scenario's message ... |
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
| `copy_file_title_text` | Copies a special item's name (the first text of its message table entry) into a text line, or an empty one when there is none, and returns the line |
| `copy_file_description_text` | Copies a special item's description (the second text of its message table entry) into a text line, or an empty one when there is none, and returns the line |
| `get_item_name_text` | Returns the readable name of an item in a shared buffer (an empty string when it has none) |
| `update_file_pages_menu` | update_file_pages_menu: the file list and the file reader, one frame at a time |
| `draw_item_action_buttons` | Draws the item screen's action buttons: a box for each action of the item (a list ended by 0xFF), a highlight on the chosen one and the action's label centred ... |
| `draw_yes_no_question` | Draws a two-line question with Yes and No, the picked answer in red |

### [item_screen_actions_f2.c](item_screen_actions_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `remember_far_player_position` | Stores another player's room and position (in game units) in the map's table of remembered positions, with a wait of 90 frames, so the map can show where they ... |
| `run_item_confirm_screen_a` | The item screen's confirm question, kind A (giving an item to the chosen player) |
| `run_item_confirm_screen_b` | The item screen's confirm question, kind B: as kind A (run_item_confirm_screen_a), but the functions that hand the item over are told 1 at the end of their ... |
| `run_room_item_take_request` | run_room_item_take_request: picking an item up off the floor in a game where the items are shared between players, so the game must ask before it hands one over |
| `find_next_listed_player` | Answers the next player in the item screen's list of four after the chosen one: forward when pad bit 8 (right) is held, else backward, skipping empty places ... |
| `draw_item_screen_item_model` | Draws the chosen item's 3D model on the item screen, lit by the screen's three lights from a fixed camera: the item in the screen's extra cell (the spare ... |

### [item_screen_control.c](item_screen_control.c)

| Function | What it does |
|---|---|
| `ItemMenu_RunScreen` | Runs the box of actions on one of a character's carried items: the player moves over the actions, chooses one and, to combine, picks the other item |

### [item_screen_icons_f1.c](item_screen_icons_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `setup_image_packet_buffers` | Sets out the memory for the map page's picture from `base` (its notes are gMapScreen): the picture, then its colour lists (palettes), then two lists of copy ... |
| `setup_file_image_packet_buffers` | The same for the files page's picture: its sizes, its colour lists' see-through amount halved, and the two lists of copy orders; returns where the free memory ... |
| `MapView_ProjectPlayer` | Puts player's place on the view's map in out (x, y); 0 when no map is loaded or the map is not placed |
| `cycle_ui_subpage` | Turns the menu to its next page (when the page buttons asked 1) or the one before (2), round the three pages (items, special items, files): remembers the old ... |
| `show_local_player_obtained_item_text` | Shows the "obtained &lt;item>" line, centred at 380 dots down in 20-dot letters, for 90 frames (3 seconds), when the item went to the local player; not while the ... |
| `draw_item_atlas_icon` | Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells wide, at (x, y); mode 1 draws it fully opaque white, any ... |
| `draw_item_icon_entry` | Draws an item's icon at x, y (dots) for an item cell in use whose icon record names a picture (an empty record holds 255): from the item icon pictures ... |
| `draw_item_count_digits` | Draws an item's count as digit pictures, from a text of digits, leaving out leading zeros; a count of 0 still draws one zero |
| `draw_item_counts` | Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot), marking the slot of the item in hand |
| `draw_item_action_buttons` | Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the chosen one |
| `draw_inventory_screen` | Draws the whole item screen when a player is picked: the backdrop pieces, the player tabs, each player's list, the action buttons, the icons, the counts, the ... |
| `open_found_file` | Opens the n-th found file for reading: like open_file_by_number, but it counts only the files the player has found (each has a found mark) |
| `open_file_by_number` | Opens file n of the scenario's file texts for reading: walks to its entry (each entry says where the next one starts) and hands its text to ... |

### [item_window_page_f1.c](item_window_page_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | Draws the in-game menu, once a frame while it is open (register_menu_draw adds it to the frame's list of drawing jobs; unregister_menu_draw takes it off) |

### [item_window_page_f2.c](item_window_page_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_menu_page` | Draws the in-game menu, once a frame while it is open (register_menu_draw adds it to the frame's list of drawing jobs; unregister_menu_draw takes it off) |

### [load_files_screen_data_f1.c](load_files_screen_data_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `load_files_screen_data` | Loads the files page's background picture (the first time only) and the scenario's file texts after it, past the map in the map's memory |

### [loading_text_show_f1.c](loading_text_show_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `advance_msg_hdr` | Notes how many texts the load message file at m has and steps past its 8-byte heading |
| `LoadingText_Show` | Shows a text on the loading screen: mode 0 picks the text of this room and kind from the load message file (shown for 0x17 frames), any other mode the room's ... |

### [map_add_room_sprite.c](map_add_room_sprite.c)

| Function | What it does |
|---|---|
| `Map_AddRoomSprite` | Adds the drawing commands (a packet) for one room's picture on the map: the sprite set up in map (its place, size, depth and colour, and where the picture lies ... |

### [map_doors_draw.c](map_doors_draw.c)

| Function | What it does |
|---|---|
| `Map_DrawDoors` | Draws the doors of the rooms you have seen on floor floor of the map screen |

### [map_init_texture_f2.c](map_init_texture_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_InitTexture` | Sets up the map's picture from the opened map file: its rooms, floors and size, three palettes, and the two packet lists (used on alternate frames) that send ... |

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
| `load_door_records_f2` | Copies the pack's door piece into the door area (16 KB, cleared first) when a scenario starts (Scenario_LoadAllResources), and turns its first number (a place ... |
| `select_loading_message_pack` | Picks the data the loading message reads (what reads it is not known yet), clears the text window's notes (232 bytes) and sets the window's work area (88 KB ... |
| `cycle_ui_subpage` | Turns the menu page when you press the page buttons: one way (D_00723FA0 1) steps on, the other (2) steps back, going round the three pages (items, special ... |
| `draw_item_icon_entry` | Draws the icon of the item in one cell of the item screen, at x, y (dots), unless the cell or its picture is empty |
| `setup_image_packet_buffers` | Lays out the map page's picture in memory and builds its two drawing packets, one for each of the two screen images the game draws in turn |
| `setup_file_image_packet_buffers` | The same for the files page's picture: 128 high, 7 rows of 16 KB, seven colour lists (to clutBase), their see-through part halved while the packs load, and the ... |
| `start_screen_data_load` | start_screen_data_load: makes sure the right data is in memory for the menu page about to open |
| `reload_map_if_loaded` | Loads the map again when the scenario has one: points the loader back at the map's place in memory (D_0076A708) and runs it |

### [map_view.c](map_view.c)

| Function | What it does |
|---|---|
| `center_map_view_on_player` | center_map_view_on_player: opens the map with the player's own position in the middle of the screen |
| `MapView_ProjectPlayer` | MapView_ProjectPlayer: works out where a player's marker goes on the map |

### [mark_room_seen_f2.c](mark_room_seen_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `mark_room_seen` | Marks a room as seen on the map, with everything that belongs to its parts |

### [menu_border_f1.c](menu_border_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `draw_menu_border` | draw_menu_border: draws the black frame round the in-game menu: four solid black bars 16 dots thick along the top, bottom, left and right of the 640 by 448 ... |
| `show_item_use_message` | After an item has been given to or used on someone, shows a line with that character's name followed by one of two of the menu's help texts, centred near the ... |

### [menu_draw_item_page_text_f1.c](menu_draw_item_page_text_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_DrawItemPageText` | Draws the bottom info area of the item screen: the picked item's name, the highlighted item's name, count or ammo, the combine or exchange prompt (including ... |

### [menu_draw_item_page_text_f2.c](menu_draw_item_page_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `write_item_name` | Writes the name of an item of the page |
| `Menu_DrawItemPageText` | Draws the words of the item page: the name and number of the chosen item, what is offered, and the question about it |

### [menu_draw_player_item_grid_f1.c](menu_draw_player_item_grid_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_DrawPlayerItemGrid` | Draws a player's panel on the item screen, in panel slot `slot`: the player's name and its pockets, two to a row (a cell flagged 0x80 takes a whole row), ... |

### [menu_draw_player_items_f1.c](menu_draw_player_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_DrawPlayerItems` | Draws one player's part of the item page: the card with the picture of the character and the state of health, a frame for each item slot, a light on the slot ... |

### [menu_draw_player_items_f2.c](menu_draw_player_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_DrawPlayerItems` | Draws the items of one player: the frame, the name, the state of health and the picture of each item |

### [menu_load_player_items_f1.c](menu_load_player_items_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_LoadPlayerItems` | Fills the cells of a player's page with the items carried: the name of the character, each item with its picture, and where the cursor starts |

### [menu_load_player_items_f2.c](menu_load_player_items_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_LoadPlayerItems` | Fills the cells of a player's page with the items carried: the name of the character, each item with its picture, and where the cursor starts |

### [menu_open_f1.c](menu_open_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `Menu_Open` | Opens the menu in `mode` (the low half of a; the high half is the file to show in mode 3) for `player`: 0 the items, 1 the map (only in the scenarios that have ... |

### [menu_open_f2.c](menu_open_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_Open` | Opens the menu on a page for a player: 0 the items, 1 the map, 2 a page that stays 150 frames, 3 the files, 4 and 5 the options |

### [menu_run_combine_step_f2.c](menu_run_combine_step_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Menu_RunCombineStep` | Combines the item with the one under the cursor: finds what the two make, lets the character do it, and puts the result back in its place |

### [menu_run_pick_up_question_f2.c](menu_run_pick_up_question_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `take_into_extra` | Puts the item into the first empty one of `count` extra places, or refuses it when they are all taken |
| `Menu_RunPickUpQuestion` | Runs the question whether our player takes the item it reached for, once a frame while the menu shows it |

### [menu_setup_and_item_actions.c](menu_setup_and_item_actions.c)

| Function | What it does |
|---|---|
| `init_in_game_menu` | Clears the in-game menu's state (gMenu) and the item notices, points gUiScreen and gMapDefinition at their work areas, and sets two game marks to 1: ... |
| `clear_item_message` | Takes the item message off the screen: clears its timer and its text |
| `register_menu_draw` | Starts drawing the menu every frame (draw_menu_page is added to the frame's list of drawing jobs) and marks the menu page shown; only once until it is taken ... |
| `draw_ui_sprites` | Draws n menu sprites in colour: a sprite of kind 0 is a picture from the menu's icon sheet (gMenuIcons; flip mirrors it left to right), any other kind a plain ... |
| `run_item_action_handler` | Runs item action i (equip, use, combine and the like, from the table D_006FFEB0) for character o, then sends the other players any change it made to the ... |
| `mark_own_items_changed` | For the local player's character only: marks its items as changed (its mark 0x80 of what it did with items) and sets gItemsCombined |
| `clear_position_records` | Clears all 64 position records (the map's marks) |
| `set_item_message` | Shows an item message: keeps its time v (frames at 60 a second, halved when the game runs at 30) and up to 127 bytes of its text |
| `find_room_message_block` | Answers the scenario's message block (of the four loaded, 4,228 bytes each) whose first byte is id (the callers give the scenario number); NULL when none is or ... |
| `decode_message_text_range` | Unscrambles the flipped text from place `from` up to (not including) place `to` of src into a (each byte flipped back) |
| `set_window_text_jp` | Sets a message window's text from a flipped (scrambled) text, in Japanese: when the player has the current story mark and the text's first line is a marker ... |
| `deactivate_first_position_record` | Takes one mark off the map: clears the in-use mark (0x80) of the first of the 64 position records with this id in its second byte |

### [menu_sprite_packets_f1.c](menu_sprite_packets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `update_item_prompt` | The question "pick this item up?" that comes up when the player's bag is open on an item lying in the room |
| `setup_item_preview_model` | Sets up the model slot that shows an item in the menu: its bones' positions and turns (each kept as a matrix, a 4 by 4 table of numbers) from the room model, ... |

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
| `show_local_player_obtained_item_text` | Puts the line "Obtained &lt;item>" on screen for 3 seconds when this console's player gets an item |

### [place_inventory_cursor.c](place_inventory_cursor.c)

| Function | What it does |
|---|---|
| `row_of` | Counts the players before a player in this room: the place of its list on the screen (0 for this machine's own) |
| `place_inventory_cursor` | Works out where the item cursor sits on the item screen for one entry of a list, and stores that place in one of the two cursor records (`second` picks which) ... |

### [player_status_bytes.c](player_status_bytes.c)

| Function | What it does |
|---|---|
| `refresh_player_ui_status_bytes` | refresh_player_ui_status_bytes: works out what the menu shows beside one player |
| `rebuild_menu_player_list` | rebuild_menu_player_list: decides which players the menu lists, and in what order |

### [position_record_store.c](position_record_store.c)

| Function | What it does |
|---|---|
| `store_position_record` | Notes where an item lies, for the map |

### [special_item_list_page.c](special_item_list_page.c)

| Function | What it does |
|---|---|
| `update_special_item_list_page` | update_special_item_list_page: the special item list, one frame at a time |

### [timer_draw_f2.c](timer_draw_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Timer_Draw` | Draws the clock of the scenario: minutes, seconds and hundredths, or a sign that fades in and out when it has stopped |

### [virus_meter.c](virus_meter.c)

| Function | What it does |
|---|---|
| `show_virus_meter` | Makes the virus meter pop up on screen for ten seconds (0x12C, 300 frames at 30 a second) |

### [window_text_f2.c](window_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Map_CopySavedFile` | Puts the in-game menu's saved data back, the other half of MapData_SaveSnapshot: copies three blocks from record r into the game: the map's data (as many bytes ... |
| `Window_SetSpeakerTextF2` | Puts the speaker's name for a message into the window's speaker line (its one caller, LoadingText_Show, is not in C yet) |

Made by `tools/signs.py`.
