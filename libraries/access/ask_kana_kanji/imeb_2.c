/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeb_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the display of the clauses.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeb.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "capcom/g_alias.h"
#include "capcom/types_4.h"

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];

extern int cur_len, cur_pos, func_mode, gun_nkh, sel_job;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u8 outbuf[152];
int bunsetu_len();
void change_kind();
int current_makedisp();
int first_makedisp();
int kouho_makedisp();
int meantosjis();
KH *take_kouho();

/* Builds the display codes (the numbers from 0 to 0xFFFF that the typing screen draws from, see setmean) for the
   whole conversion, clause by clause. It runs each time the converted line is redrawn (select_tostr, when the player
   confirms it). The clause the player is working on is drawn in the "selected" style (7) with its current
   candidate; the others in the "converted" style (6) with their first candidate. Out: how many codes were written.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E630
int disp_select(void) {
    u16 *p;
    int k;
    int total;
    int pos;
    int len;

    total = 0;
    pos = 0;
    p = meanbuf;
    while ((len = bunsetu_len(pos)) != 0) {
        if (pos == cur_pos) {
            k = current_makedisp(pos, len, p);
            cur_len = len;
            change_kind(p, k, 7);
        } else {
            k = first_makedisp(pos, len, p);
            change_kind(p, k, 6);
        }
        pos += len;
        p += k;
        total += k;
    }
    return total;
}

/* Builds the display codes for a clause shown as the candidate (word choice) now chosen: the one picked from the
   candidate list when the list is open (sel_job, the engine's list-open mark, is 1, or a conversion is going
   on), otherwise the first. In: `pos`, `len`,
   where the clause starts and its length; `buf`, where to write. Out: how many codes were written.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E720
int current_makedisp(pos, len, buf)
int pos;
int len;
u16 *buf; {
    KH *kh;

    if (sel_job == 1 || func_mode >= FUNC_CONVERTING) {
        kh = take_kouho(top_kh, gun_nkh);
    } else {
        kh = take_kouho(hchar[pos].kh, 0);
    }
    return kouho_makedisp(pos, len, kh, buf);
}

int first_makedisp();

/* Gives part of the conversion as ordinary text (in the game's Shift-JIS code), such as the clause being worked on or
   the text after it (get_kouhostr). In: `arg0` (the name the code gives it), where the stretch of typed characters
   starts; `n`, how long it is.
   Out: the text, in outbuf (the next call writes over it).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E920
u8 *select_subtostr(int arg0, int n) {
    int k;
    int pos;
    u16 *p;
    int len;
    int end;

    p = meanbuf;
    pos = arg0;
    end = arg0 + n;
    while (pos < end && (len = bunsetu_len(pos)) != 0) {
        if (pos == cur_pos) {
            k = current_makedisp(pos, len, p);
        } else {
            k = first_makedisp(pos, len, p);
        }
        p += k;
        pos += len;
    }
    meantosjis(meanbuf, outbuf, p - meanbuf);
    return outbuf;
}
