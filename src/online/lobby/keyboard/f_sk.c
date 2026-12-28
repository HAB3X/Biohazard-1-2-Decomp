/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > keyboard > f_sk.c */
/* The on-screen keyboard of the online lobby (names, chat and mail): opening it, running it each frame, and typing with
   it. Words: a "board" is one page of keys (hiragana, katakana, capitals, digits and so on); a "palette" is the group a
   board belongs to, picked with the palette keys on the top row; kana are the Japanese letters, and a voicing mark (゛
   or ゜) turns one kana into another (か to が, は to ぱ); "converting" is turning typed kana into kanji, picking from
   candidates (other_keys_and_romaji.c). The USB keyboard is a real keyboard plugged into the console.

   SoftKeyboard_set opens the keyboard for a kind of entry (softkey_setup) and an input mode (sk_init_mode says which
   boards that mode allows). Each frame SoftKeyboard_move reads the USB keyboard (HardKeyboard_move) and the pad
   (sk_key_repeat): the direction buttons move the key cursor (sk_cursor_mv), the press button presses the key under it,
   and the other buttons enter, delete, change palette, switch big and small kana or switch width. A character key goes
   to sk_moji_input, which types it, or joins a voicing mark to the kana before it (dakuten_ck). When the player enters
   or cancels, SoftKeyboard_move returns the result. kbd_Disp_KouhoGun draws the kanji candidates.

   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/sk/f_sk.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#ifdef VERSION_F2
#define kbd_replay_key f2_D_0024B30C
#define kbd_replay_mods f2_D_0024B310
#endif
#define dakuten_1257 D_0023B5A8
#define handakuten_1258 D_0023B5AC
#define disp_plt_tbl_1413 D_005E1100
#ifdef VERSION_F2
#define yn_mask_char_check softkbd_char_refused   /* File 2's own copy (soft_keyboard_steps_f2.c) */
#define lit_628_0036E5C0 D_005F16A0
#else
#define lit_628_0036E5C0 D_005F2DC0
#endif
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_ver.h"
#include "keyboard_functions.h"
#include "online_lobby_menus_decls.h"
#include "cri/stdio_2.h"
#include "netwk_ranking.h"
#include "scenario_room_tasks.h"
#include "f_sk_externs.h"

void *memset(void *, int, int);
char *strcpy(char *, const char *);

extern s8 kbd_wait_timer;              /* frames the keyboard waits after it opens (MH2's decomp: gKbdDelay) */
extern SoftKeyboardSetup softkey_setup[];  /* the kinds of entry */
extern s32 inp_mask_tbl[];             /* the boards each input mode bars, one bit per board */
extern u8 disp_plt_tbl_1413[];         /* the palette each board belongs to */
extern char *ten_moji;                 /* kana pairs: a kana, then its voiced form (か to が) */
extern char *maru_moji;                /* kana pairs: a kana, then its p-sound form (は to ぱ) */
extern u8 dakuten_1257[2];             /* ゛, the voicing mark (dakuten) */
extern u8 handakuten_1258[2];          /* ゜, the p-sound mark (handakuten) */
extern char lit_628_0036E5C0[];        /* "　", the full-width space */

/* Sets the keyboard's input mode when it opens: which boards the player may not use, the board it starts on, and what
   the text accepts (modeFlags: digits only, capitals and digits, a phone number). Then shows that board's palette.
   Modes 0 to 3, 5 and 14 are known only by the board they start on (SK_INPUT_* names the others).
   Runs when the keyboard opens (SoftKeyboard_set).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 1 starts mode 1 on the small letters with no limits; File 2 treats mode 1 like modes 2 and
   5, which also refuse the percent sign.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_init_mode(u8 mode) {
    lpSKey->inputMode = mode;
    /* Note the mode and the boards it bars. */
    lpSKey->barredBoards = inp_mask_tbl[mode];
    switch (mode) {
    case 0:
        /* Kana entries: start on hiragana unless already on a full-width board. */
    case SK_INPUT_KEEP_OPEN1:
    case SK_INPUT_KEEP_OPEN2:
    case 14:
        if (sk_zenkaku_ck() == 0) {
            lpSKey->board = KBD_SET_HIRA;
        }
        lpSKey->modeFlags = 0;
        break;
#ifndef VERSION_F2
    case 1:
        lpSKey->board = KBD_SET_ASCII_LOWER;
        lpSKey->modeFlags = 0;
        break;
#endif
    case 3:
        /* Mode 3: keep the board unless the mode bars it. */
        if (lpSKey->barredBoards & KBD_SET_BIT(lpSKey->board)) {
            lpSKey->board = KBD_SET_HIRA;
        }
        lpSKey->modeFlags = 0;
        break;
#ifdef VERSION_F2
    case 1:
#endif
    case 2:
    case 5:
        lpSKey->board = KBD_SET_ASCII_LOWER;
        lpSKey->modeFlags = BY_GAME(0, KBD_ACCEPT_NO_PERCENT);
        break;
    case SK_INPUT_NAME_FIRST + 1:
        /* Names: start on the capitals. */
    case SK_INPUT_NAME_LAST:
        lpSKey->board = KBD_SET_ASCII_UPPER;
        lpSKey->modeFlags = 0;
        break;
    case SK_INPUT_DIGITS:
        lpSKey->board = KBD_SET_DIGIT;
        lpSKey->modeFlags = KBD_ACCEPT_DIGITS;
        break;
    case SK_INPUT_CAPITALS:
        lpSKey->board = KBD_SET_ASCII_UPPER;
        lpSKey->modeFlags = KBD_ACCEPT_DIGITS_UPPER | 0xC;    /* 0xC: two more marks of modeFlags, not yet understood */
        break;
    case SK_INPUT_DIAL:
        lpSKey->board = KBD_SET_DIGIT;
        lpSKey->modeFlags = KBD_ACCEPT_DIAL | 0x8 | KBD_ACCEPT_FIXED_CASE;    /* 0x8: a mark not yet understood */
        break;
    case SK_INPUT_NAME_FIRST:
        lpSKey->board = KBD_SET_HIRA;
        /* fallthrough */
    default:
        lpSKey->modeFlags = 0;
        break;
    }
    /* Show the board's palette, put the cursor on it and note whether names' rules apply. */
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_yn_kigou_f();
}

