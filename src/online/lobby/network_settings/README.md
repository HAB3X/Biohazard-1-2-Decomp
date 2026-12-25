# Network settings

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **network settings**

**This folder:** Setting up the network connection.

## How it works

- Setting up the network connection, and the network front end that leads to the lobby.
- The front end runs in numbered modes, one task each, one frame at a time; when a task finishes, the next mode starts. Mode 0x27 is "done".
- Leaving fades out over 20 frames (two thirds of a second) and stops the small background movie.
- Some marks come from a saved byte of the network settings file, 3,198 bytes in.

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [help_layout_tables_f1.c](help_layout_tables_f1.c)

**File 1 only.**

### [help_layout_tables_f2.c](help_layout_tables_f2.c)

**File 2 only.**

### [help_page_tables_f1.c](help_page_tables_f1.c)

**File 1 only.**

### [help_page_tables_f2.c](help_page_tables_f2.c)

**File 2 only.**

### [isp_label_tables_f1.c](isp_label_tables_f1.c)

**File 1 only.**

### [isp_label_tables_f2.c](isp_label_tables_f2.c)

**File 2 only.**

### [net_err_label_tables_f1.c](net_err_label_tables_f1.c)

**File 1 only.**

### [net_err_label_tables_f2.c](net_err_label_tables_f2.c)

**File 2 only.**

### [net_name_display.c](net_name_display.c)

