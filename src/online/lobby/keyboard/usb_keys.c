/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > keyboard > usb_keys.c */
/* The USB keyboard (the "hard keyboard", hk_ in the names, as against the on-screen "soft keyboard") in the lobby's
   text entry: reading it, and what each key does. Once a frame kbdExecServer reads the key and the modifier keys
   (Shift, Ctrl, Alt) that are down. The on-screen keyboard's step (SoftKeyboard_move) then runs HardKeyboard_move,
   which hands a newly pressed key to hk_kbd_input (keyboard/other_keys_and_romaji.c). That switch runs one function per
   key: Esc hk_key_esc, the space bar hk_key_space, Backspace hk_key_backspace, the dakuten and handakuten keys
   hk_key_dakuten and hk_key_handakuten, F1 to F4 hk_key_f1 to hk_key_f4, Home hk_key_home, Delete hk_key_delete; the
   other keys are in other_keys_and_romaji.c. hk_kanainp_chg switches between typing kana and typing romaji. File 2 has
   its own space bar and Home key (soft_keyboard_steps_f2.c).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release (it has no online play). */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#include "collection_f2.h"
#include "engine_controllers_and_keyboard_decls.h"


/* Reads the USB keyboard once a frame while the lobby's text entry is up: the key down and the modifier keys down, and
   which of them are new since last frame (a held key counts as new only once).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void kbdExecServer(void) {
    u8 *report;

    /* Once a frame: keep last frame's keys, then read the keyboard's report (byte 0 the modifiers, byte 2 the key). */
    if (lpSKey->polled == 0) {
        lpSKey->polled = 1;
        lpSKey->usbPrevKey = lpSKey->usbKey;
        lpSKey->usbPrevMods = lpSKey->usbMods;
        lpSKey->usbMods = 0;
        lpSKey->usbKey = 0;
        lpSKey->usbNewKey = 0;
        report = read_usb_keyboard();
        if (report != 0) {
            lpSKey->usbMods = report[0];
            lpSKey->usbKey = report[2];
            if (lpSKey->usbKey != 0 && lpSKey->usbKey != lpSKey->usbPrevKey) {
                lpSKey->usbNewKey = lpSKey->usbKey;
            }
            lpSKey->usbModsDown = lpSKey->usbMods & ~lpSKey->usbPrevMods;
        }
    }
}

/* Copies the USB keyboard's state for the lobby's menus, six bytes: the key down, last frame's and the new one, then
   the same three for the modifier keys. The lobby's menus call it (online_front_end_small.c).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_get_key_state(u8 *state) {
    state[0] = lpSKey->usbKey;
    state[1] = lpSKey->usbPrevKey;
    state[2] = lpSKey->usbNewKey;
    state[3] = lpSKey->usbMods;
    state[4] = lpSKey->usbPrevMods;
    state[5] = lpSKey->usbModsDown;
}

/* The on-screen keyboard's step for the USB keyboard: when a key other than last step's is down, runs what that key
   does (hk_kbd_input). It also sets its repeat value to 0x9E (158) then, and clears it once that value's top mark
   (0x80) is seen; nothing found so far reads it otherwise. Runs every frame while the keyboard is open
   (SoftKeyboard_move).

   Code note: the repeat value is cleared through a jump back from the end, as the original does. unused is
   SoftKeyboard_move's text, passed on to hk_kbd_input and used by neither; without it the rebuilt code does not
   match.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void HardKeyboard_move(char *unused) {
    u8 *repeat;

    lpSKey->stepKeyLast = lpSKey->stepKey;
    lpSKey->stepKey = lpSKey->usbKey;
    repeat = &lpSKey->repeat;
    if (*repeat & 0x80) {
        goto clear;
    }
check:
    if (lpSKey->stepKey != 0 && lpSKey->stepKey != lpSKey->stepKeyLast) {
        lpSKey->repeat = 0x9E;
        hk_kbd_input(unused);
    }
    return;
clear:
    *repeat = 0;
    goto check;
}

/* Answers nonzero while an Alt key is down; Alt with the katakana/hiragana key switches kana and romaji.
   Asked when the katakana/hiragana key is pressed (hk_key_kata_hira).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 hk_alt_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_ALT;
}

/* hk_shift_key_ck: hk_ stands for hard keyboard, ck for check.
   Answers nonzero while a Shift key is down; Shift with the space bar goes back a kanji choice.
   Asked by the USB keys that act differently with Shift (letters, arrows, Space, convert, the mode keys).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 hk_shift_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_SHIFT;
}

/* Answers nonzero while a Ctrl key is down; Ctrl with Backspace or Delete removes a whole part of the text.
   Asked by the arrow, Backspace and Delete keys, which act differently with Ctrl.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 hk_ctrl_key_ck(void) {
    return lpSKey->usbMods & USB_MOD_CTRL;
}

/* Answers 1 when the keys type kana, 0 when they type romaji (Latin letters turned into kana). Asked for each USB key
   typed and for the voicing-mark keys (hk_kbd_input_sub, hk_key_dakuten, hk_key_handakuten).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
u8 hk_kanainp_ck(void) {
    return lpSKey->kanaInput;
}

/* Switches between typing kana and typing romaji. Runs when the player presses Alt with the katakana/hiragana key.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_kanainp_chg(void) {
    lpSKey->kanaInput ^= 1;
}

/* Goes back to typing romaji. Runs when the player starts typing on the USB keyboard after the pad
   keyboard (sk_skb_kill).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_kanainp_clr(void) {
    lpSKey->kanaInput = 0;
}

/* The Esc key: stops choosing a kanji (and, for a symbol, drops what was typed), else drops the letters typed, else
   cancels the text entry; with the cancel sound. Runs when the player presses Esc.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_esc(void) {
    u8 *converting = &lpSKey->converting;

    /* Choosing a kanji: stop. */
    if (*converting != 0) {
        *converting = 0;
        lpSKey->blink = 0;
        lpSKey->offGrid = 0;
        if (lpSKey->symbolMode != 0) {
            lpSKey->kanaPos = 0;
            lpSKey->kana[0] = 0;
        }
    } else if ((u8)lpSKey->kana[0] != 0) {
        /* Letters typed but not entered: drop them. */
        lpSKey->blink = 0;
        lpSKey->kanaPos = 0;
        memset(lpSKey->kana, 0, 4);
    } else {
        /* Nothing to drop: leave the text entry. */
        lpSKey->result = KBD_RESULT_CANCEL;
    }
    request_bank12_sound_by_event(2);
}