#define SK_KANA ((u32)((SoftKeyboard *)0)->kana)    /* the offset of SoftKeyboard.kana */

/* dakuten_ck: dakuten stands for voicing mark, ck for check.
   Puts a voicing mark on the kana just before the cursor (か becomes が). In: a table of pairs, each a kana and its
   marked form (two bytes each). Out: 1 when the kana was in the table and was swapped, else 0.
   Called when the player types a voicing-mark key (sk_moji_input) or presses the ゛ or ゜ key
   (dakuten_ck_ten, dakuten_ck_han).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 dakuten_ck(char *pairs) {
    s8 *table = (s8 *)pairs;
    s8 *c;
    u16 code;
    s32 i;
    s32 n;

    /* No kana typed yet: nothing to mark. */
    if (lpSKey->kanaPos < 2) {
        return 0;
    }
    {
        /* Read the last kana typed (two bytes). */
        u8 *q = (u8 *)lpSKey + (lpSKey->kanaPos - 2);

        /* Code note: the kana is reached by counting bytes from the keyboard's start, as the original does; naming the
           field directly rebuilds different code. */
        c = (s8 *)q + SK_KANA;
        code = (((s8 *)q)[SK_KANA] << 8) | q[SK_KANA + 1];
    }
    /* Look for it in the table (four bytes per pair) and swap in its marked form. */
    n = (u32)strlen((char *)table) >> 2;
    i = 0;
    for (; i < n; i++, table += 4) {
        u16 e = (u16)(table[0] << 8) | (u8)table[1];

        if (e == code) {
            c[0] = table[2];
            c[1] = table[3];
            lpSKey->blink = 0;
            return 1;
        }
    }
    return 0;
}


/* Draws the box behind the key under the cursor, so the player sees which key is picked. Its size comes from the key's
   kind (a wide key, a normal key), stretched by the keyboard's scale.
   Called every frame while the keyboard is drawn (DispSoftkeyboard).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void disp_keybase(s16 y, s32 color, f32 x) {
    SkQuad q;
    SoftKeyboard *w = lpSKey;
    KbdKeyPos *k;
    s32 top = y;

    q.color = color;
    k = w->keyPos;
    q.x0 = (s32)(x + k->x * w->keyScale);
    q.x1 = (s32)(x + w->keyScale * (k->x + key_size_tbl[k->kind].width));
    q.y0 = top + k->y;
    q.y1 = top + k->y + key_size_tbl[k->kind].height;
    Browser_EmitSolidRect(&q, -0x1C);
}

/* sk_set_etc_data: sk_ stands for soft keyboard.
   Picks the key layout of the current board, then finds the key under the cursor.
   Called whenever the board changes: big or small, another palette, full or half width, and the USB keyboard's
   mode keys (F3, F4, the kana and letter keys).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_set_etc_data() {
    sk_board_ptr_replace();
    sk_get_key_code();
}

/* Tells whether a key types a voicing mark: KBD_MARK_DAKUTEN for ゛, KBD_MARK_HANDAKUTEN for ゜, 0 for any other key.
   Called when the player presses a key on the on-screen keyboard (sk_moji_input).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 dakuten_ck_sub(u8 *key) {
    u8 c = ((KbdKey *)key)->ch.b[1];

    if (c == dakuten_1257[1] && ((KbdKey *)key)->ch.b[0] == dakuten_1257[0]) {
        return KBD_MARK_DAKUTEN;
    }
    if (c == handakuten_1258[1] && ((KbdKey *)key)->ch.b[0] == handakuten_1258[0]) {
        return KBD_MARK_HANDAKUTEN;
    }
    return 0;
}

/* dakuten_ck_ten: dakuten stands for voicing mark, ck for check.
   Puts the ゛ mark on the kana before the cursor (か to が). Out: 1 when it did.
   Called when the player presses the ゛ key (cmd_dakuten).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 dakuten_ck_ten(void) {
    return dakuten_ck(ten_moji);
}

/* dakuten_ck_han: dakuten stands for voicing mark, ck for check, han for handakuten (the "half" voicing mark ゜, the
   p-sound mark; it has nothing to do with half-width letters).
   Puts the ゜ mark on the kana before the cursor (は to ぱ). Out: 1 when it did.
   Called when the player presses the ゜ key (cmd_handakuten).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 dakuten_ck_han(void) {
    return dakuten_ck(maru_moji);
}

/* Says whether the keyboard is open (1) or closed (0).
   The chat line checks it every frame, the lobby's pop-up menus before they open, and SoftKeyboard_exit before
   it closes the keyboard.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 SoftKeyboard_alive_check(void) {
    return lpSKey->open;
}

/* Closes the keyboard and cancels what was typed, for example when the screen behind it closes. It also stops the
   lobby's menu from acting on the same button press (Lb_eat_to_eat).
   Called by every typing screen when it closes its keyboard (the chat line, names, mail, searches).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void SoftKeyboard_exit(void) {
    if (SoftKeyboard_alive_check() != 0) {
        sk_kbd_act_kill();
        sk_skb_kill();
        lpSKey->result = KBD_RESULT_CANCEL;
        Lb_eat_to_eat();
        set_second_font_clut(0);
    }
}

/* Places the keyboard on the screen (x across, y down, in pixels of the 640-wide layout). Every typing screen calls it
   just before it opens the keyboard (the chat line puts it at x 76, y 280).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void SoftKeyboard_pos_set(f32 x, s16 y) {
    lpSKey->x = x;
    lpSKey->y = y;
}

/* Hands typing back to the on-screen keyboard: the first pad press after the USB keyboard was used calls it, and the
   key cursor comes back onto the keys.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_skb_exec(void) {
    lpSKey->skbActive = 1;
    lpSKey->offGrid = 0;
}

/* Hands typing to the USB keyboard: a USB key press calls it, and the key cursor leaves the keys. Until the pad is used
   again, sk_cmd_input types the USB key instead of the on-screen key.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_skb_kill() {
    lpSKey->skbActive = 0;
    lpSKey->offGrid = 1;
}

/* Marks the keyboard open.
   SoftKeyboard_set calls it when the keyboard opens.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_kbd_act_exec(void) {
    lpSKey->open = 1;
}

/* Marks the keyboard closed.
   SoftKeyboard_exit calls it when the keyboard closes, and SoftKeyboard_set first, before it opens again.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_kbd_act_kill() {
    lpSKey->open = 0;
}

/* sk_disp_palette_set: sk_ stands for soft keyboard, disp for draw.
   Sets the palette shown to the one the current board belongs to (a palette is a group of boards: kana, alphabet,
   symbols, the free keys and the fixed phrases).
   Called whenever the board changes (big or small, another palette, full or half width, the USB mode keys).
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_disp_palette_set(void) {
    lpSKey->mode = disp_plt_tbl_1413[lpSKey->board];
}

/* sk_palette_cursor_set: sk_ stands for soft keyboard.
   On the free-key and fixed-phrase palettes, puts the key cursor where that palette's keys start.
   Called whenever the board changes, as sk_disp_palette_set is.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_palette_cursor_set(void) {
    u8 palette = lpSKey->mode;

    /* Code note: the two palettes share one ending through the label `set`, as the original does; one `if` with `||`
       rebuilds the tests in another order. */
    if (palette != SK_PALETTE_FREE) {
        if (palette == SK_PALETTE_PHRASES) {
            goto set;
        }
    } else {
set:
        lpSKey->col = palette_set_tbl[(u8)palette * 2];
        lpSKey->row = palette_set_tbl[lpSKey->mode * 2 + 1];
    }
}

