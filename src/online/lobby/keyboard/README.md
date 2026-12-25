# Keyboard

**You are in:** [start](../../../README.md) > [src](../../..) > [online](../..) > [lobby](..) > **keyboard**

**This folder:** The on-screen and USB keyboards.

## How it works

- The on-screen keyboard and the USB keyboard, for names, chat and passwords.
- The on-screen keyboard is placed in pixels of the 640-wide layout and runs and draws once a frame while it is open.
- The line being typed scrolls to keep the cursor in view (44 characters wide), and a password is masked.
- While converting to kanji it shows a box of three candidates (online/lobby/japanese_typing).

Built into NETWK.BIN. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [f_hk.c](f_hk.c)

| Function | What it does |
|---|---|
| `cmd_delete` | The Delete key: removes the letter at the cursor from the letters typed (two bytes), or, when none are waiting, from the text (one letter, one or two bytes) |
| `hk_yn_hardkeyboard_check` | Answers 1 when a letter typed on the USB keyboard may go into a name, else 0: a one-byte letter (its second byte a space) when it is a printable plain letter, ... |
| `cmd_kakutei_all` | Enters the letters typed: makes them full width and puts them into the text at the cursor, as far as the text's length allows |
| `kbd_insert` | Puts s into d at pos and answers the length put in, in bytes |

### [f_sk.c](f_sk.c)

