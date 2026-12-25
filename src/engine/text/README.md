# Text

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **text**

**This folder:** Fonts and writing text on the screen.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [card_message_groups_f1.c](card_message_groups_f1.c)

**File 1 only.**

### [card_message_tables_f1.c](card_message_tables_f1.c)

**File 1 only.**

### [card_message_tables_f2.c](card_message_tables_f2.c)

**File 2 only.**

### [card_prompt_tables_f1.c](card_prompt_tables_f1.c)

**File 1 only.**

### [card_prompt_tables_f2.c](card_prompt_tables_f2.c)

**File 2 only.**

### [extra_char_tables_f1.c](extra_char_tables_f1.c)

**File 1 only.**

### [extra_char_tables_f2.c](extra_char_tables_f2.c)

**File 2 only.**

### [font.c](font.c)

| Function | What it does |
|---|---|
| `set_up_font_over_vram` | Sets the font up over the VRAM block gOptionsFontTbp holds, 0 when there is none |
| `set_font_square_size` | Sets the width of the characters, their height and the step to the next line to size, on the list that text goes to now |
| `set_active_font_cursor_xy` | Sets the active font's text position |
| `set_active_font_draw_order` | Sets the active font's draw depth |
| `set_active_font_no_shadow` | Sets whether the active font draws without its black shadow (0 draws the shadow) |
| `set_active_font_render_flag` | Sets the flag that switches render state 0x6C on when the main list is sent |
| `set_active_font_palette_index` | Sets the active font's palette (CLUT) index |
| `set_active_font_packed_rgba` | Sets the active font's colour (packed RGBA) |
| `append_gs_image_upload_dma_packet` | GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp |
| `append_font_blend_and_clamp_packet` | GS packet at the start of a list: sets the blend mode (register 0x42) and clamps texture coordinates to the glyph size (register 0x08) |
| `append_font_gs_state_packet` | The same as append_font_blend_and_clamp_packet's packet, then the Z buffer register with writes masked |
| `append_font_palette_uploads` | Adds the orders that send the font's palettes (its colours) to the graphics chip |
| `set_up_picture_font_list` | Sets the second draw list up for font mode over the font file at font, with no glyph buffers of its own, and returns the font file's address |
| `set_up_main_list_in_own_memory` | Sets the main draw list up for font mode over the font file at font, with its packet buffers in the memory after the glyph buffers instead of the fixed ones |
| `load_eighth_font_into_own_block` | Loads the eighth font file into its own 2.5 MB block and sets the main draw list up over it |
| `load_font_and_start_text_list` | Loads font file `mode` (with the top bit set, the file is already in memory and is not read again), sets the main draw list up over it and starts the text |
| `register_unique_render_callback_up` | Adds a function to the per-frame draw callbacks (at most 8) unless it is already there |
| `unregister_render_callback` | Removes a per-frame callback |
| `admit_text_priority_span` | Tells whether a line of size at y can be added: no when a line of a smaller priority number overlaps it on the screen or all 32 lines are in use |
| `is_message_new` | Returns 0 when a line with the same text is already shown at y, else 1 |
| `create_queued_text_record` | Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way; its alpha, or NULL. Name: worked out from what it does (first ... |
| `create_text_message_unless_suppressed` | Shows a line of text with no fade, except that a line of priority below 6 is dropped while the game shows the text itself (an overlay is loaded and the game's ... |
| `create_priority1_text_message_alpha` | Shows text at x, y for timer frames (prio 1, no fade) at alpha |
| `clear_timed_messages` | Drops the text of every line in use that is timed and has a priority |
| `deactivate_queued_messages_by_text` | Takes away the lines showing text t |
| `clear_message_queue` | Clears every line |
| `start_message_queue` | Clears the 32 queued text lines and registers the callback that draws them |
| `func_001B2C70` | Does nothing |
| `func_001B2C80` | Does nothing |
| `select_font6_reset_text_workspace` | Selects font 6, then clears the queued text lines and registers their draw callback |
| `clear_text_queue_and_unregister` | Clears the queue of text lines and takes their drawing off the frame's jobs |
| `draw_queued_messages` | Each frame, when messages are switched on, draws every used line of the text queue at its position, size and colour |
| `advance_queued_text_lifetimes` | Once a frame: counts down each line's timer, fades lines in and out, and removes finished ones |
| `read_tag` | Reads the tag that starts with `c` ("&lt;p >", "&lt;c >") into tag; s is the text after `c`. Name: worked out from what it does |
| `measure_first_line_half_width` | Out: the width of a text's first line, counted in half-width letters (a Japanese character counts 2; tags count nothing) |
| `draw_tagged_text_runs` | Draw a string at (x, y); \n starts a new line at x |
| `remap_byte_to_extended_pair` | Gives the font code of a half-width character for fonts that are not Shift JIS: shifts the code into the font's range, with 0xA5 special |
| `remap_single_byte_font_code` | Maps a one-byte character to a font code: Sony's ASCII-to-Shift-JIS table for encoding 0, else remap_byte_to_extended_pair |
| `JisCell` | Out: the cell of a character in its row of the JIS character table (the second half of its code) |
| `map_char_pair_to_glyph_index` | The character's glyph number in the font: row \* 94 + cell of its JIS code |
| `expand_glyph_pixels_for_frame` | The glyph's pixels, expanded into this frame's upload buffer when the font is packed Name: worked out from what it does |
| `expand_glyph_2bit_to_4bit` | Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when the list's turned member is set; returns the end |
| `append_font_texture_glyph_packet` | GS packet: upload the glyph and draw it as a sprite at the list's position Name: worked out from what it does (first given by a fan's label list) |
| `draw_text_at_cursor` | Adds a string's characters to the main list, each with a black shadow unless the list's noShadow is set, the online mode is 3 or a disabled-feature query for ... |
| `expand_glyph_pictures` | Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end |
| `draw_text_immediately` | Draws s at the main list's pen without a shadow, as its own packet chain that is queued at once (the send-now mode), if the buffer has room |
| `lookup_font_codepoint` | The glyph for a Unicode character: a 256-entry page table at the start of the font, then pages of 256 u16 glyph numbers (+1, 0 = none) |
| `is_glyph_in_range` | Tells whether a glyph number is below the draw list's glyph count |
| `classify_font_char_span` | Returns the number of bytes in the character at s (0 at the end), plus 0x10 when it takes two cells: every two- byte Shift JIS character, a control character, ... |
| `func_001B5ED0` | Always answers 1 (the lobby code tests it) |
| `func_001B5EE0` | Does nothing |
| `Font_SetSlotColours` | Does nothing |
| `Font_SetHalfType` | Does nothing |
| `Font_DoNothing` | Does nothing |
| `Font_EndText` | Does nothing |
| `func_001B5F30` | Does nothing |
| `set_font_glyph_sizes` | Sets the width of the characters and their height separately, on the list that text goes to now |
| `set_active_font_cursor_xy_second_entry` | Same as set_active_font_cursor_xy; the lobby code calls this copy |
| `set_active_font_draw_order_second_entry` | Same as set_active_font_draw_order; the lobby code calls this copy |
| `set_second_font_clut` | Same as set_active_font_palette_index; the lobby code calls this copy |
| `set_second_font_color` | Same as set_active_font_packed_rgba; the lobby code calls this copy |
| `draw_text_no_shadow` | Draws s at the main list's pen without a shadow |
| `draw_formatted_default_font_text` | Draws a text made from a format and values (as printf does) with draw_text_no_shadow |
| `begin_immediate_text_list` | Puts the main list into send-now mode: starts again from its first buffer with all of its packet space free |
| `end_font_packet_segment` | Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes |
| `draw_expanded_glyphs_with_shadow` | Draws s from glyph pictures already expanded one after another in buf: each glyph twice, first as a shadow (offset 2,2, one layer back, colour reduced to its ... |
| `draw_debug_text` | Prints a string at the cursor, wrapping at 640 and stopping below 448 |
| `append_atlas_glyph_sprite` | A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two corners' UV and XYZ. Returns the next packet slot |

### [gallery_label_tables_f2.c](gallery_label_tables_f2.c)

**File 2 only.**

### [hdd_prompt_tables_f2.c](hdd_prompt_tables_f2.c)

**File 2 only.**

### [knjsub.c](knjsub.c)

| Function | What it does |
|---|---|
| `sjis2jis_nec` | sjis2jis_nec: finds a Japanese letter's place in the font |
| `ascii2sjis_sce` | ascii2sjis_sce: finds the wide (Japanese-width) form of a narrow character (one stored as a single byte, a number from 0 to 255) in Sony's font |

### [language_tables_f2.c](language_tables_f2.c)

**File 2 only.**

### [menu_labels_f1.c](menu_labels_f1.c)

**File 1 only.**

### [menu_prompt_tables_f1.c](menu_prompt_tables_f1.c)

**File 1 only.**

### [option_label_tables_f2.c](option_label_tables_f2.c)

**File 2 only.**

### [ranking_label_tables_f2.c](ranking_label_tables_f2.c)

**File 2 only.**

### [room_archive_label_tables_f1.c](room_archive_label_tables_f1.c)

**File 1 only.**

### [room_archive_label_tables_f2.c](room_archive_label_tables_f2.c)

**File 2 only.**

### [scenario_label_tables_f2.c](scenario_label_tables_f2.c)

**File 2 only.**

### [sjis_to_jis.c](sjis_to_jis.c)

| Function | What it does |
|---|---|
| `Font_SjisToJis` | Font_SjisToJis: finds a Japanese letter's place in the font |

### [status_label_tables_f1.c](status_label_tables_f1.c)

**File 1 only.**

### [story_line_tables_f2.c](story_line_tables_f2.c)

**File 2 only.**

### [tagged_text.c](tagged_text.c)

| Function | What it does |
|---|---|
| `create_resource_message_lines` | Shows the lines of entry id of the message pack gMsgPack as on-screen messages, one under another from (80, 380), 28 pixels apart, at size 24; answers the ... |
| `get_item_use_rejection_text_unchecked` | Answers one of the two texts that say why an item cannot be used here (gItemUseRejectionTexts): 0 "no need to use it now", 1 "no more can be put in this room"; ... |
| `get_card_message_group` | Answers the group of message lines with this id for the memory card screens (save_screens.c) |
| `get_hdd_status_msg_group` | Answers the status message lines with this id, in the language the player chose |
| `draw_color_tagged_text` | Draws a line of tagged text at (x, y), following its colour tags; with max above 0 only its first max letters, one at a time |
| `draw_tagged_text_front` | As draw_color_tagged_text, but in front of everything (draw order -2) and without the shadow |
| `copy_angle_tag_contents` | When s starts with a tag ("&lt;C3>"), copies the name inside it (C3) to tag and answers where the text goes on after the ">"; NULL when s does not start with "&lt;" ... |
| `copy_font_char_run` | Copies text up to the next tag into out, whole letters at a time (one or two bytes), and answers where it stopped |
| `apply_color_tag_palette` | Reads a colour tag (C and a digit 0 to 7) and switches the font to that colour of gTagColours; other tags change nothing |
| `copy_three_digit_glyphs` | Writes n (0 to 999) as three full-width digits (two bytes each), with leading zeros |
| `draw_message_line_list` | Draws the lines of a message at (x, y), 20 pixels apart, at size 20: "%a" becomes the save's size SAVE_KB (1,024 in File 1, 1,152 in File 2) in colour 2, in ... |

### [tagged_text_f2.c](tagged_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_tagged_text_line` | draw_tagged_text_line: writes a line of text that can change colour part-way through |

### [text.c](text.c)

| Function | What it does |
|---|---|
| `decode_ff_xor_message_string` | Decodes an inverted text into dst (each byte XOR 0xFF), up to its end |
| `get_mode_and_difficulty_label` | Answers the label of game mode or difficulty n, in the player's language |
| `get_plain_yes_no_label_unchecked` | Answers yes/no label n, in the player's language; n is not checked |
| `get_default_character_name_unchecked` | Answers playable character n's name, in the player's language; n is not checked |
| `get_scenario_description_lines` | Answers the list of description lines of scenario file number file |
| `get_results_heading_group` | Answers heading group n of the results screen (a list of texts), in the player's language |
| `decode_event_list_text` | Answers the decoded name of entry item of file file in the event list (64 bytes an entry, 4 KiB a file); NULL when the list is not loaded |
| `decode_description_name` | Answers the decoded name of description number n from the description list file; NULL when that file is not loaded |
| `get_alternate_character_name` | Answers the other name of character n (a stand-in character's name), or NULL when n is out of range (90 names, 93 in File 2) |
| `get_interaction_prompt_string` | Answers the on-screen prompt for interaction id, in the player's language |
| `get_inventory_action_help_text_unchecked` | Answers the help text of item screen action n, in the player's language; n is not checked |
| `get_scenario_name` | Answers the name of scenario n, in the player's language |
| `get_inventory_menu_label` | Answers the label of item menu entry n, in the player's language |
| `get_language_text` | Answers text n of the player's language's table at 0x21EB00 |
| `func_001C17A0` | Answers text n of the player's language's table at 0x21EB80 |
| `func_001C1A40` | Answers scenario n's description lines (a list ending in NULL) in the player's language, from the table at 0x21EC00 |
| `func_001C1AA0` | Answers text n of the player's language's table at 0x21ED20 |
| `func_001C1EC0` | Answers text n of the player's language's table at 0x21F020 |
| `func_001C1EF0` | Answers text n of the player's language's table at 0x21F040 |
| `func_001C1F40` | Answers text n of the player's language's table at 0x21F080 |
| `func_001C1850` | Answers numbered entry n (of 93) of the player's language's table at 0x21ECE0; NULL for a number outside them |
| `func_001C18D0` | Answers the name for a character: kind's own name when number is 0, else the numbered entry listed under number - 1 in D_0035A080 (the text at D_00249550 when ... |

### [textwidth_f2.c](textwidth_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `measure_text_width` | measure_text_width: works out how wide a line of text will be on screen, so that menus can centre it or fit it in a box |

### [utf8_to_unicode.c](utf8_to_unicode.c)

| Function | What it does |
|---|---|
| `utf82unicode` | utf82unicode: reads the next letter from a text stored as UTF-8 |

Made by `tools/signs.py`.