/* sk_daisyo_chg: sk_ stands for soft keyboard, daisyo for big and small, chg for change.
   Switches the board to its twin: small and big kana, or small letters and capitals, keeping the key cursor where it
   is. Plays the refusal sound when the board has no twin.
   Runs when the player presses the big/small key (SoftKeyboard_move, and the key's entry in the keyboard's tables).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_daisyo_chg(void) {
    int se = 5;
    s8 twin = sk_daisyo_check(lpSKey->board);
    u8 col;
    u8 row;

    /* Keep the cursor's place, switch boards and set the new board up, then put the cursor back. */
    if (twin >= 0) {
        col = lpSKey->col;
        row = lpSKey->row;
        lpSKey->board = twin;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        se = 1;
        lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
        lpSKey->col = col;
        lpSKey->row = row;
        sk_get_key_code();
    }
    request_bank12_sound_by_event(se);
}

#ifdef VERSION_F2
/* File 2 also keeps, as Monster Hunter 2's Kbd_Open does, the USB key held when the keyboard opens (unless it is
   Enter, Escape or Backspace) and its modifier keys, and types it once the keyboard runs. */
extern u8 kbd_replay_key;              /* MH2's decomp: gKbdReplayKey */
extern u8 kbd_replay_mods;

/* Opens the keyboard. In: the kind of entry (its colours and free keys), the input mode, the longest text allowed (at
   most 256 bytes; a Japanese letter takes 2) and the text to start with (or none). Everything else starts afresh.
   Every typing screen calls it to open the keyboard (the chat line, names, mail, room text, member IDs).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
void SoftKeyboard_set(int type, u8 mode, u16 maxLen, char *text) {
    /* Code note: the entry's offset is handed to sk_kbd_act_kill, which does not use it; the original does this. */
    int o = type * sizeof(SoftKeyboardSetup);
    u8 key;

    lpSKey->kindConf = (SoftKeyboardSetup *)((u8 *)softkey_setup + o);
    sk_kbd_act_kill(o);
    sk_skb_kill();
    /* Keep the length to 256. */
    if (maxLen > 0x100) {
        maxLen = 0x100;
    }
    lpSKey->maxLen = maxLen;
    kbd_wait_timer = 1;
    /* Keep the USB key held as the keyboard opens, to type once it runs (but not Enter, Escape or Backspace). */
    key = lpSKey->usbKey;
    switch (key) {
    case USB_KEY_ENTER:
    case USB_KEY_ESCAPE:
    case USB_KEY_BACKSPACE:
        kbd_replay_key = 0;
        kbd_replay_mods = 0;
        break;
    default:
        kbd_replay_key = key;
        kbd_replay_mods = lpSKey->usbMods;
        break;
    }
    /* Start on the kind's board in the given mode, and load its free keys and phrases. */
    lpSKey->board = lpSKey->kindConf->board;
    lpSKey->layoutBoxes = 0;
    lpSKey->freeKeysFailed = 0;
    lpSKey->symbolMode = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    /* Put the cursor on the second key of the top row and clear the typing state. */
    lpSKey->col = 1;
    lpSKey->row = 0;
    sk_get_key_code();
    lpSKey->converting = 0;
    lpSKey->result = 0;
    lpSKey->symbolMode = 0;
    lpSKey->offGrid = 0;
    lpSKey->cursorShown = 1;
    lpSKey->blink = 0;
    lpSKey->kanaPos = 0;
    lpSKey->firstShown = 0;
    /* Start empty, or with the given text and the cursor after it. */
    if (text == 0) {
        lpSKey->textPos = 0;
        lpSKey->text[0] = 0;
        lpSKey->boxCount = -1;
    } else {
        strcpy(lpSKey->text, text);
        lpSKey->textPos = strlen(text);
    }
    /* Clear the key repeat, give typing to the pad, mark the keyboard open and set up converting. */
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(text);
#if !(defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    comkan_init();
#endif
    /* Clear the USB keyboard's state and set how a held USB key repeats (a wait of 20, then every 4, in the USB
       keyboard library's own time steps). */
    memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
    sceUsbKbSetRepeat(0, 20, 4);
}
#else
/* Opens the keyboard. In: the kind of entry (its colours and free keys), the input mode, the longest text allowed and
   the text to start with (or none). Everything else starts afresh. Every typing screen calls it to open the keyboard
   (the chat line, names, mail, room text, member IDs).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void SoftKeyboard_set(int type, u8 mode, u16 maxLen, char *text) {
    /* Code note: the entry's offset is handed to sk_kbd_act_kill, which does not use it; the original does this. */
    int o = type * sizeof(SoftKeyboardSetup);

    lpSKey->kindConf = (SoftKeyboardSetup *)((u8 *)softkey_setup + o);
    sk_kbd_act_kill(o);
    sk_skb_kill();
    lpSKey->maxLen = maxLen;
    /* Take no buttons for the first 8 frames. */
    kbd_wait_timer = 8;
    /* Start on the kind's board in the given mode, and load its free keys and phrases. */
    lpSKey->board = lpSKey->kindConf->board;
    lpSKey->layoutBoxes = 0;
    lpSKey->freeKeysFailed = 0;
    lpSKey->symbolMode = 0;
    sk_init_mode(mode);
    sk_board_ptr_replace();
    setup_rw_sub(0);
    setup_rw_sub(8);
    setup_rw_moji();
    /* Put the cursor on the second key of the top row and clear the typing state. */
    lpSKey->col = 1;
    lpSKey->row = 0;
    sk_get_key_code();
    lpSKey->converting = 0;
    lpSKey->result = 0;
    lpSKey->symbolMode = 0;
    lpSKey->offGrid = 0;
    lpSKey->cursorShown = 1;
    lpSKey->blink = 0;
    lpSKey->kanaPos = 0;
    lpSKey->firstShown = 0;
    /* Start empty, or with the given text and the cursor after it. */
    if (text == 0) {
        lpSKey->textPos = 0;
        lpSKey->text[0] = 0;
        lpSKey->boxCount = -1;
    } else {
        strcpy(lpSKey->text, text);
        lpSKey->textPos = strlen(text);
    }
    /* Clear the key repeat, give typing to the pad, mark the keyboard open and set up converting. */
    sk_key_repeat(0, 0);
    sk_skb_exec();
    sk_kbd_act_exec();
    sk_conv_init(text);
    /* Clear the USB keyboard's state. */
    memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
}
#endif