| Function | What it does |
|---|---|
| `Net_disp_net_name` | Draws text number kind of the network settings screens, at the place, size and colour the kind's row of the screens' text layout table gives (an x of -1 ... |

### [network_front_end.c](network_front_end.c)

| Function | What it does |
|---|---|
| `func_00596D80` | Answers 1 at once: the task of the network front end's modes that do nothing (9 to 0x19 and the other unused numbers), so such a mode ends the moment it starts |
| `ms_network_sub` | Runs one frame of the network front end: the task of the current mode, then, when that task has finished, the next mode from its result (1 is "yes" or "done", ... |
| `connect_to_network` | Brings the network up: shows the "connecting" window with its progress bar, then tries until the connection is up or has failed |
| `set_network_start_flags` | Sets three marks of the network screens from a saved byte of the settings file (3,198 bytes in, the "network brought up once" byte) and returns that byte |
| `open_portal_page` | Opens the portal's top page in the built-in web browser and runs the browser until the player leaves it |
| `go_to_lobby` | Goes on to the lobby: waits the frames its caller set (the front end's sub-step counter), releases the network screens' pictures and starts the lobby, then ... |
| `func_00598800` | Answers 1 at once: the task of mode 0x27, "done" (ms_network_sub then tells its caller a game starts) |
| `disconnect_from_network` | Leaves the network screens and disconnects: fades out (20 frames, two thirds of a second), stops the small movie (10 frames, a third of a second, more), then ... |
| `leave_net_menus` | Leaves the network screens without disconnecting: fades out (20 frames, two thirds of a second), stops the small movie and ends the fade 10 frames (a third of ... |
| `init_card_work` | Gets the memory card jobs ready (McActInit) |
| `start_card_save` | Despite its name, starts checking that the save is on the memory card in slot 1 (card job 3; with its last value 0 it reads nothing into data) |
| `run_card_job` | Runs the memory card job for a frame and returns its result (-1 while it runs) |
| `start_card_load` | Starts loading the save from the memory card in slot 1 into data |
| `save_net_settings` | Copies the network settings file (7,148 bytes) to dst, puts its option bytes right (check_sum_set_cn_file) and starts saving it to the card in slot 1 |
| `start_card_check` | Starts checking the memory card (is there one, is it formatted) |
| `step_card_check` | Runs the memory card job for a frame and returns the check's result for slot 1 |
| `start_card_format` | Starts formatting the memory card in slot 1 (preparing it for saves) |
| `measure_save_size` | Works out how much room on the memory card the save needs |
| `open_lobby_afs` | Opens the lobby's archive, lobby.afs (one file on the disc holding many) |
| `run_front_end_task` | The network front end's task: its set-up on the first frame, then one frame of the screens each frame |
| `init_front_end_task` | Sets the network front end up: an options mark (set_session_byte_3243CD; what reads it is not known yet), what to do when the task ends (clear the lobby's ... |
| `run_front_end_frame` | Runs a frame of the network front end: reads the USB keyboard and runs the screens |
| `dispatch_net_frontend_reentry` | The task for coming back to the network front end after a game: its set-up, then the lobby's frames |
| `init_net_frontend_reentry` | Sets up coming back to the lobby after a game: loads the fonts and the lobby archive, leaves the game's session, closes its connection, then starts the lobby |
| `load_net_pictures` | Loads the eight pictures of the network screens from one packed file: six into first and two into second, reusing any already loaded |
| `clr_set_work` | Releases the network screens' pictures (keys 0x4000 on: 8 in File 1, 9 in File 2) and the one at key 0x4100, then packs the free memory together |
| `start_game_from_lobby` | Starts the game from the lobby: copies the room's scenario and settings into gBootInfo, the record the game is started from, releases the lobby's pictures and ... |
| `start_frontend_movie` | Starts the small movie behind the menus, unless it is on already |
| `restart_frontend_movie` | Starts the small movie behind the menus again, with its frame count from 1 |
| `stop_frontend_movie` | Stops the small movie behind the menus, if it is on |
| `pause_frontend_movie` | Stops the small movie but leaves it marked as on, so run_front_end_frame starts it again; with none on, it clears its frame count |

### [network_save_dialog.c](network_save_dialog.c)

| Function | What it does |
|---|---|
| `Value` | Answers its argument unchanged |
| `Sprites_DrawShifted` | Draws count of the dialog's pictures, each moved down by dy dots, and each showing one dot less of the right edge of its image |
| `NetFile_Create` | Makes the network settings file on the memory card in slot 1, one step a frame: starts the save, checks the card, and by the card job's answer writes the ... |
| `func_00591C00` | Always answers 1, a stand-in the game keeps: NetFile_SaveToCard calls it (passing 0) when the card check found the card ready, just before the save starts, and ... |
| `func_00591C10` | Does nothing: an empty function NetFile_SaveToCard still calls right after func_00591C00, just before the save starts |
| `func_00591C20` | Does nothing: an empty function NetFile_SaveToCard still calls each time the player says yes to trying the save again after a card error, just before the save ... |
| `NetFile_Load` | Loads the network settings file from the memory card in slot 1, a step a frame |
| `func_00593730` | Always answers 1, a stand-in the game keeps |
| `SaveNetFile` | Saves the network settings to the memory card in slot 1, as Monster Hunter's SaveNetFile does: makes the save, writes the settings and shows "done". On a card ... |
| `NetFile_SaveToCard` | Saves the network settings to a memory card the player picks, a step a frame |
| `run_card_screen` | Runs the main program's memory card check and save screens for the network settings: 0 while they run, 1 when they ended well, -1 when the card reported an ... |
| `dialog_open_set` | Opens a message box on the save screen with message, and notes step as the step to go on to once it is shut |
| `dialog_close_set` | Shuts the save screen's message box, then goes on to step: it sends the save's steps to their box-closing helper (step 110), which waits 3 frames |
| `mc_bs_chg` | Turns a save screen message number into the web browser's error number for it, so the browser's save (SaveNetFileBr) shows its own box for the same news; 0 for ... |

### [network_screens.c](network_screens.c)

| Function | What it does |
|---|---|
| `close_net_screens_when_ready` | Once the network screens are set up, stops drawing all their parts and returns 1; returns 2 before that |
| `Net_ReadyFlagGet` | 1 once the screens are ready, 2 before that |
| `NetMenu_ChooseConnection` | File 1's first network menu, once a frame: four items, BROADBAND, DIAL-UP, a third connection item (closed until the network has been brought up once) and the ... |
| `NetMenu_Run` | The network menu (both games), once a frame: three items: 0 connect to the Multi-Matching BB server (Capcom's online service) and play online; 1 the second ... |
| `NetMenu_EraseLogin` | Asks whether to erase the Multi-Matching BB login id and password kept in the NET file, the cursor on No |
| `run_join_yes_no` | The terms screen before going online with broadband: it shows the notice ("the network connection starts with broadband"), names the two sets of terms ... |
| `run_network_start_steps` | Gets the network ready before its screens |
| `ms_net_patch_set_init` | Gets the update steps (ms_net_patch_set) ready: clears their step and sub-step and marks the network screens as ready |
| `ms_net_patch_set` | File 2's game update check at the network start, one step a frame (Monster Hunter's ms_net_patch_set) |
| `is_fade_step_done` | Always 1: end_net_fade asks it every frame while a fade runs, so the fade always counts as done |
| `play_cursor_sound` | Plays the sound of a moved cursor |
| `play_confirm_sound` | Plays the sound of confirm |
| `read_pad_presses` | read_pad_presses: every button pressed this frame, with the repeats of held ones (pad: controller) |
| `LoginPad_Held` | LoginPad_Held: the buttons pressed this frame on controller 1 (both of its pressed words), or 0 for another controller (Pad: controller) |
| `net_shot_ok_ck` | net_shot_ok_ck: whether confirm (circle) was pressed this frame; plays the confirm sound when it was (ck: check) |
| `net_shot_ng_ck` | Whether cancel (cross) was pressed this frame; plays the cancel sound when it was |
| `is_confirm_pressed` | Whether confirm was pressed, with its sound |
| `is_cancel_pressed` | Whether cancel was pressed, with its sound |
| `cursor_index_step` | The cursor after this frame's presses: up moves it back one and down on one, from 0 to max |
| `net_yesno_operation_move` | Moves the cursor of a yes or no list with up and down |
| `Net_work_move` | Does nothing: the network front end (ms_network_sub, File 2's NetFront_RunModes) calls it every frame to "move the screens' pictures", but in this game the ... |
| `Net_trans_set` | The network screens' draw step for one frame |
| `Net_fade_check` | Whether the full-screen fade is still going on (not 0 while it runs) |
| `Net_fade_kill` | Ends any full-screen fade at once and clears the screens' note of it |
| `Net_fade_execute` | Starts a full-screen fade of one of two colours (a table of two packed colours), picked by id: `in` 1 fades towards the colour and 0 away from it, over half of ... |
| `Net_ReturnToFrontEnd` | Goes back to the title menu's front end: releases the scene, loads font 6 (the menus' letters) and starts its list of texts to draw, then go_to_front_end |
| `Net_all_reset` | Draws no part of the network screens any more |
| `reset_net_screens` | Clears everything the network screens draw with (Net_all_reset) |
| `Net_work_init_all` | Does nothing: many steps of the network screens call it to reset the screens' work, but in this game it is empty |
| `Net_setBGcolor` | Does nothing: the network screens call it to set the background colour (for example black, 0, as their pages open), but in this game it is empty, so the colour ... |
| `Net_McWorkInit` | Gets the memory card jobs ready (McActInit with 1, the save layout the network settings use) |
| `func_0058D760` | Does nothing: an empty function File 1's network settings file screen (NetFile_RunScreen) still calls |
| `Net_demo_camera_set` | Does nothing: close_net_screens_when_ready still calls it |
| `Ncm_spr_kill_all` | Draws nothing more |
| `Ncm_spr_kill_all_ex_BG` | Draws nothing but the background |
| `Ncm_spr_kill` | Stops drawing the parts in flag (each part of the screens is one on/off switch in the parts word) |
| `Ncm_spr_kill2` | Stops drawing the parts in mask at once, with no closing animation (Ncm_spr_kill plays the windows' one) |
| `Ncm_spr_BG_set` | Does nothing: by its name it shows the screens' background, but in this game it is empty (the network screens still call it as their pages open) |
| `Ncm_spr_TITLE_set` | Draws the title |
| `Ncm_spr_set_diarog_b` | Draws the large dialog |
| `Ncm_spr_set_diarog_m` | Draws the middle dialog |
| `Ncm_spr_set_diarog_s` | Draws the small dialog |
| `Ncm_spr_MESS_SET` | Draws the messages |
| `Ncm_spr_MENU_SET` | Opens the first menu's window from the start of its opening animation (parts 0x80, 0x100 and 0x200) |
| `open_first_window` | Draws part 0x200, the first window, from the start of its opening animation |
| `Ncm_spr_D_MENU_set` | Opens the second menu's window (the one the yes/no questions use) from the start of its opening animation (parts 0x80000, 0x100000 and 0x200000), keeping b and ... |
| `Ncm_spr_CON_AN_set` | Draws the connecting window from its start |
| `Ncm_spr_PRG_BAR_set` | Shows the progress bar |
| `Ncm_spr_DNAS_set` | Shows the DNAS disc check's screen, with its animations restarted |
| `Ncm_spr_DNAS_ERR_set` | Shows the DNAS disc check's error |
| `Ncm_spr_SVAE_GAME_set` | Shows the screen's save-game part (Capcom spells it SVAE) |
| `set_unused_net_part` | Sets a part bit (0x20) that the draw routine never tests, so it shows nothing |
| `Ncm_mssage_disp_req` | Has message id drawn this frame, as kind 0 (a help page): messages 31 and 41 to 56 go to the first list (drawn under the windows), the others up to 152 (File ... |
| `Ncm_err_mssage_disp_req` | Has error message id, 1 to 13, drawn this frame: kind 3 (short help) in the second list, over the windows |
| `Ncm_menu_disp_req` | Ncm_menu_disp_req: has item id drawn this frame as kind 1 (menu lines): 0 to 2 go to the first list, 3 to 12 to the second (Ncm: layer shared by the network ... |
| `queue_net_item_kind2` | Queues menu item id to be drawn this frame as kind 2 (text): items 3, 4 and 6 go in the first list, the others up to 11 in the second |
| `func_0058E1D0` | Always 0: a stand-in Net_LoadOverlay asks before it loads a program part |
| `func_0058E1E0` | Always 1: NetMenu_ChooseConnection reads it as the on-screen keyboard's answer, so the keyboard counts as closed at once, as if a name was typed (a stand-in ... |
| `func_0058E1F0` | Does nothing: NetMenu_ChooseConnection still calls it when the keyboard closes |
| `func_0058E200` | Does nothing: NetMenu_ChooseConnection calls it to open the keyboard on the name being typed (its place, text and size), but it is empty, so no keyboard opens |
| `clear_settings_load_buffer` | Clears the load buffer's copy of the saved network settings, 7,148 bytes |
| `end_net_fade` | Ends the screens' fade at once: the test it asks, is_fade_step_done, always says the fade is done |
| `draw_net_screens` | Draws the network screens for one frame (Monster Hunter's net_connect_draw): moves the blink and the cursor's frame on, then draws each part whose bit is set ... |
| `use_net_picture` | Makes picture i of the network screens the one the next parts are drawn from (its "texture": the picture held in the graphics chip's memory, ready to draw); ... |
| `disp_spr_sub` | Draws one part of the network screens, picked by its bit (draw_net_screens calls it for each part that is on) |

### [network_screens_f2.c](network_screens_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `Net_ScreensStartStop` | Swaps the program part the network screens need into memory |
| `count_held_button` | Answers 1 once one button (bit 0x8000 of the controller's raw button word; which button that is has not been checked) has been held for 30 frames in a row, 1 ... |
| `stub_return_zero` | Always answers 0: a stand-in the game keeps |
| `start_net_screens` | Clears the network screens' work and loads their pictures: File 2's start_net_screens |
| `NetSetup_DnasF2` | The DNAS check of the network start, one step a frame: File 2's copy of File 1's NetSetup_Dnas (Monster Hunter 2's NetSetup_Dnas) |

### [network_screens_start_and_close_f1.c](network_screens_start_and_close_f1.c)

**File 1 only.**

| Function | What it does |
|---|---|
| `NetSettings_RunSession` | Mode 6 of File 1's network front end: runs the network settings screens (where the player picks or changes how the console connects), one step a frame |
| `Netcnf_CloseScreens` | Mode 0 of File 1's network front end: closes the network settings screens, clears the front end's state, puts a default name in place when there is none, and ... |

### [network_text.c](network_text.c)

| Function | What it does |
|---|---|
| `ncm_char_length` | Answers how many bytes the first letter of s takes: 2 for a two-byte letter, 1 for others, 0 at the end |
| `ncm_get_char_size_num` | Counts the two-byte and the one-byte letters of s, looking at no more than 128 letters |
| `ncm_center_x` | Answers the x that centres s on the 640-dot screen, where a two-byte letter is `width` dots wide and a one-byte one half of that |
| `ncm_str_disp_sub` | Draws str at (x, y), in dots, in text colour col |
| `start_net_screens` | Clears the network screens' work and loads their pictures |
| `run_net_screens` | One frame of the network settings screens: the first call keeps a (the task that runs them, passed on by run_front_end_frame) and sets the screens up, the next ... |
| `draw_help_page` | Draws help page n's lines (pages 1 to 152 in File 1, 153 in File 2), each at the page's place, colours, size and line spacing, or centred when the page's x is ... |
| `draw_short_help_page` | Draws the lines of short help page n (1 to 13) in the same way |

### [print_text.c](print_text.c)

| Function | What it does |
|---|---|
| `yn_printf` | yn_printf: writes a line of text on the network settings screens |
| `yn_set_pal` | yn_set_pal: sets the colour of the text yn_printf writes after it |

### [saved_settings_block.c](saved_settings_block.c)

| Function | What it does |
|---|---|
| `check_option_flags` | check_option_flags: checks that the 16 option settings in the saved network settings make sense (each must be 0, 1 or 2: every option has three choices at most) |
| `Save_Unscramble` | Save_Unscramble: turns the game's whole saved data (not only the network settings) back into readable form, and checks it is undamaged |
| `Save_UnpackBlock` | Save_UnpackBlock: takes the saved data loaded from the memory card and puts each part where the game uses it |

### [settings_drawing.c](settings_drawing.c)

| Function | What it does |
|---|---|
| `yn_button_font` | Prints the names of the buttons the screen shows |
| `yn_title_font` | Draws the current screen's title, centred at the top in the title colour |
| `yn_message_font` | Draws the current screen's fields, chosen by the screen's text number (gNetSettingsWork->screen), then that screen's own lines |
| `yn_message_font_sub` | Prints the current screen's lines |
| `yn_connect_font_sub` | Draws two rows of the saved connection settings list, each "number |
| `yn_hard_font_sub` | Prints the network devices from the first one shown, the ones that are ready |
| `yn_hard_more_font_sub` | Prints the three kinds of connection the list shows |
| `yn_memcard_font_sub` | Prints the two memory card slots, dark when no card is in them |
| `Yn_UseridFontSub` | Prints the user ID and the password, one under the other (196 and 252 down) |
| `yn_ipadrs_font_sub` | The four numbers of an address, each in three columns with leading blanks, separated by dots |
| `yn_port_font_sub` | Prints a port number: right-aligned, or all five digits while it is being edited |
| `yn_prname_font_sub` | Prints row n of the settings list: its number and name (cut to len bytes), or that it is not set |
| `yn_adname_font_sub` | Prints text at (x, y) cut to w bytes, or label when text is empty |
| `yn_dialog_draw` | Draws the current dialog's box and, where it has a choice, the cursor on it |
| `yn_dialog_font_sub` | Prints the current dialog's text; yn_dialog_font_memcard gets the line that names the memory card slot |
| `print_message_lines` | Prints the current message's lines |
| `yn_dialog_font_without_yesno` | Prints the dialog's lines without the last three, its buttons |
| `yn_dialog_font_once` | Prints one line of the dialog |
| `yn_dialog_font_memcard` | Prints the current message's lines; File 1 puts the memory card slot's number (1 or 2) in line sel |
| `yn_dialog_font_setting` | Draws the summary of the chosen connection setting, one line under another 25 dots apart from 130 down: - the adapter (name and maker), or "cannot be used" in ... |
| `yn_dialog_font_ip_sub` | Copies the dotted address src to dst with each of its four numbers right-aligned in three characters |
| `yn_help_font` | Prints the current help text's lines |
| `yn_set_size` | Sets the width and height, in dots, of the letters printed after it |
| `yn_set_z` | Sets the depth of the text printed after it, which decides what it is drawn in front of |
| `yn_set_halftype` | Takes a letter-width setting and ignores it: it only runs a font routine that does nothing |
| `yn_get_halftype` | Always 1: the letter-width setting (half-width, the narrow letters) the text routines ask for |
| `yn_center_x` | The x that centres the text str on the 640-dot screen |
| `Yn_Strlen` | The number of bytes in the text s (a Japanese letter counts as two) |
| `Yn_CopyForPrint` | Copies src to dst for printing: doubles each % sign, keeps two-byte characters whole and, when src is over max bytes, cuts it near max - 3 and ends it with ... |
| `yn_strcpy` | Copies the text src to dst; with no src (0), dst is left empty |
| `yn_port_init` | Starts editing a port number: notes where the number is kept and a copy of its value (to put back on cancel), with the cursor on its last digit, the ones (the ... |
| `Yn_KeepRepeat` | Keeps this frame's repeating button presses (buttons held long enough to repeat, like a key on a keyboard) in the settings screens' work |
| `yn_keyboard_init` | Opens the on-screen keyboard on a copy of text; kind picks which letters it offers (0, 1 or 2: keyboard layouts 8, 9 and 10) |
| `run_soft_keyboard` | One frame of the on-screen keyboard over the settings screens |
| `clear_keyboard_shown` | Marks the on-screen keyboard as not up, so that it is not drawn this frame |
| `to_half_width` | Copies src to dst, with wide (full-width, as wide as a Japanese letter) symbols, digits and letters turned into their narrow (half-width) forms; the long-vowel ... |
| `draw_screen_pictures` | Draws the current screen's picture parts: the backdrop (File 1), the parts and buttons, and the dialog over them |
| `set_yn_state` | Sets the depth the next pictures are drawn at (draw_sprites passes it on): the member's name, state, is MH2's |
| `func_005CD370` | Does nothing: an empty function the sprite step calls |
| `yn_sprite_draw_sub` | Draws one numbered part of the settings screens: its pictures, then its glowing ones, which fade in and out with the screens' frame count (brightness 128 plus ... |
| `draw_sprites` | Draws count pictures (sprites: flat pictures drawn on screen) moved by x and y dots, in one colour (-1: as they are), mirroring each one left to right, upside ... |
| `yn_setup_allwork` | Clears the settings the connection code reads when it brings the network up, then copies the chosen setting into them: how the console gets its address (DHCP ... |
| `yn_backup_allwork` | Keeps a copy of the chosen settings, with their proxy settings, as "last time's settings"; next time the settings screens open, offer_stored_settings compares ... |
| `yn_proxy_wk_load` | Copies the saved proxy settings into the settings screens' work |
| `yn_proxy_wk_save` | Copies the screens' proxy settings back into the saved ones |
| `yn_scecom_reboot` | Shuts the game down and starts the disc's guide to the network settings (a separate program on the disc) |

### [settings_drawing_f2.c](settings_drawing_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `yn_connect_font_sub` | Draws two rows of the saved connection settings list from the first row shown, each "number |
| `yn_dialog_font_setting` | Draws the summary of the chosen connection setting, one line under another 25 dots apart from 130 down |
| `Yn_PrintSlotLine` | Draws a message line at (x, y), in dots; a gap mark in it is replaced by the memory card slot's number (in full-width digits, the wide form Japanese text uses, ... |
| `Yn_CopyShortened` | Copies a name from src to dst for display, doubling each % (so the printer shows it), and ends it with ".." once it passes max - 3 letters |

### [settings_files.c](settings_files.c)

| Function | What it does |
|---|---|
| `check_sum_set_cn_file` | Puts each of the 16 option bytes of the saved network settings (3,197 bytes in) right: any that is not 0, 1 or 2 becomes 0 |
| `load_netcnf_modules` | Gets Sony's network settings library ready |
| `yn_netcnf_exit` | Stops Sony's network settings library and its thread (the job beside the game's own), and unloads its two modules from the second processor (the IOP) |
| `yn_netcnf_search_usr_name` | Answers the name the player sees for the interface entry stored under the file name given, or nothing (0) when there is none |
| `yn_netcnf_work_to_ifc` | Fills an interface entry for the file from the settings screens' work: the provider's login (PPPoE, the kind where the provider asks for a login: user name, ... |
| `yn_netcnf_ifc_to_work` | Fills the screens' work, cleared first, from Sony's interface data: the PPPoE user and password, or the DHCP host name or fixed addresses, and the DNS servers ... |
| `yn_netcnf_work_to_dev` | Fills a device entry for the file from the settings screens' work: the adapter's maker and product names, its kind and the Ethernet speed setting (the screens' ... |
| `yn_netcnf_dev_to_work` | Copies the adapter's maker and product names from a device entry into the settings screens' work, with the Ethernet speed setting (0 for automatic or not known) |
| `yn_netcnf_setup_devwork` | For each saved setting on the card (each "combination": one connection paired with one network adapter), records its data, the adapter's maker and product, ... |
| `yn_netcnf_pastdata_check` | Returns the number of the first saved setting (combination) whose data matches the settings in the work (the adapter's maker and product, the login and the ... |
| `yn_netcnf_pastproxy_check` | Compares two proxy settings (a proxy is a computer the browser sends its requests through): 0 when they are the same (on or off, both addresses and both ... |
| `Yn_IsAddressSet` | Answers 1 when an IP address (the four numbers that name a computer on the network) has been set, that is when any of its four bytes is not 0; else 0 |
| `yn_netcnf_set_current` | Picks which of the file's three lists the calls that follow use: 0 combinations, 1 interfaces, 2 devices |
| `yn_netcnf_get_num` | Asks Sony's settings library how many entries the picked list holds, waits for the answer and keeps it |
| `yn_netcnf_get_list` | Reads the picked list's entries, waiting for them |
| `yn_netcnf_net_allload` | Reads every combination in the file into the work: counts and lists them, then loads each one |
| `yn_netcnf_magicno_check` | Checks the file is a real settings file (its magic number, a fixed number every such file starts with): tries the first entry of the first list that has one ... |
| `yn_netcnf_magicno_check_sub` | Loads the first entry of the picked list and returns -1 when Sony's settings library answers -15 (wrong magic number), else 0; then picks the list that was ... |
| `yn_netcnf_get_filename` | Writes into n the path of the network settings file on the memory card in slot ("mc0:" or "mc1:" then /BWNETCNF/BWNETDCNF) |
| `Yn_ParseAddress` | Turns an address written as text ("192.168.0.1") into its four bytes (it does not check the text) |
| `yn_netcnf_num_to_ip` | Writes the four bytes of an IP address as text, "a.b.c.d". yn_netcnf_work_to_ifc calls it to store an address in the file |
| `shutdown_net_interface` | Stops the network adapter or modem in use, if any, and looks for the attached ones again |
| `find_device_slot` | Answers the place (0 to 34) of the attached adapter or modem with this maker and product name in the list of attached devices, or -1; it looks through all 35 ... |
| `yn_hard_status_check` | Answers the state of the adapter or modem with this maker and product name: 0 not attached, 1 ready, 2 attached but not ready |
| `yn_hard_type_check` | Takes adapter or modem n into use and loads its driver (the program that runs it), despite "check" in the name |
| `utf8_kana_to_sjis` | Answers the Shift-JIS code for a Japanese kana letter (hiragana or katakana) given as the last two bytes of its UTF-8 code; any other letter becomes the ... |
| `yn_utf8_to_sjis` | Copies src to dst, turning each three-byte UTF-8 letter into its two-byte Shift-JIS code (kana; any other becomes the long-vowel dash) |
| `sjis_kana_to_utf8` | Answers the last two bytes of the UTF-8 code for a Shift-JIS kana letter; any other becomes the long-vowel dash |
| `yn_sjis_to_utf8` | Copies src to dst, turning each two-byte Shift-JIS letter into its three-byte UTF-8 code, and stops before the result reaches 256 bytes |
| `unload_iop_module` | Stops a module (a small program) on the second processor (the IOP) and unloads it, trying each call until it is taken |
| `load_iop_module` | Loads a module (a small program) onto the IOP, and starts it too when result is given |
| `set_yn_font` | Sets how the settings screens start (mode) and sends them back to their first step; then it calls an empty function and sets a mark of the text drawing ... |

### [settings_line_tables_f1.c](settings_line_tables_f1.c)

**File 1 only.**

### [settings_line_tables_f2.c](settings_line_tables_f2.c)

**File 2 only.**

### [settings_list.c](settings_list.c)

| Function | What it does |
|---|---|
| `end_settings_screens` | Leaves the network settings screens: sets the font back and unloads the network configuration work |
| `go_to_settings_screen` | Goes to settings step v, remembering the step it came from (for going back), clears the answer, puts up message 1 (the settings screens' message number 1; its ... |
| `is_card_slot_lost` | Answers 1 when the memory card being read has been taken out of its slot, else 0 |
| `draw_step_part` | Draws the picture of the current screen's button set (the buttons shown at the bottom: set 1 to 5, 0 none) |
| `offer_stored_settings` | Looks on the memory card for the settings used last time and, when it finds them, sets them up without asking, shows the "connected" message ... |
| `read_settings_list` | Reads the list of saved settings from the memory card, one step a frame: finds the cards in the two slots, picks one, checks it has a settings file and reads ... |
| `draw_settings_screen` | Draws the picture parts the current settings screen shows (W->drawnParts, its number), once a frame from draw_screen_pictures: its frame pictures, the cursor ... |

### [settings_list_steps.c](settings_list_steps.c)

| Function | What it does |
|---|---|
| `Yn_NetcnfMenuMove` | Yn_NetcnfMenuMove: the list of connection settings, one frame at a time |

### [settings_memory_card.c](settings_memory_card.c)

| Function | What it does |
|---|---|
| `Yn_McFormat` | Formats (wipes and prepares) the memory card in the chosen slot |
| `yn_mc_set_current` | Notes which memory card slot (0 or 1) the settings screens use |
| `yn_mc_get_current` | Answers the memory card slot that yn_mc_set_current noted |
| `yn_mc_ynfile_check` | Looks for the network settings ("BWNETCNF", Sony's shared settings folder) on the card in the chosen slot |
| `yn_mc_gmfile_current_set` | Does nothing (empty in the original) |
| `Yn_McGmfileCheck` | Looks for the game's own network settings file ("BISLPM-65286NET") on the card in the chosen slot |
| `yn_mc_gmfile_save` | Saves nothing and answers -1 (done) |
| `yn_mc_error_conv` | Turns a memory card job's result into the settings screens' code, which picks the message the player sees: job's result                          screens' code ... |

### [settings_menu_steps.c](settings_menu_steps.c)

| Function | What it does |
|---|---|
| `run_settings_screens` | run_settings_screens: the network settings screens, one frame at a time |

### [short_help_tables_f1.c](short_help_tables_f1.c)

**File 1 only.**

### [short_help_tables_f2.c](short_help_tables_f2.c)

**File 2 only.**

Made by `tools/signs.py`.
