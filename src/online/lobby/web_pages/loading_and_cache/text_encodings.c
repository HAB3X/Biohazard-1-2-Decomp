/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > loading and cache > text_encodings.c */
/* NETWK.BIN: turning text between the two Japanese text codes the lobby browser meets, and into the form a web address
   needs. The game keeps its text in Shift-JIS; the service's web pages and forms use EUC-JP. In both, a Japanese
   character takes two bytes (a byte from 0x80 up starts one), and a byte under 0x80 is a plain letter. Percent form
   writes each byte as % and two hex digits (0 to 9 and A to F), so any text can travel inside a web address.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_url.c.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "netwk_lobby_screens.h"
#include "text_encodings_decls.h"

/* Writes every byte of text s into d in percent form (%XX; "A" becomes "%41"), ending it with a 0 byte. Answers the
   number of letters written, three for each byte. Runs when the browser sends a form the player filled in
   (BrowserForm_Add).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
s32 percent_encode_text(char *d, u8 *s) {
    s32 n = 0;

    while (*s != 0) {
        d[0] = '%';
        n += 3;
        d[1] = gHexDigits[(*s & 0xF0) >> 4];
        d[2] = gHexDigits[*s & 0xF];
        s++;
        d += 3;
    }
    *d = 0;
    return n;
}

/* Turns one two-byte Shift-JIS character into its EUC-JP code: it works out the character's row and cell in the
   Japanese character table (94 rows of 94 cells) and adds 0x80 to each, as EUC-JP writes them (cells 0xA1 to 0xFE).
   Runs for each Japanese letter of a form the player sends (sjis_string_to_euc_in_place calls it).
   Name: worked out from what it does (first given by a fan's label list).

   @bug (File 1): a Japanese letter whose second byte is 0x9E is sent as a code that is no letter.

   Code note: kept private to this file, as in the original, so the program comes out the same.

   How the games differ: a second byte of 0x9E comes out as cell 0xA0, one before a row's first cell (0xA1), on the
   row after the right one. File 2 moves it to cell 0xFE, the last cell, of the row before: the right letter. File 1
   leaves it.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
static s32 sjis_pair_to_euc_row_cell(u32 sjis) {
    u32 hi = (sjis >> 8) & 0xFF;
    u32 lo = sjis & 0xFF;

    /* The first byte gives two rows (lead bytes from 0xA0 up skip 0x40 places, where half-width katakana sit); the
       second byte says which of the two, and the cell. */
    hi -= hi < 0xA0 ? 0x71 : 0xB1;
    hi = hi * 2 + 1;
    if (lo >= 0x9E) {
        lo -= 0x7E;
        hi += 1;
    } else if (lo > 0x7F) {
        lo -= 0x20;
    } else {
        lo -= 0x1F;
    }
#ifdef VERSION_F2
    lo |= 0x80;
    hi |= 0x80;
    /* Cell 0xA0 is no cell: it is the last cell (0xFE) of the row before. */
    if (lo == 0xA0) {
        lo = 0xFE;
        hi--;
    }
    return (hi << 8) | lo;
#else
    return ((hi | 0x80) << 8) | (lo | 0x80);
#endif
}

/* Turns one two-byte EUC-JP character into its Shift-JIS code (the reverse of sjis_pair_to_euc_row_cell). Runs for
   each Japanese letter of text that comes in over the web connection (euc_string_to_sjis_in_place calls it).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
// src: MH2 0x00731940
// src: MH1 0x005E9760
static u32 euc2sjis_sub(u32 code) {
    u32 highByte;
    u32 lowByte;

    /* Take 0x80 off each byte: the row and the cell, each 33 to 126. */
    lowByte = code & 0xFFFF7F7F;
    highByte = (lowByte >> 8) & 0xFF;
    lowByte &= 0xFF;
    /* Shift-JIS packs two rows into one first byte: an odd row's cells start at second byte 64 (33 + 31), an even
       row's at 158 (33 + 125). Second byte 127 is never used, so cells from there move up one. */
    lowByte += (highByte & 1) ? 31 : 125;
    if (lowByte >= 127) {
        lowByte++;
    }
    /* Two rows per first byte, starting at 129 (0x81); first bytes 160 to 223 are half-width katakana, so from 160 on
       they move up 64, to 224 (0xE0). */
    highByte = ((highByte - 33) >> 1) + 129;
    if (highByte > 159) {
        highByte += 64;
    }
    return (highByte << 8) | lowByte;
}

/* Rewrites text s from Shift-JIS to EUC-JP where it lies. Plain letters stay; half-width katakana (bytes 0xA0 to 0xDF)
   become '_', as EUC-JP needs two bytes for them; two-byte characters are turned with sjis_pair_to_euc_row_cell. Runs
   when the browser sends a form (BrowserForm_Add), before the percent form.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void sjis_string_to_euc_in_place(u8 *s) {
    s32 len = strlen((char *)s);
    s32 i;
    s32 j;
    s32 c;
    s32 euc;

    for (i = 0, j = 0; i < len; i++) {
        c = s[i];
        if (c < 0x80) {
            s[j] = c;
            j++;
        } else if (c >= 0xA0 && c < 0xE0) {
            s[j] = '_';
            j++;
        } else {
            c = (c << 8) | s[i + 1];
            i++;
            euc = sjis_pair_to_euc_row_cell(c);
            s[j] = euc >> 8;
            s[j + 1] = euc;
            j += 2;
        }
    }
    s[j] = 0;
}

/* Rewrites text s from EUC-JP to Shift-JIS where it lies. Plain letters stay; half-width katakana (0x8E then 0xA1 to
   0xFE) keep only their second byte, which is their Shift-JIS code; other two-byte characters are turned with
   euc2sjis_sub. Runs on text that comes in over the web connection (cp_http.c), so the game can show it.
   Name: worked out from what it does (first given by a fan's label list).

   Code note: euc2sjis_sub is kept private to this file, as in the original, so the program comes out the same.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void euc_string_to_sjis_in_place(u8 *s) {
    s32 len = strlen((char *)s);
    s32 i;
    s32 j;
    s32 c;

    for (i = 0, j = 0; i < len; i++) {
        c = s[i];
        if (c < 0x80) {
            s[j++] = c;
        } else {
            c <<= 8;
            c |= s[i + 1];
            i++;
            if (c > 0x8EA0 && c < 0x8EFF) {
                s[j++] = c;
            } else {
                c = euc2sjis_sub(c);
                s[j] = c >> 8;
                s[j + 1] = c;
                j += 2;
            }
        }
    }
    s[j] = 0;
}
