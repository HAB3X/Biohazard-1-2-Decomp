/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > keyboard > palettes_and_boards.c */
/* The on-screen keyboard's palettes and boards, and its Enter and Backspace.
   A palette (SoftKeyboard.mode) is a group of boards: kana, alphabet, symbols, the free keys and the fixed phrases.
   sk_pltchange steps to the next palette the input mode allows (palette_ng_sub says which), sk_zen_han_chg swaps a
   board for its full-width or half-width twin and sk_board_ptr_replace picks the layout shown, with the special
   layouts names use. sk_speaking is Enter and sk_backspace is Backspace, for the pad and the USB keyboard alike.
   kbdExecServer_flag_clear lets the USB keyboard be read again each frame; yn_mask_char_check (and File 2's
   SoftKeyboard_IsKeyRefused) say which keys a name or an input mode refuses.
   Names: Capcom's, from Monster Hunter's symbol list, where the same functions come in the same order. The code was
   first written from Monster Hunter's decomp (mh1-xbox, MIT licence: LICENSES/borrowed-mh1.txt), src/main/sk/f_sk.c.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#include "sce.h"
#include "palettes_and_boards_decls.h"

/* Enter on the fixed-phrase palette (reibun, Capcom's word for example phrases): types the phrase under the cursor,
   unless the cursor is on the palette's own row (where its palette key sits: palette_set_tbl). Runs when the player
   presses Enter on the fixed-phrase palette. Name: from Monster Hunter 1's symbol table (the same functions in the same
   order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbd_reibun_input_sub() {
    u8 row = lpSKey->row;

    if (row != palette_set_tbl[SK_PALETTE_PHRASES * 2 + 1]) {
        sk_set_etc_data(row);
        sk_reibun_input();
    }
}

/* Code note: it is "static" (only this file can call it) and reads the twin twice, once as a whole number (what it
   answers) and once as one byte (to test its bar), as the original does. */
/* sk_zen_han_check: sk_ stands for soft keyboard, zen for full-width, han for half-width.
   The full-width or half-width twin of a board, or -1 when it has none or the input mode bars it. Name: from Monster
   Hunter 1's symbol table (the same functions in the same order).
   Called when the player switches boards on the on-screen keyboard.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static s8 sk_zen_han_check(u8 board) {
    int twin = han_zen_tbl_671[board];
    s8 twin8 = twin;

    if (twin >= 0 && !(lpSKey->barredBoards & KBD_SET_BIT(twin8))) {
        return twin;
    }
    return -1;
}

/* Code note: written in the old C style (the parameter's type after the brackets), with each case's settings in the
   original's order and its tests nested as the original has them, so the rebuilt program comes out byte for byte the
   same. */
/* Switches to palette pal (KBD_MODE_*) if the input mode allows one of its boards: the palette's own, then those
   tied to it (its small or lower-case board, pal | 8; its half-width board, pal + 5; its half-width small board,
   pal + 13; or the digit board); *palette gets pal and *board that board, and 0 comes
   back. 0 at once when pal is already shown; 1 when no board is allowed. The free-key and phrase palettes also need the
   entry kind to have texts for them. Runs when the keyboard changes palette. Name: from Monster Hunter 1's symbol table
   (the same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 palette_ng_sub(pal, palette, board)
u8 pal;
u8 *palette;
u8 *board; {
    u8 dummy;
    u8 b;
    u8 d;
    u8 a;
    u8 c;

    if (palette == 0) {
        palette = &dummy;
    } else if (pal == *palette) {
        return 0;
    }
    if (board == 0) {
        board = &dummy;
    }
#ifdef VERSION_F2
    c = pal;
#endif
    switch (pal) {
    case KBD_MODE_HIRAGANA:
        b = pal;
        d = pal;
#ifndef VERSION_F2
        c = pal;
#endif
        a = pal | 8;
        break;
    case KBD_MODE_KATAKANA:
        d = b = pal + 5;
        a = pal | 8;
        c = pal + 13;
        break;
    case KBD_MODE_ALNUM:
#ifdef VERSION_F2
        /* File 2: the letters palette opens on the small full-width letters */
        pal = KBD_SET_WIDE_LOWER;
        b = KBD_SET_ASCII_LOWER;
        d = KBD_SET_DIGIT;
        a = KBD_SET_WIDE_UPPER;
        c = KBD_SET_ASCII_UPPER;
#else
        b = pal + 5;
        d = KBD_SET_DIGIT;
        a = pal | 8;
        c = pal + 13;
