# Text

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **text**

**This folder:** Fonts and writing text on the screen.

## How it works

- Fonts and writing text on the screen.
- A font file is loaded into memory, and a draw list is set up over it; each letter becomes a small picture from the font.
- Lines waiting to be shown go in a queue of 32. Each line has a place, size, colour, how long it stays (in frames, 30 a second) and a priority number: a line is not added where a line with a smaller number overlaps it.
- Up to 8 functions can be called each frame to draw text.
- Japanese text is in Shift-JIS, where a letter takes one or two bytes.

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
| `set_up_font_over_vram` | Gets the second draw list (gFontDrawList, used for text drawn from ready-made letter pictures) ready over the font file at b, as font number a, with its ... |
| `set_font_square_size` | Sets the letter size (width, also used as the step to the next line) and the letter height to the same number size, in screen pixels, on the draw list text ... |
| `set_active_font_cursor_xy` | Sets where the next letter is drawn: x pixels from the left and y pixels down a 640-wide screen |
| `set_active_font_draw_order` | Sets the depth the next letters are drawn at (z): a larger number is drawn in front (each letter's shadow uses one less, so it sits behind its letter) |
| `set_active_font_no_shadow` | Sets whether the next letters are drawn without their black shadow (1 no shadow, 0 with it) |
| `set_active_font_render_flag` | Sets whether the text list writes its depth when it is drawn (unkA0, 1 yes): with it on, the drawing settings get render state 0x6C (RS_ZWRITE) on, so things ... |
| `set_active_font_palette_index` | Picks which of the font's colour lists (palettes, CLUTs: each one the 16 colours a letter's dots are painted with) the next letters use, by its number |
| `set_active_font_packed_rgba` | Sets the colour of the next letters |
| `append_gs_image_upload_dma_packet` | Writes, at p, an order for the graphics chip (GS) to copy a w by h picture from main memory (src) into its own video memory at (dx, dy) in the picture area ... |
| `append_font_blend_and_clamp_packet` | Writes the first order of a text list for the graphics chip: how see-through letters mix with what is behind them (the chip's setting 0x42, its blend) and a ... |
| `append_font_gs_state_packet` | Writes the same first order as append_font_blend_and_clamp_packet, then one more setting: the depth buffer (the graphics chip's record of how near each dot is) ... |
| `append_font_palette_uploads` | Adds the orders that send the font's colour lists (palettes, 16 colours each) to the graphics chip |
| `set_up_main_list_for_font` | Sets up the main text list for font `mode` loaded at `font`: two areas for the letter pictures sent each frame and the colour lists are placed after the file, ... |
| `set_up_picture_font_list` | Sets the second draw list up for font mode over the font file at font, with no letter-picture areas of its own (its pictures are already made), and returns the ... |
| `set_up_main_list_in_own_memory` | Gets the main text list ready to draw letters from font file `font` (font number mode, up to maxGlyphs letters, its pictures in video memory at tbp) |
| `load_eighth_font_into_own_block` | Loads font file 7 (the eighth of the font list, D_0021C4E0) into its own 2.5 MB block and sets the main draw list up over it, for up to 1,536 (0x600) letters |
| `load_font_and_start_text_list` | Loads font file `mode`, sets the main draw list up over it and starts the text |
| `register_unique_render_callback_up` | Adds a function to the jobs run each frame while drawing (at most 8; a "callback" is a function given to other code to run later) unless it is already there |
| `unregister_render_callback` | Takes a function off the jobs run each frame while drawing (see register_unique_render_callback_up) |
| `admit_text_priority_span` | Says whether a line of size pixels at y can be put up: no (0) when a line with a smaller priority number (a smaller number wins; the spoken lines use 1) ... |
| `is_message_new` | Says whether a line is new: 0 when a line with the same text is already shown at y, else 1 |
| `create_queued_text_record` | Puts up a line of text for timer frames (30 a second), at once (fade 0) or fading in |
| `create_text_message_unless_suppressed` | Shows a line of text with no fade, for timer frames (30 a second) |
| `create_priority1_text_message_alpha` | Shows text at x, y for timer frames (30 a second), priority 1, no fade, at brightness alpha (128, 0x80, is full) |
| `clear_timed_messages` | Takes away every line that is timed and has a priority, and with it every other line showing the same text (through deactivate_queued_messages_by_text) |
| `deactivate_queued_messages_by_text` | Takes away the lines showing text t |
| `clear_message_queue` | Clears every line of text from the screen's list of 32 |
| `start_message_queue` | Clears the 32 lines of text and adds draw_queued_messages to the jobs run each frame while drawing, so new lines show |
| `func_001B2C70` | Does nothing (left empty in the release) |
| `func_001B2C80` | Does nothing (left empty in the release) |
| `select_font6_reset_text_workspace` | Loads font 6 (load_font_and_start_text_list), then clears the lines of text and starts their drawing |
| `clear_text_queue_and_unregister` | Clears the lines of text and takes their drawing off the jobs run each frame |
| `suppress_overlapping_text` | Hides the lines of text covered by a line of higher priority (a smaller number), so two messages never sit on top of each other |
| `draw_queued_messages` | Each frame, while the font is ready and messages are not switched off (D_48C024 0), first hides lines covered by a line of higher priority ... |
| `advance_queued_text_lifetimes` | Once a frame (30 a second): counts down each line's timer, fades lines in and out, and removes finished ones |
| `read_tag` | Reads a tag (a short command written inside the text, such as "&lt;c 3>" for colour 3) that starts with `c` into tag; s is the text after `c`. ... |
| `measure_first_line_half_width` | Gives the width of a text's first line, counted in half-width letters (a Japanese character counts 2; tags count nothing) |
| `draw_tagged_text_runs` | Draws one queued line of text at (x, y), in letters size pixels high; a new-line mark starts a new line at x |
| `remap_byte_to_extended_pair` | Gives the font's number for a one-byte letter (plain letters, digits and signs) in fonts that are not Shift JIS (the Japanese text code) |
| `remap_single_byte_font_code` | Gives the font's number for a one-byte letter: for Shift JIS fonts (encoding 0) Sony's ASCII-to-Shift-JIS table, else remap_byte_to_extended_pair |
| `JisCell` | Gives the place of a character in its row of the JIS character table (JIS: Japan's standard table of characters, 94 rows of 94): the second byte of its code, ... |
| `map_char_pair_to_glyph_index` | Gives a character's letter-picture number in the font: row x 94 + place of its JIS code |
| `expand_glyph_pixels_for_frame` | Gives the dots of letter picture glyph, ready to send to the graphics chip |
| `expand_glyph_2bit_to_4bit` | Unpacks letter picture g from 2 bits a dot (4 shades) to 4 bits a dot (the 16-colour format the graphics chip draws) at dst, turned a quarter when the list's ... |
| `append_font_texture_glyph_packet` | Writes the orders for one letter: send its picture to the graphics chip and draw it as a flat picture (a sprite) at the list's place, half width when half is ... |
| `draw_text_at_cursor` | Adds a text's letters to the main list at the list's place, each with a black shadow unless the list's noShadow is set, the session mode is 3 (no code we know ... |
| `expand_glyph_pictures` | Unpacks the letter pictures of text s, one after another, into the area at p, and returns its new end |
| `draw_text_immediately` | Draws text s at the main list's place without a shadow, as its own set of orders sent to the graphics chip at once ("send-now" mode, used for text drawn ... |
| `lookup_font_codepoint` | Gives the letter picture for a Unicode character (Unicode: the world-wide numbering of characters) |
| `is_glyph_in_range` | Says whether a letter picture number is below the font's picture count: 1 yes, 0 no |
| `classify_font_char_span` | Gives how many bytes the character at s takes (0 at the end of the text), plus 16 (0x10) when it is drawn full width (two half-width places) |
| `func_001B5ED0` | Always answers 1 (the lobby code tests it) |
| `func_001B5EE0` | Does nothing (left empty in the release) |
| `Font_SetSlotColours` | Does nothing |
| `Font_SetHalfType` | Does nothing |
| `Font_DoNothing` | Does nothing |
| `Font_EndText` | Does nothing |
| `func_001B5F30` | Does nothing (left empty in the release) |
| `set_font_glyph_sizes` | Sets the letter width and the letter height separately, in screen pixels, on the draw list text goes to now |
| `set_active_font_cursor_xy_second_entry` | Sets where the next letter is drawn (x, y in screen pixels): the same as set_active_font_cursor_xy, a second copy at another place in the program ("second ... |
| `set_active_font_draw_order_second_entry` | Sets the depth of the next letters (a larger number in front): the same as set_active_font_draw_order, a second copy at another place in the program ("second ... |
| `set_second_font_clut` | Picks the colour list (CLUT, the palette: 16 colours a letter's dots are painted with) of the next letters on the list text goes to now: the same as ... |
| `set_second_font_color` | Sets the colour of the next letters on the list text goes to now: the same as set_active_font_packed_rgba |
| `draw_text_no_shadow` | Draws text s at the main list's place without a shadow |
| `draw_formatted_default_font_text` | Draws a text built from a pattern and values (for example "%d" in the pattern becomes a number) with draw_text_no_shadow |
| `begin_immediate_text_list` | Puts the main list into send-now mode (each text is sent to the graphics chip at once): it starts again from its first area with all of its order space free |
| `end_font_packet_segment` | Ends the set of orders at p with an end mark, adds the set (from n to here) to the queue of transfers to vector unit 1 (VU1, the chip that passes drawing ... |
| `draw_expanded_glyphs_with_shadow` | Draws text s from letter pictures already unpacked one after another in buf: each letter twice, first as a black shadow 2 pixels right and 2 down, one depth ... |
| `draw_debug_text` | Prints a text at the debug text cursor, one 8 by 8 pixel letter at a time, moving to a new line at the screen's right edge (640 pixels) and stopping below its ... |
| `append_atlas_glyph_sprite` | Writes the order for one letter of the 8 by 8 debug letter sheet (16 letters per row) as a flat picture at screen pixels (x, y), w by h: its colour, then its ... |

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
| `create_resource_message_lines` | Shows the lines of entry id of the message pack gMsgPack (a file of numbered entries, each a list of text lines) as on-screen messages, one under another from ... |
| `get_item_use_rejection_text_unchecked` | Answers one of the two texts that say why an item cannot be used here (gItemUseRejectionTexts): 0 "no need to use it now", 1 "no more can be put in this room". ... |
| `get_card_message_group` | Answers the group of message lines with this id for the memory card screens (save_screens.c): the lines they show while loading, saving or asking a question |
| `get_hdd_status_msg_group` | Answers the hard disk status message lines with this id ("finished", "no hard disk drive connected", "not formatted", "not enough free space" and more), in the ... |
| `draw_color_tagged_text` | Draws a line of tagged text at (x, y), following its colour tags; with max above 0 only its first max letters, one at a time |
| `draw_tagged_text_front` | As draw_color_tagged_text, but at draw order -2 (the main text list's starting depth) and without the shadow |
| `copy_angle_tag_contents` | When s starts with a tag ("&lt;C3>"), copies the name inside it (C3) to tag and answers where the text goes on after the ">". It answers nothing (NULL, no place) ... |
| `copy_font_char_run` | Copies text up to the next tag into out, whole letters at a time (one to three bytes each, as classify_font_char_span counts them), and answers where it stopped |
| `apply_color_tag_palette` | Reads a colour tag (C and a digit 0 to 7) and switches the font to that colour of the tag colour list (gTagColours, 8 colours), at full brightness; other tags ... |
| `copy_three_digit_glyphs` | Writes n (0 to 999) as three full-width digits (two bytes each), with leading zeros |
| `draw_message_line_list` | Draws the lines of a message at (x, y), 20 pixels apart, at size 20: "%a" becomes the save's size (SAVE_KB, in KB: 1,024 in File 1, 1,152 in File 2) in colour ... |

### [tagged_text_f2.c](tagged_text_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `draw_tagged_text_line` | draw_tagged_text_line: writes a line of text that can change colour part-way through |

### [text.c](text.c)

| Function | What it does |
|---|---|
| `decode_ff_xor_message_string` | Decodes a hidden text into dst, up to its end |
| `get_mode_and_difficulty_label` | Answers label n of the title menu (SINGLE PLAY, NETWORK PLAY, COLLECTION, CHARALOG, OPTION, HDD INSTALL, then "scenario"; the list D_00217870), which the ... |
| `get_plain_yes_no_label_unchecked` | Answers the yes (0) or no (1) label, in the player's language |
| `get_default_character_name_unchecked` | Answers playable character n's name in Japanese letters, in the player's language: 0 Kevin, 1 Mark, 2 Jim, 3 George, 4 David, 5 Alyssa, 6 Yoko, 7 Cindy |
| `get_scenario_description_lines` | Answers the list of description lines of scenario number file (the story text, such as how the outbreak began in the bar) |
| `get_results_heading_group` | Answers group n of the results screen's headings (a list of texts: CHARACTER, DIFFICULTY, the scenario's completion rate, PLAY TIME, survivors, SP ITEM, NO ... |
| `decode_event_list_text` | Answers the decoded name of entry number item in part number file of the event list (64 bytes an entry, 4 KB a part) |
| `decode_description_name` | Answers the decoded name of description number n from the description list file (264 bytes, 0x108, a description; the name starts 4 bytes in) |
| `get_alternate_character_name` | Answers the name of computer character n in capital letters (MAC, RODRIGEZ, CONRAD, HUNK and the others the player meets or unlocks), or nothing (NULL, no ... |
| `get_interaction_prompt_string` | Answers on-screen prompt number id, in the player's language: the prompts shown when the player acts on something in the room ("hide in the locker?", "hide ... |
| `get_inventory_action_help_text_unchecked` | Answers the help text of item screen action n (0 equip, 1 use, 2 reload, 3 combine, 4 check, 5 give, then the others), in the player's language |
| `get_scenario_name` | Answers playable character n's name in capital letters (KEVIN, MARK, JIM, GEORGE, DAVID, ALYSSA, YOKO, CINDY), in the player's language |
| `get_inventory_menu_label` | Answers the label of item menu button n, in the player's language: 0 equip, 1 use, 2 reload, 3 combine, 4 check, 5 give, 6 put down, 7 swap |
| `get_language_text` | Answers item-use refusal text n in the player's language (0 "no need to use it now", 1 "no more can be put in this room"; the list D_0021EB00) |
| `func_001C17A0` | Answers the word "ON" (0) or "OFF" (1) in the player's language (the list D_0021EB80) |
| `func_001C1A40` | Answers scenario n's description lines (the story text; the list ends with an empty place, NULL) in the player's language, from the list D_0021EC00 |
| `func_001C1AA0` | Answers condition word n in the player's language: FINE, CAUTION, DANGER, POISON, BLEED, then the clear words (such as NO WEAPON CLEAR) (the list D_0021ED20) |
| `func_001C1EC0` | Answers scenario n's short name in the player's language (a two-character Japanese word for each scenario; the list D_0021F020) |
| `func_001C1EF0` | Answers scenario n's name in the player's language ("training ground", "wild things", "underbelly", "flashback", "desperate times", "end of the road" and the ... |
| `func_001C1F40` | Answers phrase n of the play record in the player's language (such as "used ...", "cured poison with ...", "stopped bleeding with ...", "lent a shoulder to ... |
| `func_001C1850` | Answers computer character n's name in Japanese letters (McDowell, Rodriguez, Conrad, Hunk and the others, 93 in all; the list D_0021ECE0) in the player's ... |
| `func_001C18D0` | Answers the name to show for a character: when number is 0, playable character kind's own name; else number - 1 is looked up in the unlock list (D_0035A080: ... |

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
