/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > keyboard > kbd.c */
/* Small parts of the lobby's on-screen keyboard (where the player types chat and names): the key under the cursor, the
   size of a Japanese character, making letters full width, the two voicing mark keys, and opening the kana-to-kanji
   dictionary.

   Japanese text here is Shift JIS: a character is one byte, or two when its first byte is 0x80 to 0x9F or 0xE0 to 0xFF.
   sk_letlenB and sk_letlenU tell the two apart, so the cursor and the delete key move by whole characters. Names:
   Capcom's (Monster Hunter's symbol list). The code was first written from Monster Hunter 2's decomp (mh2-decomp, CC0),
   src/sub_main/kbd.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#include "sce.h"
#include "access_ask_kana_kanji_decls.h"

/* Code note, match: the original was built at optimization level 4 for these functions (the #pragma line). */
#pragma optimization_level 4


/* Finds the key under the keyboard's cursor: reads its number from the keyboard layout's grid (4 rows to a column, at
   column * 4 + row) and notes the key, where its cursor is drawn and its extra entry (keys 12 and on, 16 bytes each).
   Answers the key's number. Runs whenever the cursor moves or the keyboard opens.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s8 sk_get_key_code() {
    KbdLayout *layout;

    /* Code note: the grid is read as plain bytes, column first (4 rows a column), as the original does; reading it
       as a table rebuilds different code. */
    lpSKey->keyIdx = *(s8 *)((u8 *)lpSKey->layout->grid + ((lpSKey->col << 2) + lpSKey->row));
    lpSKey->keyPos = lpSKey->layout->cursors + lpSKey->keyIdx;
    lpSKey->key = lpSKey->layout->keys + lpSKey->keyIdx;
    /* Keys from 12 on can have an extra entry; a layout without the list has none. */
    if (lpSKey->layout->extra != 0) {
        lpSKey->keyInfo = lpSKey->layout->extra + (lpSKey->keyIdx - 12) * 16;
    } else {
        lpSKey->keyInfo = 0;
    }
    /* Note the layout's number of boxes unless its top bit says to keep the old one. */
    if (!(lpSKey->layout->boxCount & 0x80)) {
        lpSKey->layoutBoxes = lpSKey->layout->boxCount & 0x7F;
    }
    return lpSKey->keyIdx;
}

/* Opens the kana-to-kanji converter's dictionary (the list that turns typed sounds into kanji) for a new entry. Runs
   when the keyboard opens (SoftKeyboard_set) and when its conversion state is cleared (sk_conv_init: the keyboard
   opens, a chat line is sent); starting a conversion (cmd_henkan) does not call it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void comkan_init(void) {
    apiask_28_OpenDic();
}

/* Answers the size in bytes (1 or 2) of the character that ends at byte pos of str, so the cursor and the backspace key
   step back over a whole character. 0 when pos is 0.
   Called when the cursor moves left or Backspace deletes (hk_key_l_cursor, sk_backspace).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 sk_letlenB(u8 *str, s32 pos) {
    s32 i;
    s32 size = 0;
    s32 len = 0;

    /* Walk from the start, a whole character at a time, until pos is reached. */
    while (*str != 0 && len < pos) {
        size = ((*str >= 0x80 && *str < 0xA0) || (*str >= 0xE0 && *str < 0x100)) ? 2 : 1;
        len += size;
        for (i = 0; i < size; i++) {
            str++;
        }
    }
    return size;
}

/* Answers the size in bytes (1 or 2) of the character that starts at byte pos of str, so the cursor and the delete key
   step over a whole character. 0 for empty text, -1 when pos falls inside a two-byte character.
   Called when the cursor moves right, Delete deletes, a USB key is typed, or the typed line is drawn.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 sk_letlenU(char *str, s32 pos) {
    u8 *scan;
    s32 i;
    u8 lead;
    s32 size;

    if (strlen(str) == 0) {
        return 0;
    }
    i = 0;
    scan = (u8 *)str;
    /* Walk from the start, a whole character at a time, up to pos. */
    while (*scan != 0 && i < pos) {
        size = ((*scan >= 0x80 && *scan < 0xA0) || (*scan >= 0xE0 && *scan < 0x100)) ? 2 : 1;
        i += size;
        scan += size;
    }
    if (pos < i) {
        return -1;
    }
    lead = str[pos];
    return ((lead >= 0x80 && lead < 0xA0) || (lead >= 0xE0 && lead < 0x100)) ? 2 : 1;
}