#endif
        break;
    case KBD_MODE_SYMBOL:
        a = pal;
        d = b = pal + 8;
#ifndef VERSION_F2
        c = pal;
#endif
        break;
    case SK_PALETTE_FREE:
        if (lpSKey->kindConf->freeSet == 0) {
            return 1;
        }
        goto plain;
    case SK_PALETTE_PHRASES:
        if (lpSKey->kindConf->phraseSet == 0) {
            return 1;
        }
    default:
    plain:
        c = pal;
        b = d = a = c;
        break;
    }
    if (lpSKey->barredBoards & (1 << pal)) {
        if (lpSKey->barredBoards & (1 << a)) {
            if (lpSKey->barredBoards & (1 << b)) {
                if (lpSKey->barredBoards & (1 << c)) {
                    if (lpSKey->barredBoards & (1 << d)) {
                        goto barred;
                    }
                    *palette = pal;
                    *board = d;
                    return 0;
                }
                *palette = pal;
                *board = c;
                return 0;
            }
            *palette = pal;
            *board = b;
            return 0;
        }
        *palette = pal;
        *board = a;
        return 0;
    }
    *palette = pal;
    *board = pal;
    return 0;
barred:
    return 1;
}

/* A palette key's switch: for a palette (KBD_MODE_*, 0 to 5) it makes the switch through palette_ng_sub, writing
   *palette and *board. For a board switch it only says whether it may be made: the width switch (KBD_SWITCH_TO_HALF,
   _TO_FULL) or big and small (KBD_SWITCH_SHIFT, _UNSHIFT), each when the board (*board, or the board shown) has that
   twin. 0: made or allowed; 1: refused.
   Called when the player switches palettes or boards on the on-screen keyboard, and every frame it is drawn (to grey
   out the switch keys that are refused).
   Code note: written in the old C style (the parameters' types after the brackets), as the original was: its
   callers pass it different kinds of value.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
int palette_ng_sub2(p, palette, board)
int p;
u8 *palette;
u8 *board; {
    u8 cur;
    u8 q = p;

    if (q < KBD_SWITCH_TO_HALF) {
        return palette_ng_sub(p, palette, board);
    }
    if (board == 0) {
        cur = lpSKey->board;
    } else {
        cur = *board;
    }
    switch (q) {
#ifdef VERSION_F1_US
    /* US File 1 has no width switch (SLUS_207.65 0x5828D0). */
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        break;
#else
    case KBD_SWITCH_TO_HALF:
    case KBD_SWITCH_TO_FULL:
        if (sk_zen_han_check(cur) >= 0) {
            return 0;
        }
        break;
#endif
    case KBD_SWITCH_SHIFT:
        if (sk_daisyo_check(cur) >= 0 && !(lpSKey->board & KBD_SET_SHIFTED)) {
            return 0;
        }
        break;
    case KBD_SWITCH_UNSHIFT:
        if (sk_daisyo_check(cur) >= 0 && (lpSKey->board & KBD_SET_SHIFTED)) {
            return 0;
        }
        break;
    }
    return 1;
}

#ifdef VERSION_F2
/* Enter: enters the letters typed, or, with none, enters the text and closes the keyboard; not while the keyboard
   holds Enter back (submitWait). A chat line stays open: SoftKeyboard_move clears the text. Runs when the player
   presses Enter (the pad's or the USB keyboard's). Name: from Monster Hunter 1's symbol table (the same functions in
   the same order).

   How the games differ: File 2's copy plays the confirm sound, and refuses Enter (sound 5) while the keyboard holds it
   back; File 1's plays no sound and never holds it.

   Games: File 2 only.
   Versions: Japanese. */
