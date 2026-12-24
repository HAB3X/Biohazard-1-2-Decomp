/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeb.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the first candidate's display and the candidate lists.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeb.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/g_alias.h"
#include "capcom/types_4.h"
#define func_mode D_0023C1B0
#define gun_nkh D_0023C170
#define sel_job D_0023C118
#define top_kh D_0023C178

typedef unsigned long long u64;
typedef struct BS BS;
typedef struct KH KH;

typedef struct PW {
    s16 x00;
    u8 x02;
    u8 x03;
    s32 x04;
    u64 id;         /* 0x08 dictionary word id */
} PW;

extern struct KH {
    u8 flag;
    u8 str[5];
    u8 x06;
    u8 x07;
    PW *pw;
    u16 x0C;
    u16 x0E;
    KH *next;
};

extern struct BS {
    s16 len;
    u8 x02;
    u8 x03;
    PW *pw;
    u16 x08;
    s16 x0A;
    BS *next;
};

typedef struct HCHAR {
    s32 x00;
    void *ch;       /* 0x04 chmem list */
    BS *bs;         /* 0x08 bsmem list */
    KH *kh;         /* 0x0C candidate list */
    s32 x10;
    s8 x14;
    s8 x15;         /* bunsetu length */
    s8 x16;
    s8 x17;
    s8 x18;
    s8 x19;
    s8 x1A;
    s8 x1B;
} HCHAR;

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

/* Builds the display codes for a clause shown as its first candidate (the engine's best guess). In: `pos`, `len`, the
   clause; `buf`, where to write. Out: how many codes were written.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E7D0
int first_makedisp(pos, len, buf)
int pos;
int len;
u16 *buf; {
    return kouho_makedisp(pos, len, hchar[pos].kh, buf);
}

/* Keeps only one candidate for the clause at `pos` and frees the others, once the player has confirmed it. In: `pos`;
   `flag`, 1 to keep the candidate the player picked from the list, otherwise the first one stays.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 (mh1-xbox src/main/ime/ime_nm.c)
void unify_khmem(int pos, int flag) {
    KH **pk;
    KH *k;
    KH *next;
    KH *top;

    /* match: as &hchar[pos].kh the compiler adds the member's offset last */
    pk = (KH **)((u8 *)&hchar[0].kh + pos * 28);
    k = *pk;
    if (k != 0) {
        /* The player picked from the list: free the candidates in front of the picked one. */
        if (flag == 1 && (sel_job == 1 || func_mode >= 3)) {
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

/* Gives the whole conversion as it now stands as ordinary text (Shift-JIS), for the game to show or keep. Out: the
   text, in the engine's output area.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023E8E0
u8 *select_tostr(void) {
    meantosjis(meanbuf, outbuf, disp_select());
    return outbuf;
}
