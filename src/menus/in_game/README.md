# In game

**You are in:** [start](../../README.md) > [src](../..) > [menus](..) > **in game**

**This folder:** The map screen's code and File 2's code entry, from GAME.BIN, not yet sorted by screen.

## How it works

- Menus that open during play, from GAME.BIN, not yet sorted by screen: the map screen's code, the dial lock (three digits) and the code lock (four places) in File 2.
- Each lock menu fills in its digits every frame it is open.
- These will move to their own folders once their screens are clear.

Built into GAME.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [game_const_tables_f1.c](game_const_tables_f1.c)

**File 1 only.**

### [game_const_tables_f2.c](game_const_tables_f2.c)

**File 2 only.**

### [game_extra_tables_f1.c](game_extra_tables_f1.c)

**File 1 only.**

### [game_extra_tables_f2.c](game_extra_tables_f2.c)

**File 2 only.**

### [game_ptr_tables_f1.c](game_ptr_tables_f1.c)

**File 1 only.**

### [game_ptr_tables_f2.c](game_ptr_tables_f2.c)

**File 2 only.**

### [game_table_data_f1.c](game_table_data_f1.c)

**File 1 only.**

### [game_table_data_f2.c](game_table_data_f2.c)

**File 2 only.**

### [glyph_menus_f2.c](glyph_menus_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `update_three_digit_menu_glyphs` | Fills in the three digits of the dial menu (a lock the player turns to a three-digit number), each frame it is open; the dial lock's own code ... |
| `update_code_menu_glyphs` | Fills in the four places of the code lock menu, each frame it is open; the code lock's own code (Job_RunSignLock, not named yet) calls it |

### [hud_param_tables_f1.c](hud_param_tables_f1.c)

**File 1 only.**

### [hud_param_tables_f2.c](hud_param_tables_f2.c)

**File 2 only.**

### [item_name_tables_f1.c](item_name_tables_f1.c)

**File 1 only.**

### [item_name_tables_f2.c](item_name_tables_f2.c)

**File 2 only.**

### [message_demo_streams.c](message_demo_streams.c)

| Function | What it does |
|---|---|
| `prepare_message_demo_stream` | prepare_message_demo_stream: gets the voice of the message on screen ready to play |
| `find_demo_stream_name` | Looks up the sound file for a message's key in the scenario being played |
| `select_demo_streams_for_messages` | select_demo_streams_for_messages: lines up the voices for a whole list of messages |
| `Msg_FindDemoStreamIndex` | Which demo stream of this scenario belongs to a message key (its first five letters count): its place in the list, or -1 when there is none |

### [npc_item_tables_f1.c](npc_item_tables_f1.c)

**File 1 only.**

### [npc_item_tables_f2.c](npc_item_tables_f2.c)

**File 2 only.**

### [sprite_tables.c](sprite_tables.c)

Made by `tools/signs.py`.