void sk_speaking(void) {
    SoftKeyboard *k = lpSKey;
    s32 *hold;

    if ((u8)k->kana[0] != 0) {
        cmd_kakutei_all();
        request_bank12_sound_by_event(1);
        return;
    }
    hold = &k->submitWait;
    if (*hold != 0) {
        if (*hold < 0) {
            *hold = 0;
        } else {
            request_bank12_sound_by_event(5);
            return;
        }
    }
    lpSKey->result = KBD_RESULT_SUBMIT;
    request_bank12_sound_by_event(1);
}
#else
/* Enter: enters the letters typed, or, with none, enters the text and closes the keyboard (a chat line stays open:
   SoftKeyboard_move clears the text). Runs when the player presses Enter (the pad's or the USB keyboard's). Name: from
   Monster Hunter 1's symbol table (the same functions in the same order).

   How the games differ: File 2's copy plays sounds and can hold Enter back (see above).

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void sk_speaking(void) {
    SoftKeyboard *k = lpSKey;

    if ((u8)k->kana[0] != 0) {
        cmd_kakutei_all();
    } else {
        k->result = KBD_RESULT_SUBMIT;
    }
}
#endif

/* sk_zen_han_chg: sk_ stands for soft keyboard, zen for full-width, han for half-width, chg for change.
   Switches the board to its full-width or half-width twin, keeping the cursor where it is, and enters the letters
   typed (cmd_kakutei_all); the refusal sound when it has no twin. Runs when the player presses the full-width /
   half-width key. Name: from Monster Hunter 1's symbol table (the same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_zen_han_chg(void) {
    s32 se = 5;
    s8 twin = sk_zen_han_check(lpSKey->board);

    if (twin >= 0) {
        u8 col = lpSKey->col;
        u8 row = lpSKey->row;

        lpSKey->board = twin;
        sk_disp_palette_set();
        sk_palette_cursor_set();
        cmd_kakutei_all();
        sk_set_etc_data();
        sk_set_yn_kigou_f();
        lpSKey->col = col;
        lpSKey->row = row;
        se = 1;
    }
    request_bank12_sound_by_event(se);
}

/* Code note, match: the original was built at optimization level 4 for this function (the #pragma lines);
   n is kept as a whole number, and the goto shares the ending (show the cursor, play the sound) between the two
   branches, as the original does. */
#pragma push
#pragma optimization_level 4
/* sk_backspace: sk_ stands for soft keyboard.
   Backspace: while converting, stops converting; else removes the character before the cursor, of the letters typed
   or of the text. With both empty it enters the text and closes the keyboard, except in the input modes that keep it
   open. Runs when the player presses Backspace (the pad's or the USB keyboard's). Name: from Monster Hunter 1's symbol
   table (the same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_backspace(s32 unused) {
    s32 n;
    s32 len;
    u8 *s;
    u8 *t;

    /* Nothing typed and nothing in the text: enter the (empty) text and close, unless the input mode keeps the keyboard
       open. */
    if (lpSKey->inputMode != SK_INPUT_KEEP_OPEN1 && lpSKey->inputMode != SK_INPUT_KEEP_OPEN2
        && (u8)lpSKey->kana[0] == 0 && (u8)lpSKey->text[0] == 0) {
        lpSKey->result = KBD_RESULT_SUBMIT;
        request_bank12_sound_by_event(2);
        return;
    }
    /* Not converting: remove the letter before the cursor. */
    if (lpSKey->converting == 0) {
        s = (u8 *)lpSKey->kana;
        /* From the letters typed (kana: two bytes a letter). */
        if ((u8)lpSKey->kana[0] != 0) {
            n = lpSKey->kanaPos;
            if (n != 0) {
                t = s + n;
                t[-F1_US(2, 1)] = 0;
                strcat((char *)s, (char *)t);
                lpSKey->kanaPos -= F1_US(2, 1);
                if (lpSKey->kanaPos == 0) {
                    sk_key_repeat(0, 0);
                }
                goto done;
            }
        } else {
#ifdef VERSION_F1_US
            s = (u8 *)lpSKey->text;
            n = lpSKey->textPos;
#else
            /* Else from the text (a letter is one or two bytes: sk_letlenB). */
            n = lpSKey->textPos;
            s = (u8 *)lpSKey->text;
#endif
            if (n != 0) {
#ifdef VERSION_F1_US
                t = s + n;
                t[-1] = 0;
                strcat((char *)s, (char *)t);
                lpSKey->textPos = lpSKey->textPos - 1;
#else
                len = sk_letlenB(s, n);
                t = s + n;
                t[-len] = 0;
                strcat((char *)s, (char *)t);
                lpSKey->textPos = lpSKey->textPos - len;
#endif
                if (lpSKey->textPos == 0) {
                    sk_key_repeat(0, 0);
                }
            done:
                lpSKey->blink = 0;
                request_bank12_sound_by_event(0);
            }
        }
    } else {
        /* Converting (turning typed sounds into kanji): stop it. */
        lpSKey->converting = 0;
        lpSKey->blink = 0;
        lpSKey->offGrid = 0;
        if (lpSKey->symbolMode != 0) {
            lpSKey->kanaPos = 0;
            lpSKey->kana[0] = 0;
        }
        request_bank12_sound_by_event(0);
    }
}
#pragma pop

