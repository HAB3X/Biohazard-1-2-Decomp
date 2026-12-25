/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeb.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the first candidate's display and the candidate lists.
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

extern int func_mode, gun_nkh, sel_job;
extern KH *top_kh;
extern u16 meanbuf[152];
extern u8 outbuf[152];
int kouho_makedisp();
void free_khmemlist();
void free_mem();
KH *kh_followed();
KH *kh_skip();
int meantosjis();
KH *take_kouho();
int disp_select(void);

/* Builds the display codes (the numbers from 0 to 0xFFFF that the typing screen draws from, see setmean) for a clause
   (one unit of the sentence) shown as its first candidate, the engine's best guess. It runs each time the converted
   line is redrawn (disp_select, select_subtostr). In: `pos`, `len`, where the clause starts and
   its length; `buf`, where to write. Out: how many codes were written.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E7D0
int first_makedisp(pos, len, buf)
int pos;
int len;
u16 *buf; {
    return kouho_makedisp(pos, len, hchar[pos].kh, buf);
}

/* Keeps only one candidate for the clause at `pos` and gives the others' memory back, once the player has confirmed
   it. In: `pos`, where the clause starts; `flag`, 1 to keep the candidate the player picked from the list (used only
   while the list is open: sel_job, the engine's list-open mark, is 1, or a conversion is going on), otherwise the
   first one stays. It runs when the player picks a word or moves to another clause (api_select, api_nextbunsetu,
   api_backbunsetu).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
void unify_khmem(int pos, int flag) {
    KH **pk;
    KH *k;
    KH *next;
    KH *top;

    /* The clause's candidate list, hchar[pos].kh (28 bytes a record).
       Code note: the place is worked out by hand only so the code rebuilds the game's exact bytes; the game works the
       same. */
    pk = (KH **)((u8 *)&hchar[0].kh + pos * 28);
    k = *pk;
    if (k != 0) {
        /* The player picked from the list: free the candidates in front of the picked one. */
        if (flag == 1 && (sel_job == 1 || func_mode >= FUNC_CONVERTING)) {
            top = take_kouho(top_kh, gun_nkh);
            while (k != 0) {
                if (k == top) {
                    break;
                }
                next = kh_followed(k);
                free_mem(k);
                k = next;
            }
            *pk = k;
        }
        /* Free everything after the one kept. */
        free_khmemlist(kh_skip(k));
    }
}

/* Gives the whole conversion as it now stands as ordinary text (in the game's Shift-JIS code), for the game to show
   or keep. Out: the text, in outbuf (the engine's one place for text it hands out; the next call writes over it).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E8E0
u8 *select_tostr(void) {
    meantosjis(meanbuf, outbuf, disp_select());
    return outbuf;
}
