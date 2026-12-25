/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > ime_word.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the kana input method's call that adds or deletes a
   dictionary word.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "common.h"

#include "access/ime_types.h"
/* The word handed to the dictionary. */

extern s32 im_state;              /* the input method's state */
extern s32 func_mode;              /* and the function mode */
extern u8 yomi_buf[80];

int syn_2to3(int n);
int is_shift(int c);
int ask_sjis2jis(int c);
int to_ucode(int c);
int dic_touroku(WD *w);
int dic_delete(WD *w);

/* Adds a word to the user dictionary or removes one (engine requests 30 and 31). None of the game's request helpers
   (imed.c) sends 30 or 31, so the game never adds or removes a word this way. In: `a`, the request's values
   in order: a 0 or 1 (any other value is refused; the code does not use it otherwise); the reading, in full-width kana
   (the square forms); the word; its part of speech (noun, verb and so on, in the game's numbering). The request
   number, kept just before the values, says which: 30 (0x1E) adds, 31 (0x1F) removes. Out: 0 done; 1 the first value is
   not 0 or 1; 2 unknown part of speech; 3 the reading is not kana; 4 the engine is busy or the dictionary refused;
   -1 word not found when removing.
   Name: ACCESS's, from Monster Hunter's symbol list.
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

    /* Step 1. Not while typing or a conversion is in progress (im_state, the engine's typing state, 2 and up;
       func_mode, what the engine is doing, 2 and up). */
    if (im_state >= 2 || func_mode >= 2) {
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
    /* Step 3. Turn the reading from full-width kana into the engine's one-byte kana codes (it keeps readings one byte
       a kana). */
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
    w.cls = hinshi;
    w.tango = (u8 *)tango;
    w.x06 = 0;
    w.form = 0;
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