/* sk_pltchange: sk_ stands for soft keyboard, pltchange for change palette.
   Steps to the next palette (back: the one before) of the four the pad cycles through that the input mode allows;
   sound 5 when none is. Runs when the player presses the palette key. Name: from Monster Hunter 1's symbol table (the
   same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_pltchange(s32 back) {
    s32 tries = 0;
    s32 ok = 0;
    u8 board;
    s8 p;
    u8 palette;

    palette = lpSKey->mode;
    p = palette;
    board = lpSKey->board;

    /* Try the next palette (or the one before), round the four, until one the input mode allows. */
    while (tries < 4) {
        if (back != 0) {
            p--;
        } else {
            p++;
        }
        p = (p + 4) % 4;
        if (palette_ng_sub((u8)p, &lpSKey->mode, &lpSKey->board) == 0) {
            ok = 1;
            break;
        }
        tries++;
    }
    /* None allowed: stay, with the refusal sound (5); else the confirm sound (1). */
    if (ok == 0) {
        lpSKey->board = board;
        lpSKey->mode = palette;
        request_bank12_sound_by_event(5);
    } else {
        lpSKey->freeKeysFailed = 0;
        request_bank12_sound_by_event(1);
    }
    /* Set the new board up: its free keys, how it is shown, the cursor and its data. */
    if (lpSKey->board == KBD_SET_PHRASE1) {
        kbd_free_set();
    }
    sk_disp_palette_set();
    sk_palette_cursor_set();
    sk_set_etc_data();
    sk_set_yn_kigou_f();
    if (lpSKey->symbolMode != 0) {
        handle_convert_key();
        sk_key_repeat(0, 0);
    }
}

/* Code note: the twin is read twice, once as a whole number and once as one byte, as in sk_zen_han_check. */
/* sk_daisyo_check: sk_ stands for soft keyboard, daisyo for big and small.
   The twin of a board in big and small (daisyo, Capcom's word for big and small): small or big kana, or small letters
   or capitals (KBD_SET_SHIFTED); -1 when it has none or the input mode bars it. Name: from Monster Hunter 1's symbol
   table (the same functions in the same order).
   Called when the player switches boards on the on-screen keyboard.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 sk_daisyo_check(u8 board) {
    int twin = daisyo_tbl_1423[board];
    s8 twin8 = twin;

    if (twin >= 0 && !(lpSKey->barredBoards & KBD_SET_BIT(twin8))) {
        return twin;
    }
    return -1;
}

/* Picks the layout shown for the board: names (SK_INPUT_NAME_*) and input modes SK_INPUT_CAPITALS and SK_INPUT_DIAL
   have layouts of their own; in a name the full-width symbol board becomes the half-width one. (A free-key palette with
   freeKeysFailed set would show the first layout, but nothing in Outbreak sets it.) Runs whenever the board changes.
   Name: from Monster Hunter 1's symbol table (the same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sk_board_ptr_replace(void) {
    u8 mode = lpSKey->inputMode;
    u8 board;

    /* By the input mode: a dial number, a name, capitals only, or the board's own layout. */
    switch (mode) {
    case SK_INPUT_DIAL:
        lpSKey->layout = &board_tbl[KBD_LAYOUT_ASCII_UPPER2];
        break;
    case SK_INPUT_NAME_FIRST:
        /* A name: its own layouts for the letter boards; the full-width symbol board becomes the half-width one. */
    case SK_INPUT_NAME_FIRST + 1:
    case SK_INPUT_NAME_LAST:
        board = lpSKey->board;
        switch (board) {
        case KBD_SET_WIDE_UPPER:
            lpSKey->layout = &board_tbl[KBD_LAYOUT_WIDE_UPPER_NOSYM];
            break;
        case KBD_SET_WIDE_LOWER:
            lpSKey->layout = &board_tbl[KBD_LAYOUT_WIDE_LOWER_NOSYM];
            break;
        case KBD_SET_ASCII_UPPER:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_ASCII_UPPER];
            break;
        case KBD_SET_ASCII_LOWER:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_ASCII_LOWER];
            break;
        case KBD_SET_SYMBOL:
            lpSKey->board = KBD_SET_HALF_SYMBOL;
            /* fallthrough */
        case KBD_SET_HALF_SYMBOL:
            lpSKey->layout = &board_tbl[SK_LAYOUT_NAME_SYMBOLS];
            break;
        default:
            lpSKey->layout = &board_tbl[board];
            break;
        }
        break;
    case SK_INPUT_CAPITALS:
        lpSKey->layout = &board_tbl[SK_LAYOUT_CAPITALS];
        break;
    default:
        lpSKey->layout = &board_tbl[lpSKey->board];
        break;
    }
    /* A free-key palette whose keys failed shows the first layout. */
    if (lpSKey->mode == SK_PALETTE_FREE && (lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED)) {
#ifdef VERSION_F1_US
        lpSKey->layout = &board_tbl[7];     /* US File 1 (SLUS_207.65 0x582B90) */
#else
        lpSKey->layout = &board_tbl[0];
#endif
    }
}