/* The space bar: with nothing typed, types a space (only from the USB keyboard, not from the pad: sk_cmd_input types
   the USB key while the USB keyboard has the keyboard); with letters typed, starts turning them into kanji
   (handle_convert_key; in a name it enters them as typed instead); while choosing, goes to the next kanji choice, or
   with Shift to the one before. File 1 only: File 2's space bar is its own copy, softkbd_key_space. Runs when the
   player presses the space bar.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void hk_key_space(s32 fromPad) {
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] == 0) {
            if (fromPad == 0) {
                sk_cmd_input((u8 *)lpSKey->key);
                request_bank12_sound_by_event(1);
            }
        } else {
            handle_convert_key();
        }
    } else {
        request_bank12_sound_by_event(0);
        if (hk_shift_key_ck() != 0) {
            cmd_prev_kouho();
        } else {
            cmd_next_kouho();
        }
    }
}

/* hk_key_backspace: hk_ stands for hard keyboard.
   The Backspace key: removes the letter before the cursor; with Ctrl, everything before it. Runs when the player
   presses Backspace.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_backspace(void) {
    u16 *cursor;
    char *text;

    if (lpSKey->converting != 0 || hk_ctrl_key_ck() == 0) {
        sk_backspace(1);
        return;
    }
    /* Ctrl: clear before the cursor in the letters being typed, or else in the text. */
    text = lpSKey->kana;
    if (*(u8 *)text != 0) {
        cursor = &lpSKey->kanaPos;
        *cursor = *cursor - backspace_all(text, *cursor);
    } else {
        cursor = &lpSKey->textPos;
        *cursor = *cursor - backspace_all(lpSKey->text, *cursor);
    }
    request_bank12_sound_by_event(1);
}

/* hk_key_dakuten: hk_ stands for hard keyboard, dakuten for voicing mark.
   The dakuten key (゛, the voicing mark): when the keys type kana, joins the mark to the kana before the cursor
   (cmd_dakuten); else types the key's own letter (sk_cmd_input types the USB key). Nothing while choosing a kanji. Runs
   when the player presses the key.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_dakuten(void) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    /* no voiced marks on the US and PAL discs */
    if (lpSKey->converting == 0) {
        if (!hk_kanainp_ck()) {
            sk_cmd_input((u8 *)lpSKey->key);
        }
    }