/* The player pressed one of the palette keys on the top row. It switches to that palette (hiragana, katakana, letters,
   symbols, free keys, phrases), or does the switch the key stands for: full or half width, big or small. The input mode
   may bar the palette (palette_ng_sub2): then the refusal sound plays. The phrase palette first enters the letters
   typed. Runs when the player presses a palette key (SoftKeyboard_move) or the USB keyboard's palette keys
   (hk_kbd_input).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Code note: written in the old C style (the parameter's type after the brackets), as the original was.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbd_plt1_move(key) KbdKey *key; {
    if (palette_ng_sub2(key->ch.b[1], &lpSKey->mode, &lpSKey->board) != 0) {
        request_bank12_sound_by_event(5);
        return;
    }
    lpSKey->freeKeysFailed = 0;
    /* Allowed: note whether names' rules apply on the new board. */
    sk_set_yn_kigou_f();
    switch (key->ch.b[1]) {
    case SK_PALETTE_FREE:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        kbd_free_set();
        sk_set_etc_data();
        break;
    case KBD_MODE_SYMBOL:
        /* Symbols: also show the symbol list when it was open. */
        sk_disp_palette_set();
        sk_palette_cursor_set();
        if (lpSKey->symbolMode != 0) {
            sk_yn_kigou_func();
            sk_key_repeat(0, 0);
        }
        sk_set_etc_data();
        break;
    case SK_PALETTE_PHRASES:
        cmd_kakutei_all();
        /* fallthrough */
    case KBD_MODE_HIRAGANA:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    /* Code note: the same steps are written out again, as the original has them; sharing one case rebuilds a
       smaller program. */
    case KBD_MODE_KATAKANA:
    case KBD_MODE_ALNUM:
        sk_disp_palette_set();
        sk_palette_cursor_set();
        sk_set_etc_data();
        break;
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        sk_zen_han_chg();
        break;
    case KBD_SWITCH_SHIFT:
    case KBD_SWITCH_UNSHIFT:
        sk_daisyo_chg();
        break;
    }
    /* The key sound. */
    request_bank12_sound_by_event(1);
}

#ifndef VERSION_F2
/* Moves the key cursor with the pad's direction buttons (held keys repeat). On the keys it moves across and down,
   wrapping at the sides; Up past the top row or Down past the bottom row leaves the keys for the text line. On the text
   line Up and Down come back onto the keys, Left and Right move along the text. While converting, Up and Down step
   through the kanji candidates and Left and Right make the part being converted (a clause) shorter or longer; with the
   clause button held they move from clause to clause. The key grid is 21 cells across (columns 0 to 20).
   Runs every frame a direction button is pressed or repeats while the keyboard is open (SoftKeyboard_move).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void sk_cursor_mv(s32 keys, s32 held) {
    s8 cur = lpSKey->keyIdx;

    /* On the keys: move until the cursor reaches a different key (wide keys span cells). */
    if (lpSKey->offGrid == 0) {
        while (1) {
            if (keys & SK_PAD_LEFT) {
                if (lpSKey->col <= 0) {
                    lpSKey->col = 20;
                } else {
                    lpSKey->col--;
                }
            } else if (keys & SK_PAD_RIGHT) {
                lpSKey->col++;
                if (lpSKey->col > 20) {
                    lpSKey->col = 0;
                }
            }
            /* Up from the top row, or Down from the bottom row: leave the keys for the text line. */
            if (keys & SK_PAD_UP) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 0) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        return;
                    }
                    *p = *p - 1;
                }
            } else if (keys & SK_PAD_DOWN) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 3) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        return;
                    }
                    *p = *p + 1;
                }
            }
            sk_get_key_code();
            if (cur != lpSKey->keyIdx) {
                return;
            }
        }
    } else if (lpSKey->converting != 0) {
        /* Converting: move between candidates or clauses. */
        if (held & SK_PAD_CLAUSES) {
            if (keys & SK_PAD_LEFT) {
                cmd_prev_bun();
            } else if (keys & SK_PAD_RIGHT) {
                cmd_next_bun();
            }
        } else {
            if (keys & SK_PAD_RIGHT) {
                hk_key_r_cursor();
            } else if (keys & SK_PAD_LEFT) {
                hk_key_l_cursor();
            } else if (keys & SK_PAD_UP) {
                cmd_prev_kouho();
            } else if (keys & SK_PAD_DOWN) {
                cmd_next_kouho();
            }
        }
    } else {
        if (keys & SK_PAD_UP) {
            /* On the text line: Up goes back onto the bottom row of keys, Down onto the top row; Left and Right move
               along the text. */
            lpSKey->row = 3;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_DOWN) {
            lpSKey->row = 0;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_LEFT) {
            hk_key_l_cursor();
        } else if (keys & SK_PAD_RIGHT) {
            hk_key_r_cursor();
        }
    }
}
#else
/* Moves the key cursor with the pad's direction buttons, as File 1's does (on the keys, on the text line, between
   candidates). File 2's difference: while converting, the buttons move between candidates and clauses even when the
   cursor is on the keys. Runs every frame a direction button is pressed or repeats while the keyboard is open
   (SoftKeyboard_move).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Code note: the goto into the converting part and the breaks out of the key loop follow the original's own jumps;
   written another way the rebuilt code comes out in another order. The key grid is 21 cells across (columns 0 to
   20); moving past either edge wraps to the other.

   Games: File 2 only.
   Versions: Japanese. */
