/* FILE 2 ONLY | online > lobby > keyboard > soft_keyboard_steps_f2.c */
/* NETWK.BIN, File 2: small parts of the lobby's on-screen keyboard (the software keyboard, typed with the controller)
   and the USB keyboard: which keys it refuses, its space and Home keys, the half-width/full-width switch, opening the
   chat line for typing, and a few stand-ins that do nothing. Shift-JIS is the Japanese text code the game uses; a
   full-width character takes two bytes.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "netwk_widget.h"
#include "netwk_browser.h"
#include "netwk_f2.h"
#include "keyboard_functions.h"
#include "keyboard.h"
#include "sce.h"
#include "online_lobby_decls.h"
#include "online_lobby_menus_decls.h"
#include "online_lobby_keyboard_f2_decls.h"

/* Answers 1 for a key the keyboard will not type, else 0: on the first two boards (lpSKey->board 0 and 1, the kana
   boards) the keys drawn with eleven of the font's letter pictures (glyphs 0x98, 0x99, 0xA8, 0xB5 to 0xB9, 0xE0,
   0xE1, 0xF3; which characters they show is not worked out yet), and on every board the full-width space (the wide
   blank Japanese text uses, the two bytes 0x81 0x40, kept in D_005F16A0). s is the key's record: its glyph, then its
   character from byte 2. In a name, SoftKeyboard_IsKeyRefused asks it for each key every time the keyboard is drawn
   (to grey refused keys out), and sk_moji_input asks it for each key typed (f_sk.c calls it by Capcom's name,
   yn_mask_char_check).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 softkbd_char_refused(u8 *s) {
    char buf[4];
    s32 r;

    r = 0;
    if (lpSKey->board == 0 || lpSKey->board == 1) {
        switch (s[0]) {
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
    /* The key's two-byte character: refused when it is the full-width space. */
    strncpy(buf, (char *)s + 2, 2);
    buf[3] = 0;
    if (strncmp(buf, D_005F16A0, 2) == 0) {
        r = 1;
    }
    return r;
}

/* softkbd_stub_check_zero: softkbd stands for soft keyboard.
   Always answers 0: the check for input mode 15 refuses nothing here (what mode 15 is for is not yet worked out).
   SoftKeyboard_IsKeyRefused asks it for each key when that mode's keyboard is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 softkbd_stub_check_zero(void) {
    return 0;
}

/* softkbd_stub_minus_one: softkbd stands for soft keyboard.
   Always answers -1. Only a table of functions in NETWK.BIN points at it (api_func); nothing shows what -1 tells it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 softkbd_stub_minus_one(void) {
    return -1;
}

/* The space key (the pad's or the USB keyboard's): with nothing typed waiting for conversion it types a space (only
   when which is 0; a click plays while the on-screen keyboard shows); with letters waiting it starts converting them to
   kanji; while converting it picks the next choice of kanji, or the one before with Shift held.
   Runs when the player presses Space on the USB keyboard or the pad's space key (hk_kbd_input, SoftKeyboard_move).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void softkbd_key_space(s32 which) {
    if (lpSKey->converting == 0) {
        /* No kana waiting: a plain space. */
        if ((u8)lpSKey->kana[0] == 0) {
            if (which == 0) {
                sk_cmd_input(lpSKey->key);
                if (lpSKey->skbActive == 1) {
                    request_bank12_sound_by_event(1);
                }
            }
        } else {
            /* Kana waiting: start converting them. */
            handle_convert_key();
        }
    } else {
        /* Converting: step through the choices. */
        request_bank12_sound_by_event(0);
        if (hk_shift_key_ck() != 0) {
            cmd_prev_kouho();
        } else {
            cmd_next_kouho();
        }
    }
}

/* Sets *p to 0 when it is not 0 already (a helper for softkbd_key_home).
   Called by the Home key (softkbd_key_home).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline void clear_if_set(u16 *p) {
    if (*p != 0) {
        *p = 0;
    }
}

/* softkbd_key_home: softkbd stands for soft keyboard.
   The Home key: puts the cursor at the start of the letters waiting for conversion, or, with none waiting, at the start
   of the text. While converting, neither moves. The cursor's blink starts again and a click plays.
   Runs when the player presses Home on the USB keyboard (hk_kbd_input).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void softkbd_key_home(void) {
    if (lpSKey->converting == 0) {
        if ((u8)lpSKey->kana[0] != 0) {
            clear_if_set(&lpSKey->kanaPos);
        } else {
            clear_if_set(&lpSKey->textPos);
        }
    }
    lpSKey->blink = 0;
    request_bank12_sound_by_event(1);
}

/* Switches the keyboard between its half-width and full-width boards (sk_zen_han_chg). Runs for the width key.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void softkbd_switch_width(void) {
    sk_zen_han_chg();
}

/* softkbd_try_open: softkbd stands for soft keyboard.
   Opens the chat line for typing when the player starts to type (a typing key, or the controller's button 0x200,
   not yet tied to a named button; is_typing_key_pressed) and neither the chat line nor the chat window already has
   the keys. Answers 1 when it opened,
   else 0. Runs every frame on the lobby screens that have a chat line (PlazaMenu_StepChoose and others).
   Name: worked out from what it does (first given by the PAL server project's labels).
   Games: File 2 only.
   Versions: Japanese. */
s32 softkbd_try_open(void) {
    if (D_0062DE03[0] == 0 && gChatFocus[0] == 0 && is_typing_key_pressed() != 0) {
        /* Open the chat line: its "open" byte (D_0062DE03) set and its step (D_0062DE04) at 0, so run_chat_line sets
           it up next frame. */
        D_0062DE04[0] = 0;
        D_0062DE03[0] = 1;
        return 1;
    }
    return 0;
}

/* Always answers 0. File 2's member record pages ask it for a profile label where File 1 asks
   resolve_profile_label_record, and passes the 0 on as that label's text.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 unused_return_zero(void) {
    return 0;
}

/* Always answers 0 and types nothing: in File 2 a key on the free keys palette does nothing here. Runs for such a key
   (hk_kbd_input, SoftKeyboard_move).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
s32 Softkey_free_1(void) {
    return 0;
}

/* Reads which USB keyboard keys are down into the lobby's copy of the keyboard's state (D_0062DCE8, six bytes: the key,
   the new key, the modifier keys and their changes; hk_get_key_state). Runs every frame in the lobby (Lobby_RunFrame).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void UsbKbd_Poll(void) {
    hk_get_key_state((u8 *)D_0062DCE8);
}