/* Copies the two-byte characters of src to dst, turning each one whose first byte is an English letter into the
   full-width letter: the wide letter Japanese text uses, two bytes long (A becomes the bytes 0x82 0x60, a becomes 0x82
   0x81, the game's codes for the wide Ａ and ａ). Runs when typed text is converted and when the progress
   bar's text is drawn.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void Han2zen(char *src, char *dst) {
    char character;

    while ((character = *src++) != 0) {
        if (character >= 'A' && character <= 'Z') {
            dst[0] = 0x82;
            dst[1] = character + 0x1F;
            src++;
            dst += 2;
        } else if (character >= 'a' && character <= 'z') {
            dst[0] = 0x82;
            dst[1] = character + 0x20;
            src++;
            dst += 2;
        } else {
            dst[0] = character;
            dst[1] = *src;
            src++;
            dst += 2;
        }
    }
    *dst = 0;
}

/* cmd_dakuten: Japanese typing command, voicing mark.
   The ゛ key of the on-screen keyboard.

   Background for readers who do not know Japanese: Japanese is typed in sound-letters ("kana"; there are two sets,
   hiragana and katakana, and katakana also has a narrow "half-width" form). Two small marks change a letter's
   sound: the two-stroke mark ゛ ("dakuten") turns k into g (か ka becomes が ga), and the small circle ゜
   ("handakuten") turns h into p (は ha becomes ぱ pa).
   What the player sees: typing chat or a name, pressing ゛ after a letter that can take the mark changes that
   letter. Anywhere else the key just types its own character.
   When the game runs it: when the ゛ key is pressed, on screen or on a USB keyboard.
   In: nothing (lpSKey is the keyboard's notes). Out: nothing.

   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cmd_dakuten(void) {
    /* Nothing happens while typed sounds are being turned into kanji ("converting"). */
    if (lpSKey->converting == 0) {
        /* Boards 0 and 1 (hiragana and katakana) and the half-width katakana board are the kana boards. On any
           other board, type the key's own character. (The second line of the test would also count the free-key
           board as a kana board when its "failed" flag is set; nothing in Outbreak sets that flag.) */
        if (lpSKey->board > 1U && lpSKey->board != KBD_SET_HALF_KATA &&
            (lpSKey->mode != SK_PALETTE_FREE || !(lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED))) {
            sk_cmd_input(lpSKey->key);
        } else if (dakuten_ck_ten() == 0) {
            /* On a kana board: dakuten_ck_ten puts the mark on the letter before the cursor and answers 0 when
               that letter cannot take it; then the key's own character is typed. */
            sk_cmd_input(lpSKey->key);
        }
    }
}

/* cmd_handakuten: Japanese typing command, half-voicing mark.
   The ゜ key of the on-screen keyboard. The same as cmd_dakuten, above, with the small-circle mark
   that turns h into p (は ha becomes ぱ pa).

   Runs when the player presses the ゜ key on the USB keyboard (hk_key_handakuten).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void cmd_handakuten(void) {
    if (lpSKey->converting == 0) {
        if (lpSKey->board > 1U && lpSKey->board != KBD_SET_HALF_KATA &&
            (lpSKey->mode != SK_PALETTE_FREE || !(lpSKey->freeKeysFailed & SK_FREE_KEYS_FAILED))) {
            sk_cmd_input(lpSKey->key);
        } else if (dakuten_ck_han() == 0) {
            sk_cmd_input(lpSKey->key);
        }
    }
}