void sk_cursor_mv(s32 keys, s32 held) {
    s8 cur = lpSKey->keyIdx;

    if (lpSKey->offGrid == 0) {
        /* Converting: go to the candidate moves. */
        if (lpSKey->converting != 0) {
            goto conv;
        }
        /* On the keys: move until the cursor reaches a different key (wide keys span cells). */
        while (1) {
            if (keys & SK_PAD_LEFT) {
                if (lpSKey->col <= 0) {
                    lpSKey->col = 20;
                } else {
                    lpSKey->col--;
                }
            } else if (keys & SK_PAD_RIGHT) {
                lpSKey->col++;
                if (lpSKey->col > 20) {
                    lpSKey->col = 0;
                }
            }
            /* Up from the top row, or Down from the bottom row: leave the keys for the text line. */
            if (keys & SK_PAD_UP) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 0) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        break;
                    }
                    *p = *p - 1;
                }
            } else if (keys & SK_PAD_DOWN) {
                {
                    u8 *p = &lpSKey->row;

                    if (*p == 3) {
                        lpSKey->offGrid = 1;
                        lpSKey->blink = 0;
                        break;
                    }
                    *p = *p + 1;
                }
            }
            sk_get_key_code();
            if (cur != lpSKey->keyIdx) {
                break;
            }
        }
    } else if (lpSKey->converting != 0) {
        /* Converting: move between candidates or clauses. */
    conv:
        if (held & SK_PAD_CLAUSES) {
            if (keys & SK_PAD_LEFT) {
                cmd_prev_bun();
            } else if (keys & SK_PAD_RIGHT) {
                cmd_next_bun();
            }
        } else {
            if (keys & SK_PAD_RIGHT) {
                hk_key_r_cursor();
            } else if (keys & SK_PAD_LEFT) {
                hk_key_l_cursor();
            } else if (keys & SK_PAD_UP) {
                cmd_prev_kouho();
            } else if (keys & SK_PAD_DOWN) {
                cmd_next_kouho();
            }
        }
    } else {
        if (keys & SK_PAD_UP) {
            /* On the text line: Up goes back onto the bottom row of keys, Down onto the top row; Left and Right move
               along the text. */
            lpSKey->row = 3;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_DOWN) {
            lpSKey->row = 0;
            lpSKey->offGrid = 0;
            sk_get_key_code();
        } else if (keys & SK_PAD_LEFT) {
            hk_key_l_cursor();
        } else if (keys & SK_PAD_RIGHT) {
            hk_key_r_cursor();
        }
    }
}
#endif

/* Code note: the gotos below share one ending each (typing into the text, joining a mark, settling), as the
   original's code does; written as plain ifs the rebuilt code holds a second copy of each. */
#ifdef VERSION_F2
/* sk_moji_input: sk_ stands for soft keyboard, moji for text character.
   The player pressed a character key. On a half-width board it types one byte into the text. On a full-width board it
   types the character into the letters waiting to be converted, or joins a voicing mark to the kana before it. While
   converting, a voicing-mark key still joins its mark, and any other key enters the conversion. The full-width space
   goes into the text when nothing is typed and enters the conversion while converting; otherwise it is ignored. Names
   refuse the keys a name may not use (yn_mask_char_check); File 2 also refuses the percent sign (the font's letter
   0xE3) in input modes 1, 2 and 5. The refusal sound plays for a refused key, the typing sound for the others. Runs
   when the player presses a character key (sk_cmd_input).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   @bug sk_moji_input reads `added` without setting it when a voicing mark is joined or a key enters the conversion. The
   cursor blink then resets or not by whatever value happened to be left there. The same in both games.

   Games: File 2 only.
   Versions: Japanese. */
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;
    s8 marked = 0;
    u8 m;
    u8 *a = key;

    /* A name: refuse the keys names may not use. Else refuse the percent sign in modes 1, 2 and 5. */
    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank12_sound_by_event(5);
            return;
        }
    } else {
        m = lpSKey->inputMode;
        switch (m) {
        case 1:
        case 5:
        case 2:
            if (((KbdKey *)key)->glyph == 0xE3) {    /* the percent sign */
                request_bank12_sound_by_event(5);
                return;
            }
        }
    }
    /* Half width: enter any kana waiting, then type the byte into the text. */
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)((KbdKey *)key)->ch.b, 1);
        buf[1] = 0;
        if ((u8)lpSKey->kana[0] != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
        request_bank12_sound_by_event(6);
        goto done;
    }
    /* Full width: take the two-byte character. */
    strncpy(buf, (char *)((KbdKey *)key)->ch.b, 2);
    buf[2] = 0;
    /* The full-width space. */
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if (lpSKey->converting == 0) {
            if ((u8)lpSKey->kana[0] == 0) {
                goto text;
            }
            return;
        }
        goto settle;
    }
    /* On a kana board (or the free keys, when they failed to load): a voicing-mark key joins its mark to the kana
       before it. */
    m = lpSKey->board;
    if (m > 1U && m != KBD_SET_HALF_KATA) {
        if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
            goto mark;
        }
    } else {
mark:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case KBD_MARK_DAKUTEN:
            if (dakuten_ck(ten_moji) != 0) {
                marked = 1;
            }
            break;
        case KBD_MARK_HANDAKUTEN:
            if (dakuten_ck(maru_moji) != 0) {
                marked = 1;
            }
            break;
        }
    }
    /* No mark joined: while converting, enter the conversion; else add the character to the kana. */
    if (marked == 0) {
        if (lpSKey->converting != 0) {
settle:
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, 0x48);    /* File 2's longer limit */
            lpSKey->kanaPos = lpSKey->kanaPos + added;
        }
    }
    request_bank12_sound_by_event(6);
