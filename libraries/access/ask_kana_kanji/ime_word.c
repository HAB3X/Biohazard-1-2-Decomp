/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ime_word.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the kana input method's call that adds or deletes a
   dictionary word.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

/* The word handed to the dictionary. */
typedef struct WD {
    u8 *yomi;       /* 0x00 reading, in kana codes */
    s16 len;        /* 0x04 */
    s8 x06;
    u8 x07;         /* part of speech */
    u8 x08;
    u8 *tango;      /* 0x0C the word itself */
} WD;

extern s32 D_0023C0F0;              /* the input method's state */
extern s32 D_0023C1B0;              /* and the function mode */
extern u8 yomi_buf[80];

int syn_2to3(int n);
int is_shift(int c);
int ask_sjis2jis(int c);
int to_ucode(int c);
int dic_touroku(WD *w);
int dic_delete(WD *w);

/* Adds a word to the user dictionary or removes one, for the game. In: `a`, the request: a[0] must be 0 or 1; a[1] the
   reading, in full-width kana; a[2] the word; a[3] its part of speech. The request number just before `a` says which:
   0x1E adds, 0x1F removes. Out: 0 done; 1 bad a[0]; 2 unknown part of speech; 3 the reading is not kana; 4 the engine
   is busy or the dictionary refused; -1 word not found when removing.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 main/ime/ime_nm.c api_touroku (the name; the C is written from Outbreak's code)
int api_touroku(int *a) {
    WD w;
    int call;
    int hinshi;
    int tango;
    u8 *src;
    int c;
    u8 *dst;
    int i;
    u8 kana;
    int result;

    /* Step 1. Not while a conversion is in progress. */
    if (D_0023C0F0 >= 2 || D_0023C1B0 >= 2) {
        return 4;
    }
    call = a[-1];
    if (a[0] != 1 && a[0] != 0) {
        return 1;
    }
    src = (u8 *)a[1];
    tango = a[2];
    /* Step 2. Turn the part of speech into the engine's own numbering. */
    if ((hinshi = syn_2to3(a[3])) < 0) {
        return 2;
    }
    /* Step 3. Turn the reading from full-width kana into the engine's one-byte kana. */
    dst = yomi_buf;
    for (i = 0; *src != 0; i++, src += 2) {
        c = (((u8)*src << 8) | src[1]) & 0xFFFF;
        if (!is_shift(c)) {
            return 3;
        }
        kana = to_ucode((u16)ask_sjis2jis(c));
        if (kana == 0) {
            return 3;
        }
        *dst++ = kana;
    }
    *dst = 0;
    /* Step 4. Fill in the word record and add or remove it. */
    w.yomi = yomi_buf;
    w.len = i;
    w.x07 = hinshi;
    w.tango = (u8 *)tango;
    w.x06 = 0;
    w.x08 = 0;
    if (call == 0x1E) {
        if (dic_touroku(&w) == 3) {
            return 0;
        }
    } else if (call == 0x1F) {
        result = dic_delete(&w);
        if (result == 3) {
            return 0;
        }
        if (result == 0) {
            return -1;
        }
    }
    return 4;
}