/* Going to the free-key palette: enters the letters typed, then asks Softkey_free_0 for the free keys. In Outbreak
   that is an empty stub that returns 0, so no free keys are made and freeKeysFailed is never set. Name: from Monster
   Hunter 1's symbol table (the same functions in the same order).
   Called when the player goes to the free-key palette.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbd_free_set(void) {
    cmd_kakutei_all();
    if (Softkey_free_0(lpSKey->text, &lpSKey->textPos) < 0) {
        lpSKey->freeKeysFailed |= SK_FREE_KEYS_FAILED;
    }
}

/* Lets kbdExecServer read the USB keyboard again: clears the mark that says it has read the keyboard this frame
   (softkeyboard.polled). The front end runs it once a frame. Name:
   from Monster Hunter 1's symbol table (the same functions in the same order).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbdExecServer_flag_clear(void) {
    softkeyboard.polled = 0;
}

/* True for a key a name may not use (sk_moji_input asks while a name is typed): on the hiragana and katakana boards,
   the keys drawn with eleven of the font's letter pictures (glyphs: the key's picture number, KbdKey.glyph, is 0x98,
   0x99, 0xA8, 0xB5 to 0xB9, 0xE0, 0xE1 or 0xF3). Which characters those pictures show is not yet worked out. Runs
   for each key typed in a name. Name: from Monster Hunter 1's
   symbol table (the same functions in the same order).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 yn_mask_char_check(u8 *key) {
    s32 r = 0;
    u8 board = lpSKey->board;

    if (board == KBD_SET_HIRA || board == KBD_SET_KATA) {
        switch (*key) {
        case 0x98:
        case 0x99:
        case 0xA8:
        case 0xB5:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
        case 0xE0:
        case 0xE1:
        case 0xF3:
            r = 1;
            break;
        }
    }
    return r;
}
#if defined(VERSION_F2) || defined(VERSION_F1_US)
s32 softkbd_stub_check_zero(KbdKey *key);

/* SoftKeyboard_IsKeyRefused: says whether a key of the on-screen keyboard cannot be used right now.

   What the player sees: the on-screen keyboard (for typing names, chat and passwords with the controller) greys
   out the keys that the box being typed in will not take.
   When the game runs it: for each key, every time the keyboard is drawn (DispSoftkeyboard).
   In: key, one key of the board that is showing. The keyboard has several boards of keys (Capcom's code calls
   them "palettes": letters, hiragana, katakana, symbols...) and keys that switch between them.
   Out: 1 when the key is refused (drawn greyed out), 0 when it can be pressed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 SoftKeyboard_IsKeyRefused(KbdKey *key) {
    s32 r = 0;

    if (key->ch.code == 0) {
        /* An empty place on the board: no key. */
        r = 1;
    } else if (key->ch.b[0] == KBD_ACT_SWITCH) {
        /* A key that switches to another board: refused when the box being typed in bars that board. */
        if (palette_ng_sub2(key->ch.b[1], 0, 0) != 0) {
            r = 1;
        }
    } else if (sk_yn_check() == 1) {
        /* Typing a name for the network settings: the "convert" key (which turns typed sounds into kanji) is
           refused, and so is every letter such a name may not hold (softkbd_char_refused). */
        if (key->ch.b[0] == KBD_ACT_COMMAND && key->ch.b[1] == KBD_CMD_CONVERT) {
            r = 1;
        } else if (softkbd_char_refused(key) != 0) {
            r = 1;
        }
    } else {
        /* Any other box: it goes by the box's input mode. Mode 15 asks softkbd_stub_check_zero (which refuses
           nothing in this game). Modes 1, 2 and 5 refuse the percent sign (letter picture 0xE3). What each mode
           number is for is not known yet. */
        switch (lpSKey->inputMode) {
        case 15:
            if (softkbd_stub_check_zero(key) != 0) {
                r = 1;
            }
            break;
        case 1:
        case 5:
        case 2:
            if (key->glyph == 0xE3) {   /* the percent sign */
                r = 1;
            }
            break;
        }
    }
    return r;
}
#endif