/* Restart the cursor blink after typing and note how many boxes the board shows. */
done:
    if (added != 0) {
        lpSKey->blink = 0;
    }
    lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
}
#else
/* sk_moji_input: sk_ stands for soft keyboard, moji for text character.
   The player pressed a character key. On a half-width board it types one byte into the text. On a full-width board it
   types the character into the letters waiting to be converted, or joins a voicing mark to the kana before it. While
   converting, a voicing-mark key still joins its mark, and any other key enters the conversion. The full-width space
   goes into the text when nothing is typed; otherwise it is ignored. Names refuse the keys a name may not use
   (yn_mask_char_check), with the refusal sound. Runs when the player presses a character key (sk_cmd_input).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   @bug sk_moji_input reads `added` without setting it when a voicing mark is joined or a key enters the conversion. The
   cursor blink then resets or not by whatever value happened to be left there. The same in both games.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void sk_moji_input(u8 *key) {
    char buf[4];
    s32 n;
    s32 added;
    s8 marked = 0;
    u8 m;
    u8 *a = key;

    /* A name: refuse the keys names may not use. */
    if (sk_yn_check() != 0) {
        if (yn_mask_char_check(a) != 0) {
            request_bank12_sound_by_event(5);
            return;
        }
    }
    /* Half width: enter any kana waiting, then type the byte into the text. */
    if (sk_zenkaku_ck() == 0) {
        strncpy(buf, (char *)((KbdKey *)key)->ch.b, 1);
        buf[1] = 0;
        if ((u8)lpSKey->kana[0] != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        }
text:
        added = kbd_insert(lpSKey->text, buf, lpSKey->textPos, lpSKey->maxLen);
        lpSKey->textPos = lpSKey->textPos + added;
        request_bank1_sound_no_owner(0, 0x40);
        goto done;
    }
    /* Full width: take the two-byte character. */
    strncpy(buf, (char *)((KbdKey *)key)->ch.b, 2);
    buf[2] = 0;
    /* The full-width space: into the text only when nothing waits. */
    if (strncmp(buf, lit_628_0036E5C0, 2) == 0) {
        if ((u8)lpSKey->kana[0] == 0) {
            goto text;
        }
        return;
    }
    /* On a kana board (or the free keys, when they failed to load): a voicing-mark key joins its mark to the kana
       before it. */
    m = lpSKey->board;
    if (m > 1U && m != KBD_SET_HALF_KATA) {
        if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
            goto mark;
        }
    } else {
mark:
        n = dakuten_ck_sub(key);
        switch (n) {
        case 0:
            break;
        case KBD_MARK_DAKUTEN:
            if (dakuten_ck(ten_moji) != 0) {
                marked = 1;
            }
            break;
        case KBD_MARK_HANDAKUTEN:
            if (dakuten_ck(maru_moji) != 0) {
                marked = 1;
            }
            break;
        }
    }
    /* No mark joined: while converting, enter the conversion; else add the character to the kana. */
    if (marked == 0) {
        if (lpSKey->converting != 0) {
            cmd_kakutei_all();
            sk_key_repeat(0, 0);
        } else {
            added = kbd_insert(lpSKey->kana, buf, lpSKey->kanaPos, KBD_LINE_WIDTH);
            lpSKey->kanaPos = lpSKey->kanaPos + added;
        }
    }
    request_bank1_sound_no_owner(0, 0x40);
/* Restart the cursor blink after typing and note how many boxes the board shows. */
done:
    if (added != 0) {
        lpSKey->blink = 0;
    }
    lpSKey->boxCount = lpSKey->layout->boxCount & 0x7F;
}
#endif