#else
    if (lpSKey->converting == 0) {
        if (hk_kanainp_ck()) {
            cmd_dakuten();
            return;
        }
        sk_cmd_input((u8 *)lpSKey->key);
    }
#endif
}

/* hk_key_handakuten: hk_ stands for hard keyboard, handakuten for half-voicing mark.
   The handakuten key (゜, the p-sound mark): when the keys type kana, joins the mark to the kana before the cursor
   (cmd_handakuten); else types the key's own letter. Nothing while choosing a kanji. Runs when the player presses the
   key.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_handakuten(void) {
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    /* no voiced marks on the US and PAL discs */
    if (lpSKey->converting == 0) {
        if (!hk_kanainp_ck()) {
            sk_cmd_input((u8 *)lpSKey->key);
        }
    }
#else
    if (lpSKey->converting == 0) {
        if (hk_kanainp_ck()) {
            cmd_handakuten();
            return;
        }
        sk_cmd_input((u8 *)lpSKey->key);
    }
#endif
}

/* The F1 key: the on-screen keyboard's next page of letters; sound 5 instead while choosing a kanji. Runs when the
   player presses F1.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_f1(void) {
    if (lpSKey->converting == 0) {
        sk_pltchange(0);
    } else {
        request_bank12_sound_by_event(5);
    }
}

/* The F2 key: the on-screen keyboard's page before; sound 5 instead while choosing a kanji. Runs when the player
   presses F2.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_f2(void) {
    if (lpSKey->converting == 0) {
        sk_pltchange(1);
    } else {
        request_bank12_sound_by_event(5);
    }
}

/* hk_key_f3: hk_ stands for hard keyboard.
   The F3 key: goes to the free-key page when this kind of entry has one and the input mode allows it, with the confirm
   sound; else sound 5. Runs when the player presses F3.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_f3(void) {
    s32 se = 5;

    if (lpSKey->converting == 0 && lpSKey->kindConf->freeSet != 0) {
        /* Allowed: set the page up and show it. */
        if (palette_ng_sub(SK_PALETTE_FREE, &lpSKey->mode, &lpSKey->board) == 0) {
            kbd_free_set();
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            lpSKey->freeKeysFailed = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* hk_key_f4: hk_ stands for hard keyboard.
   The F4 key: goes to the fixed-phrase page in the same way, first entering what is typed. Runs when the player presses
   F4.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_f4(void) {
    s32 se = 5;

    if (lpSKey->converting == 0 && lpSKey->kindConf->phraseSet != 0) {
        /* Allowed: enter what is typed, then set the page up and show it. */
        if (palette_ng_sub(SK_PALETTE_PHRASES, &lpSKey->mode, &lpSKey->board) == 0) {
            cmd_kakutei_all();
            lpSKey->freeKeysFailed = 0;
            sk_disp_palette_set();
            sk_palette_cursor_set();
            sk_set_etc_data();
            sk_set_yn_kigou_f();
            se = 1;
        } else {
            lpSKey->freeKeysFailed = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* hk_key_home: hk_ stands for hard keyboard.
   The Home key, while letters are typed: puts the cursor at the start, with the confirm sound (sound 5 when there is
   nothing to do). Runs when the player presses Home. File 2 has its own (softkbd_key_home).
   @bug File 1's Home moves the text's cursor, not the letters' cursor, and only while letters are typed.
   File 2's Home (softkbd_key_home) moves the letters' cursor then, and the text's cursor otherwise.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void hk_key_home(void) {
    s32 se = 5;
    u16 *cursor;

    if (lpSKey->converting == 0 && (u8)lpSKey->kana[0] != 0) {
        cursor = &lpSKey->textPos;
        if (*cursor != 0) {
            *cursor = 0;
            se = 1;
            lpSKey->blink = 0;
        }
    }
    request_bank12_sound_by_event(se);
}

/* hk_key_delete: hk_ stands for hard keyboard.
   The Delete key: removes the letter at the cursor; with Ctrl, everything from there on. Sound 5 instead while choosing
   a kanji. Runs when the player presses Delete.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void hk_key_delete(void) {
    s32 se = 5;

    if (lpSKey->converting == 0) {
        se = 1;
        if (hk_ctrl_key_ck() == 0) {
            cmd_delete();
        } else if ((u8)lpSKey->kana[0] != 0) {
            delete_all(lpSKey->kana, lpSKey->kanaPos);
        } else {
            delete_all(lpSKey->text, lpSKey->textPos);
        }
    }
    request_bank12_sound_by_event(se);
}