| Function | What it does |
|---|---|
| `sk_init_mode` | Sets the keyboard's input mode when it opens: which boards the player may not use, the board it starts on, and what the text accepts (modeFlags: digits only, ... |
| `dakuten_ck` | Puts a voicing mark on the kana just before the cursor (か becomes が) |
| `disp_keybase` | Draws the box behind the key under the cursor, so the player sees which key is picked |
| `sk_set_etc_data` | Picks the key layout of the current board, then finds the key under the cursor |
| `dakuten_ck_sub` | Tells whether a key types a voicing mark: KBD_MARK_DAKUTEN for ゛, KBD_MARK_HANDAKUTEN for ゜, 0 for any other key |
| `dakuten_ck_ten` | Puts the ゛ mark on the kana before the cursor (か to が) |
| `dakuten_ck_han` | dakuten_ck_han: dakuten stands for voicing mark, ck for check, han for handakuten (the "half" voicing mark ゜, the p-sound mark; it has nothing to do with ... |
| `SoftKeyboard_alive_check` | Says whether the keyboard is open (1) or closed (0) |
| `SoftKeyboard_exit` | Closes the keyboard and cancels what was typed, for example when the screen behind it closes |
| `SoftKeyboard_pos_set` | Places the keyboard on the screen (x across, y down, in pixels of the 640-wide layout) |
| `sk_skb_exec` | Hands typing back to the on-screen keyboard: the first pad press after the USB keyboard was used calls it, and the key cursor comes back onto the keys |
| `sk_skb_kill` | Hands typing to the USB keyboard: a USB key press calls it, and the key cursor leaves the keys |
| `sk_kbd_act_exec` | Marks the keyboard open |
| `sk_kbd_act_kill` | Marks the keyboard closed |
| `sk_disp_palette_set` | Sets the palette shown to the one the current board belongs to (a palette is a group of boards: kana, alphabet, symbols, the free keys and the fixed phrases) |
| `sk_palette_cursor_set` | On the free-key and fixed-phrase palettes, puts the key cursor where that palette's keys start |
| `sk_daisyo_chg` | Switches the board to its twin: small and big kana, or small letters and capitals, keeping the key cursor where it is |
| `SoftKeyboard_set` | Opens the keyboard |
| `sk_cursor_mv` | Moves the key cursor with the pad's direction buttons (held keys repeat) |
| `sk_moji_input` | The player pressed a character key |
| `SoftKeyboard_move` | Runs the keyboard for one frame while it is open |
| `kbd_Disp_KouhoGun` | Draws the kanji candidate box while converting: a framed box under the clause, three candidates (the picked one in colour) and "picked/total" under them |

### [f_sk_d.c](f_sk_d.c)

| Function | What it does |
|---|---|
| `disp_keybase2` | Draws a see-through box (in color) round the key that picks the board shown, so the player sees which board is up; nothing when the key cursor is already on ... |
| `key_mask_check` |  |
| `DispSoftkeyboard` | Each frame the on-screen keyboard is open: draws it whole |

### [f_sk_p.c](f_sk_p.c)

| Function | What it does |
|---|---|
| `setup_rw_sub` | Gives the free-key and fixed-phrase boards of a group (the fifth and sixth boards from n in the board list, board_tbl) the cursor positions, grid and texts of ... |
| `setup_rw_moji` | Gives the palette keys of every board (key 4 opens the free keys, key 5 the fixed phrases) the label and action of the kind of entry's sets |

### [kbd.c](kbd.c)

| Function | What it does |
|---|---|
| `sk_get_key_code` | Finds the key under the keyboard's cursor: reads its number from the keyboard layout's grid (4 rows to a column, at column \* 4 + row) and notes the key, where ... |
| `comkan_init` | Opens the kana-to-kanji converter's dictionary (the list that turns typed sounds into kanji) for a new entry |
| `sk_letlenB` | Answers the size in bytes (1 or 2) of the character that ends at byte pos of str, so the cursor and the backspace key step back over a whole character |
| `sk_letlenU` | Answers the size in bytes (1 or 2) of the character that starts at byte pos of str, so the cursor and the delete key step over a whole character |
| `Han2zen` | Copies the two-byte characters of src to dst, turning each one whose first byte is an English letter into the full-width letter: the wide letter Japanese text ... |
| `cmd_dakuten` | The ゛ key of the on-screen keyboard |
| `cmd_handakuten` | The ゜ key of the on-screen keyboard |

### [other_keys_and_romaji.c](other_keys_and_romaji.c)

| Function | What it does |
|---|---|
| `IsSjisLead` | True when the character code c (one byte, a number from 0 to 255) is the first half of a two-byte Japanese letter |
| `hk_key_eisuu` | The Caps Lock key (英数, alphanumeric): from a kana board, goes to the first alphabet board the input mode allows; with Shift, on an alphabet board, switches ... |
| `ConvertHira` | Converts the clause to hiragana when it has more than one candidate; else steps to the next candidate |
| `hk_key_f6` | The F6 key: converts what is typed to hiragana |
| `hk_key_f7` | The F7 key: converts what is typed to katakana |
| `delete_all` | Ctrl+Delete: cuts the text off at the cursor, and shows the cursor at once |
| `hk_key_end` | The End key: puts the cursor at the end of the letters typed, or of the text when none are typed |
| `hk_cursor_mv` | Moves the on-screen key cursor one step in a direction (KBD_DIR_\*: up, down, left or right) until it is on a different key |
| `hk_cursor_check` | True when the USB arrow keys and Enter act on the on-screen key grid: only while the USB keyboard is doing the typing (the on-screen keys are not in use) and ... |
| `CursorBefore` | True while the cursor is before the end of the typed letters |
| `hk_key_r_cursor` | The Right arrow: on the key grid, moves the key cursor; else moves the cursor along the letters typed, or along the text when none are (with Ctrl, to the end) |
| `hk_key_l_cursor` | The Left arrow: on the key grid, moves the key cursor; else moves the cursor back along the letters typed, or along the text when none are (with Ctrl, to the ... |
| `hk_key_u_cursor` | The Up arrow: on the key grid, moves the key cursor up; while converting, goes to the previous candidate |
| `hk_key_d_cursor` | The Down arrow: on the key grid, moves the key cursor down; while converting, goes to the next candidate |
| `hk_key_kata_hira` | The Katakana/Hiragana key: with Alt, switches between typing kana and typing romaji |
| `hk_key_henkan` | The conversion key (変換): starts converting what is typed to kanji; while converting, goes to the next candidate, or with Shift to the previous one |
| `hk_key_muhenkan` | The no-conversion key (無変換): enters the letters typed as they are; while converting, takes the clause back to its kana (cmd_muhenkan) |
| `hk_key_han_zen` | The half/full-width key: switches the board between full and half width |
| `backspace_all` | Ctrl+Backspace: removes everything before the cursor (pos), shows the cursor at once and returns how many bytes went |
| `StrLen` | Returns the length of the text s in bytes (a two-byte Japanese letter counts 2) |
| `roma_ck_sub` | Takes the romaji typed just before the cursor and, when it spells a syllable in roma_tbl, replaces it in the letters typed with that syllable's kana in the ... |
| `hk_roma_ck` | Turns the romaji just typed into kana in the form asked for (mode: KBD_KANA_HIRA, _KATA or _HALF): tries the last three, two and one letters against roma_tbl, ... |
| `sk_yn_check` | True in the name input modes, where each character is checked |
| `sk_set_yn_kigou_f` | In a name, the symbol boards (full-width and half-width) offer their symbols as candidates: sets the mark that says so, or clears it on any other board |
| `sk_yn_kigou_func` | Enter on a name's symbol board: shows the symbol candidates, or while choosing, enters the symbol chosen |
| `kbd_disp_input` | Draws the line being typed at (x, y): scrolls it so the cursor stays in view (44 characters wide), masks a password with '\*', then draws the letters not yet ... |
| `hk_kbd_input` | A newly pressed key of the USB keyboard: takes the keyboard over from the pad, then runs the function for that key |
| `IsAsciiLetter` | IsAsciiLetter: is the character code c a plain English letter, A to Z or a to z (ASCII: the usual one-byte code for English text) |
| `hk_kbd_input_sub` | hk_kbd_input_sub: hard keyboard, keyboard input, sub |

### [palettes_and_boards.c](palettes_and_boards.c)

| Function | What it does |
|---|---|
| `kbd_reibun_input_sub` | Enter on the fixed-phrase palette (reibun, Capcom's word for example phrases): types the phrase under the cursor, unless the cursor is on the palette's own row ... |
| `sk_zen_han_check` | The full-width or half-width twin of a board, or -1 when it has none or the input mode bars it |
| `sk_speaking` | Enter: enters the letters typed, or, with none, enters the text and closes the keyboard; not while the keyboard holds Enter back (submitWait) |
| `sk_zen_han_chg` | Switches the board to its full-width or half-width twin, keeping the cursor where it is, and enters the letters typed (cmd_kakutei_all); the refusal sound when ... |
| `sk_backspace` | Backspace: while converting, stops converting; else removes the character before the cursor, of the letters typed or of the text |
| `sk_pltchange` | Steps to the next palette (back: the one before) of the four the pad cycles through that the input mode allows; sound 5 when none is |
| `sk_daisyo_check` | The twin of a board in big and small (daisyo, Capcom's word for big and small): small or big kana, or small letters or capitals (KBD_SET_SHIFTED); -1 when it ... |
| `sk_board_ptr_replace` | Picks the layout shown for the board: names (SK_INPUT_NAME_\*) and input modes SK_INPUT_CAPITALS and SK_INPUT_DIAL have layouts of their own; in a name the ... |
| `kbd_free_set` | Going to the free-key palette: enters the letters typed, then asks Softkey_free_0 for the free keys |
| `kbdExecServer_flag_clear` | Lets kbdExecServer read the USB keyboard again: clears the mark that says it has read the keyboard this frame (softkeyboard.polled) |
| `yn_mask_char_check` | True for a key a name may not use (sk_moji_input asks while a name is typed): on the hiragana and katakana boards, the keys drawn with eleven of the font's ... |
| `SoftKeyboard_IsKeyRefused` | SoftKeyboard_IsKeyRefused: says whether a key of the on-screen keyboard cannot be used right now |

### [romaji_tables_f1.c](romaji_tables_f1.c)

**File 1 only.**

### [romaji_tables_f2.c](romaji_tables_f2.c)

**File 2 only.**

### [soft_keyboard_steps_f2.c](soft_keyboard_steps_f2.c)

**File 2 only.**

| Function | What it does |
|---|---|
| `softkbd_char_refused` | Answers 1 for a key the keyboard will not type, else 0: on the first two boards (lpSKey->board 0 and 1, the kana boards) the keys drawn with eleven of the ... |
| `softkbd_stub_check_zero` | Always answers 0: the check for input mode 15 refuses nothing here (what mode 15 is for is not yet worked out) |
| `softkbd_stub_minus_one` | Always answers -1 |
| `softkbd_key_space` | The space key (the pad's or the USB keyboard's): with nothing typed waiting for conversion it types a space (only when which is 0; a click plays while the ... |
| `clear_if_set` | Sets \*p to 0 when it is not 0 already (a helper for softkbd_key_home) |
| `softkbd_key_home` | The Home key: puts the cursor at the start of the letters waiting for conversion, or, with none waiting, at the start of the text |
| `softkbd_switch_width` | Switches the keyboard between its half-width and full-width boards (sk_zen_han_chg) |
| `softkbd_try_open` | Opens the chat line for typing when the player starts to type (a typing key, or the controller's button 0x200, not yet tied to a named button; ... |
| `unused_return_zero` | Always answers 0 |
| `Softkey_free_1` | Always answers 0 and types nothing: in File 2 a key on the free keys palette does nothing here |
| `UsbKbd_Poll` | Reads which USB keyboard keys are down into the lobby's copy of the keyboard's state (D_0062DCE8, six bytes: the key, the new key, the modifier keys and their ... |

### [usb_keys.c](usb_keys.c)

| Function | What it does |
|---|---|
| `kbdExecServer` | Reads the USB keyboard once a frame while the lobby's text entry is up: the key down and the modifier keys down, and which of them are new since last frame (a ... |
| `hk_get_key_state` | Copies the USB keyboard's state for the lobby's menus, six bytes: the key down, last frame's and the new one, then the same three for the modifier keys |
| `HardKeyboard_move` | The on-screen keyboard's step for the USB keyboard: when a key other than last step's is down, runs what that key does (hk_kbd_input) |
| `hk_alt_key_ck` | Answers nonzero while an Alt key is down; Alt with the katakana/hiragana key switches kana and romaji |
| `hk_shift_key_ck` | Answers nonzero while a Shift key is down; Shift with the space bar goes back a kanji choice |
| `hk_ctrl_key_ck` | Answers nonzero while a Ctrl key is down; Ctrl with Backspace or Delete removes a whole part of the text |
| `hk_kanainp_ck` | Answers 1 when the keys type kana, 0 when they type romaji (Latin letters turned into kana) |
| `hk_kanainp_chg` | Switches between typing kana and typing romaji |
| `hk_kanainp_clr` | Goes back to typing romaji |
| `hk_key_esc` | The Esc key: stops choosing a kanji (and, for a symbol, drops what was typed), else drops the letters typed, else cancels the text entry; with the cancel sound |
| `hk_key_space` | The space bar: with nothing typed, types a space (only from the USB keyboard, not from the pad: sk_cmd_input types the USB key while the USB keyboard has the ... |
| `hk_key_backspace` | The Backspace key: removes the letter before the cursor; with Ctrl, everything before it |
| `hk_key_dakuten` | The dakuten key (゛, the voicing mark): when the keys type kana, joins the mark to the kana before the cursor (cmd_dakuten); else types the key's own letter ... |
| `hk_key_handakuten` | The handakuten key (゜, the p-sound mark): when the keys type kana, joins the mark to the kana before the cursor (cmd_handakuten); else types the key's own ... |
| `hk_key_f1` | The F1 key: the on-screen keyboard's next page of letters; sound 5 instead while choosing a kanji |
| `hk_key_f2` | The F2 key: the on-screen keyboard's page before; sound 5 instead while choosing a kanji |
| `hk_key_f3` | The F3 key: goes to the free-key page when this kind of entry has one and the input mode allows it, with the confirm sound; else sound 5 |
| `hk_key_f4` | The F4 key: goes to the fixed-phrase page in the same way, first entering what is typed |
| `hk_key_home` | The Home key, while letters are typed: puts the cursor at the start, with the confirm sound (sound 5 when there is nothing to do) |
| `hk_key_delete` | The Delete key: removes the letter at the cursor; with Ctrl, everything from there on |

Made by `tools/signs.py`.
