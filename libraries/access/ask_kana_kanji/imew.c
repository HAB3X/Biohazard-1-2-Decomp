/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imew.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the buffer of typed characters, and the call of a
   request.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imew.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"
/* a typed character */

extern KANA kana_buf[39];
extern KANA *ekana_buf, *pkana_buf;     /* end of the typed characters, and where the next goes */
extern u8 *e_ustr, *p_ustr;             /* the same in their reading codes */
extern int kana_len;
extern int (*api_func[])();         /* the requests' functions, one for each request number */

int ask_sjis2jis();
int to_ucode();
int is_kanji();
int bytesin_kana_buf();

/* Adds text to what has been typed, as if the player had typed it (api_henkan runs it). Each character goes into the
   list of typed characters, with the engine's one-byte reading code beside it (kana_ustr: the engine keeps typed kana
   one byte each). In: `s`, the text in the game's Shift-JIS code (a Latin letter or half-width kana is one byte, a
   kanji or full-width kana two). Out: how many characters are typed now; -1 when the typing line is full: 36
   characters (0x24) or 78 columns (0x4E, 0x4F for a one-byte character).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249120
int add_kana_buf(u8 *s) {
    KANA *kb;
    u8 *us;
    int len;
    int bytes;
    int lead;
    int code;
    int c;

    kb = pkana_buf;
    lead = 0;
    us = p_ustr;
    len = kana_len;
    bytes = bytesin_kana_buf(kana_buf, kb);
    /* For each byte: the second byte of a two-byte character completes it; the first byte of one is held until the
       second comes; a one-byte character is added as it is, with no reading code. One-byte characters that cannot be
       shown (outside 0x20 to 0x7E and 0xA0 to 0xDF) are dropped. */
    while ((c = *s) != 0) {
        if (lead != 0) {
            code = ask_sjis2jis((((lead & 0xFFFF) << 8) | (c & 0xFF)) & 0xFFFF) & 0xFFFF;
            if (code != 0) {
                if (len >= 0x24 || bytes >= 0x4E) {
                    return -1;
                }
                kb->ch = code;
                kb->n = 2;
                kb++;
                *us = to_ucode(code);
                len++;
                us++;
                bytes += 2;
            }
            lead = 0;
        } else if (is_kanji(c) != 0) {
            lead = *s;
        } else {
            if ((*s >= 0x20 && *s < 0x7F) || (*s >= 0xA0 && *s < 0xE0)) {
                if (len >= 0x24 || bytes >= 0x4F) {
                    return -1;
                }
                kb->ch = *s;
                kb->n = 1;
                len++;
                bytes++;
                *us = 0;
                kb++;
                us++;
                lead = 0;
            }
        }
        s++;
    }
    /* Note the new end of the typed text. */
    pkana_buf = kb;
    ekana_buf = kb;
    kana_len = len;
    p_ustr = us;
    e_ustr = us;
    return len;
}

/* Counts the columns a stretch of typed characters takes on the typing line: 2 for a full-width character (the square
   forms), 1 for a half-width one (the narrow forms); one column is one byte of text, hence MH1's name. In: `a`, the
   first character; `b`, the place just after the last. Out: the count.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002492C0
int bytesin_kana_buf(KANA *a, KANA *b) {
    int bytes = 0;

    for (; a < b; a++) {
        if (a->ch & 0xFF00) {
            bytes += 2;
        } else {
            bytes += 1;
        }
    }
    return bytes;
}

/* Adds up the widths (1 or 2 columns, noted with each typed character) of `n` typed characters, starting from
   character number `a`. Out: the total, in columns. api_select runs it when the player picks a word.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249310
int count_byte_kana_buf(int a, int n) {
    KANA *p = &kana_buf[a];
    int bytes = 0;

    while (n > 0) {
        bytes += p->n;
        n--;
        p++;
    }
    return bytes;
}

/* The one function every request to the typing engine goes through. A request is a list of numbers: the first says
   which request it is (1 to 63; the apiask_ functions send them), the rest are its values. The request number picks
   the function to run from a table (api_func, MH1's name). In: `req`, the list. Out: the function's answer, or -1 for
   a number out of range.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249350
int api_funcent(int *req) {
    int cmd;

    cmd = *req;
    if (cmd <= 0 || (u32)cmd > 0x3F) {
        return -1;
    }
    return api_func[cmd](req + 1);
}
