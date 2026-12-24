/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imep_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the groups of candidates the window shows.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imep.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define gun_nkh D_0023C170      /* the candidate chosen, counted in its group */
#define gun_num D_0023C174      /* the candidates in the group */
#define kwin_len D_0023C17C     /* the window's length */
#define top_kh D_0023C178       /* the group's first candidate */

typedef struct KH KH;

extern int gun_nkh, gun_num, kwin_len;
extern KH *top_kh;

KH *kh_followed();
int kh_length();
KH *take_kouho();
void init_kouho();
void disp_kouho();

/* Works out how many candidates, starting from one, fit in the candidate window as one group: at most 9 and at least
   1. ("gun" is Japanese for group.) In: `k`, the first candidate. Out: the count; 0 when there is no candidate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00246FD0
int inc_gun(KH *k) {
    int n;
    int width;
    int room;
    KH *p;

    if (k == 0) {
        return 0;
    }
    p = k;
    width = 0;
    n = 0;
    room = kwin_len - 0xA;
    while (n <= 8 && p != 0) {
        width += kh_length(p) + 4;
        if (width > room) {
            break;
        }
        n++;
        p = kh_followed(p);
    }
    if (n == 0) {
        return 1;
    }
    return n;
}

/* Moves the candidate window on to the next group. In: `disp`, 1 to redraw the window; `wrap`, non-zero to go round to
   the first group after the last. Out: 1 when it moved; 0 when it was on the last group and `wrap` is 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247080
int next_gun(int disp, int wrap) {
    KH *old;
    int num;

    old = top_kh;
    top_kh = take_kouho(old, gun_num);
    num = inc_gun(top_kh);
    if (num == 0) {
        if (wrap == 0) {
            top_kh = old;
            return 0;
        }
        init_kouho(0, 0);
    } else {
        gun_num = num;
    }
    gun_nkh = 0;
    if (disp == 1) {
        disp_kouho();
    }
    return 1;
}

/* Moves the candidate window back to the group before. Groups can only be counted forwards, so it starts again from
   the first group and steps on until the next group would be the old one. In: `disp`, 1 to redraw; `wrap`, non-zero to
   go round to the last group from the first. Out: 1 when it moved; 0 when it was on the first group and `wrap` is 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00247130
int back_gun(int disp, int wrap) {
    KH *old;
    int num;

    old = top_kh;
    num = gun_num;
    init_kouho(0, 0);
    if (old == top_kh) {
        if (wrap == 0) {
            top_kh = old;
            gun_num = num;
            gun_nkh = 0;
            return 0;
        }
        old = 0;
    }
    for (;;) {
        if (take_kouho(top_kh, gun_num) == old) {
            break;
        }
        next_gun(0, 1);
    }
    if (disp == 1) {
        disp_kouho();
    }
    return 1;
}