#ifdef VERSION_F2
/* Runs the keyboard for one frame while it is open. In: the pad buttons held and those newly pressed; out: where the
   text goes. Returns 1 when the player enters the text (copied to out), -1 when they cancel, 0 while the keyboard stays
   open. A chat line (SK_INPUT_CHAT) copies the text to out on Enter, clears it and stays open, returning 0; a cancel
   still returns -1.

   Step map: wait out the opening frames; the USB keyboard; the first pad press takes typing back from it; the
   direction buttons; the press button (by the key's kind); the other buttons; the answer.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed) {
    s32 k;
    s32 f;
    KbdKey *c;

    /* Count frames for the cursor blink and the wait after entering. */
    lpSKey->frame += 1;
    lpSKey->blink++;
    if (lpSKey->submitWait != 0) {
        lpSKey->submitWait -= 1;
    }
    /* The opening wait is over: type the USB key held as the keyboard opened. */
    if (*(s8 *)&kbd_wait_timer <= 0) {
        *(s8 *)&kbd_wait_timer = 0;
        if (*(s8 *)&kbd_replay_key != 0) {
            memset(&lpSKey->usbKey, 0, SK_USB_STATE_SIZE);
            lpSKey->usbNewKey = lpSKey->usbKey = *(s8 *)&kbd_replay_key;
            lpSKey->usbModsDown = lpSKey->usbMods = *(s8 *)&kbd_replay_mods;
            *(s8 *)&kbd_replay_mods = 0;
            *(s8 *)&kbd_replay_key = 0;
        }
    } else {
        /* Still waiting: take no buttons yet. */
        *(s8 *)&kbd_wait_timer -= 1;
        set_second_font_clut(0);
        return 0;
    }
    /* Read the USB keyboard, then the pad with key repeat. */
    HardKeyboard_move(out);
    k = sk_key_repeat(held, pressed);
    /* The pad was used after the USB keyboard: give typing back to the pad. */
    if (k != 0 && lpSKey->skbActive == 0) {
        sk_skb_exec();
        sk_key_repeat(0, 0);
        request_bank12_sound_by_event(1);
        set_second_font_clut(0);
        return 0;
    }
    /* Direction buttons: move the cursor, with the cursor sound. */
    if (k & SK_PAD_MOVES) {
        sk_cursor_mv(k, held);
        request_bank12_sound_by_event(0);
    }
    /* The press button: act on the key under the cursor (refused when there is none). */
    if (k & SK_PAD_PRESS) {
        f = lpSKey->converting;
        c = lpSKey->key;
        if (f == 0) {
            if (lpSKey->skbActive == 1 && lpSKey->offGrid == 1) {
                request_bank12_sound_by_event(5);
            } else if (c->ch.code == 0) {
                request_bank12_sound_by_event(5);
            } else {
                u8 t = c->ch.b[0];
                switch (t) {
                case 0:
                    break;
                case KBD_ACT_SWITCH:
                    /* A palette key. */
                    kbd_plt1_move(c);
                    break;
                case KBD_ACT_COMMAND:
                    /* Backspace, Convert or Enter. */
                    switch (c->ch.b[1]) {
                    case KBD_CMD_BACKSPACE:
                        sk_backspace(1);
                        break;
                    case KBD_CMD_CONVERT:
                        if (f != 0) {
                            sk_cmd_input();
                        } else {
                            handle_convert_key(c, f, c);
                        }
                        break;
                    case KBD_CMD_SUBMIT:
                        sk_speaking();
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    break;
                case KBD_ACT_PHRASE:
                    /* A fixed phrase. */
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case SK_KEY_FREE:
                    /* A free key: type its text. */
                    Softkey_free_1(lpSKey->text, &lpSKey->textPos, c->ch.b[1]);
                    break;
                default:    /* a character key */
                    /* Code note: shares its ending with the converting part below, as the original does. */
                    goto cmd;
                }
            }
        } else {
        /* A character key, or any key while converting. */
        cmd:
            sk_cmd_input(c);
            lpSKey->blink = 0;
        }
    } else {
        /* The other buttons: enter, delete, space, or (when not converting) palette, big/small and width. */
        if (pressed & SK_PAD_ENTER) {
            sk_speaking();
            request_bank12_sound_by_event(1);
        } else if (k & SK_PAD_BACKSPACE) {
            sk_backspace(0);
        } else if (pressed & SK_PAD_SPACE) {
            softkbd_key_space(1);
            request_bank12_sound_by_event(0);
        } else if (pressed & SK_PAD_ENTER2) {
            sk_speaking();
            request_bank12_sound_by_event(8);
        } else if (lpSKey->converting == 0) {
            if (k & SK_PAD_PALETTE) {
                sk_pltchange(0);
            } else if (k & SK_PAD_SMALL_KANA) {
                sk_daisyo_chg();
            } else if (k & SK_PAD_WIDTH) {
                sk_zen_han_chg();
            }
        }
    }
    /* Entered or cancelled: give the text; a chat line clears and stays open. */
    if (lpSKey->result != 0) {
        if (lpSKey->result == KBD_RESULT_SUBMIT) {
            strcpy(out, lpSKey->text);
        }
        if (lpSKey->inputMode == SK_INPUT_CHAT) {
            s8 *p;
            lpSKey->blink = 0;
            lpSKey->kanaPos = 0;
            lpSKey->firstShown = 0;
            lpSKey->textPos = 0;
            lpSKey->text[0] = 0;
            p = &lpSKey->result;
            if (*p != KBD_RESULT_CANCEL) {
                *p = 0;
                lpSKey->result = 0;
                sk_conv_init(out);
            }
        } else {
            sceUsbKbClearRbuf(0);
        }
    }
    set_second_font_clut(0);
    return lpSKey->result;
}
#else
/* Runs the keyboard for one frame while it is open. In: the pad buttons held and those newly pressed; out: where the
   text goes. Returns 1 when the player enters the text (copied to out), -1 when they cancel, 0 while the keyboard stays
   open. A chat line (SK_INPUT_CHAT) copies the text to out on Enter, clears it and stays open; it returns 0 after Enter
   and after a cancel alike.

   Step map: wait out the opening frames; the USB keyboard; the first pad press takes typing back from it; the
   direction buttons; the press button (by the key's kind); the other buttons; the answer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s8 SoftKeyboard_move(char *out, s32 held, s32 pressed) {
    s32 k;
    u8 f;
    KbdKey *c;

    /* Count frames for the cursor blink. */
    lpSKey->frame++;
    lpSKey->blink++;
    /* Wait out the opening frames before taking buttons. */
    if (kbd_wait_timer <= 0) {
        kbd_wait_timer = 0;
    } else {
        kbd_wait_timer--;
        return 0;
    }
    /* Read the USB keyboard, then the pad with key repeat. */
    HardKeyboard_move(out);
    k = sk_key_repeat(held, pressed);
    /* The pad was used after the USB keyboard: give typing back to the pad. */
    if (k != 0 && lpSKey->skbActive == 0) {
        sk_skb_exec();
        sk_key_repeat(0, 0);
        request_bank12_sound_by_event(1);
        return 0;
    }
    /* Direction buttons: move the cursor, with the cursor sound. */
    if (k & SK_PAD_MOVES) {
        sk_cursor_mv(k, held);
        request_bank12_sound_by_event(0);
    }
    /* The press button: act on the key under the cursor (refused when there is none). */
    if (k & SK_PAD_PRESS) {
        f = lpSKey->converting;
        c = lpSKey->key;
        if (f == 0) {
            if (c->ch.code == 0) {
                request_bank12_sound_by_event(5);
            } else {
                u8 t = c->ch.b[0];
                switch (t) {
                case 0:
                    break;
                case KBD_ACT_SWITCH:
                    /* A palette key. */
                    kbd_plt1_move(c, f, c);
                    break;
                case KBD_ACT_COMMAND:
                    /* Backspace, Convert or Enter. */
                    switch (c->ch.b[1]) {
                    case KBD_CMD_BACKSPACE:
                        sk_backspace(1);
                        break;
                    case KBD_CMD_CONVERT:
                        if (f != 0) {
                            /* Code note: called with no value written, as the original does; it still gets c. */
                            sk_cmd_input();
                        } else {
                            handle_convert_key(c, f, c);
                        }
                        break;
                    case KBD_CMD_SUBMIT:
                        sk_speaking();
                        request_bank12_sound_by_event(1);
                        break;
                    }
                    break;
                case KBD_ACT_PHRASE:
                    /* A fixed phrase. */
                    kbd_reibun_input_sub(t, f, c);
                    break;
                case SK_KEY_FREE:
                    /* A free key: type its text. */
                    Softkey_free_1(lpSKey->text, &lpSKey->textPos, c->ch.b[1]);
                    break;
                default:    /* a character key */
                    /* Code note: shares its ending with the converting part below, as the original does. */
                    goto cmd;
                }
            }
        } else {
        /* A character key, or any key while converting. */
        cmd:
            sk_cmd_input(c);
            lpSKey->blink = 0;
        }
    } else {
        /* The other buttons: enter, delete, space, or (when not converting) palette, big/small and width. */
        if (pressed & SK_PAD_ENTER) {
            sk_speaking();
            request_bank12_sound_by_event(1);
        } else if (k & SK_PAD_BACKSPACE) {
            sk_backspace(0);
        } else if (pressed & SK_PAD_SPACE) {
            hk_key_space(1);
            request_bank12_sound_by_event(0);
        } else if (pressed & SK_PAD_ENTER2) {
            sk_speaking();
            request_bank1_sound_no_owner(0, 0x40);
        } else if (lpSKey->converting == 0) {
            if (k & SK_PAD_PALETTE) {
                sk_pltchange(0);
            } else if (k & SK_PAD_SMALL_KANA) {
                sk_daisyo_chg();
            } else if (k & SK_PAD_WIDTH) {
                sk_zen_han_chg();
            }
        }
    }
    /* Entered or cancelled: give the text; a chat line clears and stays open. */
    if (lpSKey->result != 0) {
        if (lpSKey->result == KBD_RESULT_SUBMIT) {
            strcpy(out, lpSKey->text);
        }
        if (lpSKey->inputMode == SK_INPUT_CHAT) {
            lpSKey->result = 0;
            lpSKey->blink = 0;
            lpSKey->kanaPos = 0;
            lpSKey->firstShown = 0;
            lpSKey->textPos = 0;
            lpSKey->text[0] = 0;
            sk_conv_init(out);
        }
    }
    set_second_font_clut(0);
    return lpSKey->result;
}
#endif

