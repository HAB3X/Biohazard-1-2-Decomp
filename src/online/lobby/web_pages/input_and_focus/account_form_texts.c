/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > web pages > input and focus > account_form_texts.c */
/* NETWK.BIN: the store for the texts of the browser's account pages (the online service's pages for the player's
   account details). AccountForm_SetText files each text a page hands over under its kind and number.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
#include "common.h"
#include "collection_f2.h"
#include "account_form_texts_decls.h"

u32 strlen(const char *);

/* Stores one text an account page handed back (from its list of values, Html_Csv) in its field of gBrowserAccount:
   kind picks the field (1, 2, 4 to 18; 3, 19 and others store nothing) and index the row, 0 to 9 (a bigger index is
   taken as 9), for the kinds that have rows. A text longer than a short field is cut to the field's length (2, 4, 10,
   14, 16, 32 or 97 letters by kind); a long field's text is not cut (its test for over 256 letters can never pass; see
   the @bug). Runs while an account page's values are read (Html_Csv); the player sees nothing at once, but the lobby
   later uses these texts (the log-in, the server list, the menu).

   The kinds are the <CSV> block's field numbers (the same numbers capcom/browser.h gives MmbbData's fields), and the
   fields here (unk0 to unk2918) are kept in that order:
     1 the user id (14 letters)            2 the connection id (10)        4 where a session reply posts its ids
     5 where the browser goes next         6 the result, "OK" or an error code (16)
     7 a lobby server's "host:port" (97)   8 a lobby server's "id,name,value"   9, 10 two more texts per server
     11 the error's message                12 a server's users (32)        13 a server's capacity (32)
     14 to 18 the menu page's texts (14: 14 letters, 16: 2, 17: 4)    19 the menu rows' third text: not kept
   Kinds 7 to 10, 12, 13 and 16 to 18 have a row each per server or menu line.
   Name: worked out from what it does.

   @bug: the length is kept in one byte, so a text of 256 letters or more counts as what is left after taking out 256s:
   the copy stops short of the text's end mark, and the long fields' test `len > 0x100` can never be true.

   Games: Both games.
   Versions: Japanese; not in File 1's PAL release. */
void AccountForm_SetText(s8 kind, u8 index, const char *text) {
    u8 len = strlen(text);

    if (index > 9) {
        index = 9;
    }
    /* Each kind's field, and the most letters it takes. */
    switch (kind) {
    case 1:
        if (len > 14) {
            len = 14;
        }
        memcpy(gBrowserAccount->unk0, text, len + 1);
        break;
    case 2:
        if (len > 10) {
            len = 10;
        }
        memcpy(gBrowserAccount->unk11, text, len + 1);
        break;
    case 4:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk1C, text, len + 1);
        break;
    case 5:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk11D, text, len + 1);
        break;
    case 6:
        if (len > 16) {
            len = 16;
        }
        memcpy(gBrowserAccount->unk21E, text, len + 1);
        break;
    case 7:
        if (len > 97) {
            len = 97;
        }
        memcpy(gBrowserAccount->unk22F[index], text, len + 1);
        break;
    case 8:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk603[index], text, len + 1);
        break;
    case 9:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk100D[index], text, len + 1);
        break;
    case 10:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk1A17[index], text, len + 1);
        break;
    case 11:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk2421, text, len + 1);
        break;
    case 12:
        if (len > 32) {
            len = 32;
        }
        memcpy(gBrowserAccount->unk2522[index], text, len + 1);
        break;
    case 13:
        if (len > 32) {
            len = 32;
        }
        memcpy(gBrowserAccount->unk266C[index], text, len + 1);
        break;
    case 14:
        if (len > 14) {
            len = 14;
        }
        memcpy(gBrowserAccount->unk27B6, text, len + 1);
        break;
    case 15:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk27C7, text, len + 1);
        break;
    case 16:
        if (len > 2) {
            len = 2;
        }
        memcpy(gBrowserAccount->unk28C8[index], text, len + 1);
        break;
    case 17:
        if (len > 4) {
            len = 4;
        }
        memcpy(gBrowserAccount->unk28E6[index], text, len + 1);
        break;
    case 18:
        if (len > 0x100) {
            len = 0;
        }
        memcpy(gBrowserAccount->unk2918[index], text, len + 1);
        break;
    case 19:
        break;
    }
}
