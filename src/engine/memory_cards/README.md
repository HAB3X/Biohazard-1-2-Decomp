# Memory cards

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **memory cards**

**This folder:** Saving to and loading from memory cards.

## How it works

- Saving to and loading from the PS2 memory card: the game records, the options and a suspended game (a game in progress, saved to carry on later).
- The work runs as jobs, one step a frame, so the screen keeps moving while the card is busy: check the card, find the save's folder, read, create, write or delete its files.
- A save holds the game records (16,948 bytes), the options (16 bytes), a suspended game (28,672 bytes) and, in File 1, the online update patch (32 KB).
- Before writing, the game scrambles the save so it cannot be read or changed by hand: a heading with the mark 0x6756, a key and a check sum of the plain contents.
- It also writes icon.sys, the file the PS2's own card screen reads for the save's title and icon.
- The card library itself is in libraries/sony/libmc.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [card_jobs.c](card_jobs.c)

| Function | What it does |
|---|---|
| `mc_sync` | 0 when the last memory card command has finished, -1 while it runs |
| `mc_check_card` | Is there a card in the port? Returns -1 while checking, else the card state: 0 none, 1 there, 2 just put in, 3 not formatted (then it counts the card as empty, ... |
| `mc_check_file` | Looks for the save's file: 0 found, 1 not there, 3 no save directory, 2 error |
| `mc_read_file` | Reads the save's file into mc->buf: 0 done, 1 error |
| `mc_mkdir` | Makes the save directory (an existing one is fine), then sets its access rights when the save's layout asks for it (McJob.setAttributes) |
| `mc_create_file` | Creates the file mc->path: 0 done, 1 failed, -1 while busy |
| `mc_write_file` | Writes mc->size bytes from mc->buf into the file mc->path |
| `mc_delete_file` | Deletes the file mc->path |
| `mc_format` | Formats the card: 0 done, 1 failed, -1 while busy |
| `mc_unformat` | Unformats the card (wipes it back to blank) |
| `mc_delete_dir` | Deletes the save's folder: first its files one at a time (when deleteFiles is set), then the folder itself |
| `mc_get_dir` | Lists the folder mc->path into mc->buf (up to 256 entries; the count goes in mc->count) |
| `McActInit` | Prepares the memory card work for the given save layout (which save's folder and files to use), with no job running |
| `McActMain` | Runs one step of the current memory card job |
| `McActStopSet` | Ends the current memory card job (the result is not used) and clears the "writing" mark |
| `mc_act_stop` | Job 0: no job |
| `mc_act_return` | Ends the memory card job once its result is set (a result of -1: still running) |
| `McActCheckSet` | Starts job 1 (check the card in port 0) |
| `mc_act_check` | Job 1: checks the card in each port in turn, one port per finished check, so the game always knows whether a card is there |
| `McActLoadSet` | Starts job 2: load the save from the card in port into buf |
| `mc_act_load` | Job 2: loads the save |
| `McActSave0Set` | Starts job 3: check for the save and read it into buf |
| `mc_act_read_or_check_room` | Job 3 in File 2: reads the save when there is one (with flags 0 it only checks it is there); when there is none, it checks the card has room to make one |
| `mc_act_save0` | Job 3 in File 1: reads the save when there is one (with flags 0 it only checks it is there); when there is none, it answers whether the card has room to make ... |
| `McActSaveSet` | Starts job 4, which writes each used file of the save layout to the card (mc_act_save) |
| `mc_act_save` | Job 4: writes the save |
| `McActFormatSet` | Starts job 5: format the card in port |
| `mc_act_format` | Job 5: formats the card |
| `mc_act_unformat` | Job 6: unformats the card |
| `mc_act_delete` | Job 7: deletes a save: checks the card, finds the save's file and deletes its folder |
| `mc_act_remove` | Job 8: deletes the save's folder |
| `McActListSet` | Starts job 9: list the directory dir of the card in port into buf |
| `mc_act_list` | Job 9: lists a folder once the card is there |
| `McActResult` | Returns the result code of the current memory card job (-1 while it runs) |
| `McActConChk` | The state of the card in a port: 0 none, 1 ok, 2 just put in, 3 unformatted |
| `McActNewClr` | Forgets which ports had a card put in |
| `McActNewChk` | Answers non-zero when a card was put into port since McActNewClr, else 0 |
| `compute_card_clusters_needed` | Works out how much card room the save needs and keeps it in the layout |
| `fill_card_icon_sys` | Fills in the save's icon file (icon.sys: what the PS2's own card screen shows for the save): its title, the icon models' file names, and the icon's background ... |
| `close_card_sockets` | Closes the game's link to each memory card port (a "socket" in Sony's card library, sceMc2) and shuts the library down |

### [card_sockets_f1.c](card_sockets_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `MemcardInit` | MemcardInit: gets the memory card slots ready when the game starts |

### [card_sockets_f2.c](card_sockets_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `MemcardInit` | MemcardInit: gets the memory card slots ready when the game starts |

### [save_data.c](save_data.c)