void set_active_font_cursor_xy_second_entry(s16, s32);

/* Draws the kanji candidate box while converting: a framed box under the clause, three candidates (the picked one in
   colour) and "picked/total" under them. Runs each frame the keyboard draws.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbd_Disp_KouhoGun(f32 x, f32 y) {
    SkQuad rc;
    char buf[128];
    f32 sc;
    s16 i;
    f32 left;
    s32 v;
    f32 ten;
    s16 tx;

    if (lpSKey->converting != 0) {
        /* Place the box under the clause being converted (a scaled keyboard sets it further left). */
        sc = lpSKey->keyScale;
        if (sc != 1.0f) {
            ten = 10.0f;
            v = (s16)(ten * (f32)lpSKey->candCol - 28.0f);
        } else {
            ten = 10.0f;
            v = (s16)(ten * (f32)lpSKey->candCol - 7.0f);
        }
        rc.x0 = x + (f32)v * sc;
        rc.x1 = rc.x0 + 0xA2;
        rc.y0 = 20.0f + y;
        rc.y1 = rc.y0 + 0x56;
        /* The frame in the entry's colour, then a dark grey inside. */
        rc.color = lpSKey->kindConf->boxColor;
        Browser_EmitSolidRect(&rc, -0x19);
        rc.x0 = (f32)rc.x0 + 5.0f * lpSKey->keyScale;
        rc.x1 = (f32)rc.x1 - 5.0f * lpSKey->keyScale;
        rc.y0 += 5;
        rc.y1 -= 5;
        rc.color = 0xFF303030;
        Browser_EmitSolidRect(&rc, -0x19);
        set_font_glyph_sizes(0x12, 0x12);
        left = x + ten * (f32)lpSKey->candCol;
        set_second_font_clut(0);
        ui_draw_set_color(0);
        tx = (int)(ten + left);
        /* The three candidates on this page; the picked one in the highlight colour. */
        for (i = 0; i < 3; i++) {
            if (i != lpSKey->candIdx % 3) {
                set_second_font_clut(0);
                ui_draw_set_color(0);
            } else {
                set_second_font_clut(1);
                ui_draw_set_color(3);
            }
            set_active_font_cursor_xy_second_entry(tx, (s16)(26.0f + (20.0f * (f32)i + y)));
            set_active_font_draw_order_second_entry(-0x18);
            draw_formatted_default_font_text(fmt_text, (char *)kouhogun + i * CAND_LINE_SIZE);
        }
        set_second_font_clut(0);
        ui_draw_set_color(0);
        /* Then "n/total" under them. */
        sprintf(buf, fmt_page, lpSKey->candIdx + 1, lpSKey->candCount);
        set_active_font_cursor_xy_second_entry((int)(20.0f + left), (int)(80.0f + (3.0f + y)));
        set_active_font_draw_order_second_entry(-0x18);
        draw_formatted_default_font_text(buf);
    }
}