| Function | What it does |
|---|---|
| `BcdToDec` | Turns a number the console's clock gives in BCD (each half of the byte is one decimal digit: 0x59 is 59) into a plain number |
| `pack_card_timestamp` | Writes when the save is made into its heading: the console's clock (or, when the clock cannot be read, the time the card was opened), turned to local time: ... |
| `fill_save_header` | Copies the options (16 bytes) and the autosave switch into the save's heading; the suspended game marker is cleared until write_suspended_game_to_save sets it |
| `reset_save_image` | Clears the first 64 KB (65,536 bytes) of the save's sections and copies the game records (16,948 bytes) to their start |
| `write_suspended_game_to_save` | Copies the suspended game (28,672 bytes), the start-up details that go with it (48 bytes) and whether there is one into the save |
| `write_update_patch_to_save` | Copies the update patch (32 KB) and its heading (64 bytes) into the save |
| `build_save_image` | Builds the whole save in buf1: the time it was saved, the options, the game records, the suspended game and the update patch, then scrambles it with its check ... |
| `read_options_from_save` | Puts the saved options back and applies them, with the autosave switch and whether the save has a suspended game |
| `read_game_records_from_save` | Puts the saved game records (16,948 bytes) back |
| `read_suspended_game_from_save` | Puts the saved suspended game and its start-up details back, and marks whether one was loaded |
| `read_update_patch_from_save` | Puts the saved update patch and its heading back |
| `unscramble_and_read_save_image` | Reads a save loaded into buf2: unscrambles it and checks its check sum, then puts each section back (options, game records, suspended game, update patch) |
| `clear_suspended_game_from_menus` | Throws the suspended game away when the save screen was opened from the start-up card check or the title menus (modes 0 and 1); from the other screens (modes 2 ... |
| `scramble_save_image` | Scrambles the save so it cannot be read or changed by hand: writes the heading (the mark 0x6756, the key, the check sum of the plain contents), then changes ... |
| `unscramble_save_image` | Undoes scramble_save_image and checks the result |

### [save_screens.c](save_screens.c)

| Function | What it does |
|---|---|
| `Card_SetUpScreenF2` | Opens a memory card screen (File 2's form of Card_SetUpScreen): clears the card screens' work (in the options' work memory: 0x1C0000 bytes in during a game, ... |
| `Card_SetUpScreen` | Opens a memory card screen (File 1): clears the card screens' work (in a part of the work memory that depends on whether a game is running), splits it into its ... |
| `SaveScreen_Overwrite` | File 2's screen 7: saves a scenario's play over what is on the card |
| `SaveScreen_LoadTakeOver` | File 2's screen 6: continues a scenario saved on the card |
| `SaveScreen_RunF2` | File 2's save screen runner, once a frame while a card screen is up: on the first frame it picks the screen for the work's mode and kind (see ... |
| `SaveScreen_Run` | File 1's memory card screens, once a frame |
| `SaveScreen_CheckMemoryCard` | The memory card check when the game starts (screen 1): it looks at the card in slot 1 and, when a save is there, loads it ("loaded" shows for 60 frames, 2 ... |
| `SaveScreen_Loading` | Screen 3 (both games), loading: checks the card, asks before loading, loads the save and takes it into the game (restore_loaded_save) |
| `SaveScreen_LoadAndRewrite` | File 1's screen 7: runs when you answer the select screen's suspended game question |
| `SaveScreen_LoadFromSelect` | File 1's screen 6: the select screen's load |
| `decide_button_pressed` | Answers 1 when the decide button (0x20, O) is pressed this frame, else 0 |
| `SaveScreen_SavingF2` | File 2's screen 2, saving (case 2 of SaveScreen_RunF2; File 1's is SaveScreen_Saving) |
| `SaveScreen_LoadFlags` | File 2's screen 11: carries File 1's COLLECTION data into File 2 |
| `SaveScreen_Rewrite` | File 2's screen 10: carries File 2's COLLECTION data into File 1's save |
| `draw_card_screen_message` | Draws the card screen's current message, line by line (File 2's form of draw_card_message) |
| `draw_save_summary_panel` | Draws the summary of the scenario save the card holds, below the question about it |
| `SaveScreen_AskQuitUnsaved` | File 1's screen 8: asks whether to leave without saving ("end the game without saving?" during a game) |
| `SaveScreen_AskQuitUnloaded` | File 1's screen 9: asks whether to leave without loading |
| `draw_card_message` | Draws the card screen's current message, line by line |
| `draw_yes_no_choice` | Draws the yes/no choice, the chosen one in red |
| `load_network_card_icon_asset` | Reads the save pack (gSaveIconPackName: the save's icon and file parts) from the disc into buf, waiting until it is all read, and takes the save's files from ... |
| `read_card_icon_asset` | Loads the file named name (a save pack, MCICON.BIN or its File 2 forms) from the disc into buf, waiting until it is all read (status 3, "read finished"), then ... |

### [save_screens_saving.c](save_screens_saving.c)

| Function | What it does |
|---|---|
| `SaveScreen_CheckedSave` | File 2's saving screen (screen 5; its runner is SaveScreen_RunF2): checks the memory card, asks before making a new save or formatting the card, then writes ... |
| `SaveScreen_Saving` | SaveScreen_Saving: the "save your game" screen, one frame at a time |
| `SaveScreen_EnableAutoSave` | File 1's screen 5: the save the game makes when the player turns the automatic save on |
| `SaveScreen_AutomaticSave` | File 1's screen 4: the automatic save, made without asking when it is on |

Made by `tools/signs.py`.
