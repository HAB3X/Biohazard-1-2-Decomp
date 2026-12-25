/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imec.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): learning the words the player chose.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imec.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

typedef unsigned long long u64;
#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int cur_pos, func_mode, gun_nkh, sel_job, im_state;
extern KH *top_kh;
extern u8 prev_yomi[80];
extern u8 prev_tango[80];

int bunsetu_len();
int dic_tmptouroku();
int strlen();
void clear_prevwd();
void kh_learn();
void add_prevwd();
KH *take_kouho();

/* Stores the word being collected from confirmed clauses in the short-term word list (the words the player picked
   lately), with the grammar class (part of speech) and form of the last clause's word, or the engine's kind
   CLS_KANJI (the kind for a word no dictionary entry fits) when it has none. Nothing is stored when nothing has been
   collected. In: `kh`, the last clause's candidate. wd_learn runs it when the player confirms the line.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023EB50
void prev_learn(KH *kh) {
    WD wd;
    PW *pw;

    if (prev_yomi[0] != 0) {
        wd.yomi = prev_yomi;
        wd.len = strlen(prev_yomi);
        wd.x06 = 0;
        if (kh == 0 || (pw = kh->pw) == 0) {
            wd.form = 0;
            wd.cls = CLS_KANJI;
        } else {
            wd.cls = pw->cls;
            wd.form = pw->form;
        }
        wd.tango = prev_tango;
        dic_tmptouroku(&wd);
    }
}

/* Teaches the dictionary every clause the player has just confirmed, so the same choices come first next time
   (api_allfix runs it when the player confirms the whole line). In: `pos`, `end`, the stretch of typed text.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void wd_learn(int pos, int end) {
    HCHAR *h;
    KH *kh;
    int len;

    /* For each clause, take the candidate the player settled on. */
    while (pos < end && (len = bunsetu_len(pos)) != 0) {
        h = &hchar[pos];
        if (pos == cur_pos && (sel_job == 1 || func_mode >= FUNC_CONVERTING)) {
            kh = take_kouho(top_kh, gun_nkh);
        } else {
            kh = take_kouho(h->kh, 0);
        }
        /* In ordinary conversion, learn the clause by itself.
           Code note: the jump back into this block from below is written only so the code rebuilds the game's exact
           bytes; the game works the same. The test: im_state, the engine's typing state, is not 3 (converting as the
           player types) and func_mode, what the engine is doing, is below FUNC_CONVERTING (a line converted, words
           being chosen). */
        if (im_state != 3 && func_mode < FUNC_CONVERTING) {
learn:
            kh_learn(pos, len, kh, h->bs);
            pos += len;
        /* When converting as the player types: a clause whose length the player changed starts a collected word and is
           learned. Another clause, when nothing has been collected yet, is learned by itself as above; otherwise it is
           added to the collected word, which is then stored as one word. (The clause length is read in an
           odd way only so the code rebuilds the game's exact bytes.) */
        } else if (h->first_len != 0 && (s8)(s32)h->first_len != h->clause_len) {
            add_prevwd(pos, len, kh, 1);
            kh_learn(pos, len, kh, h->bs);
            pos += len;
        } else if (prev_yomi[0] == 0) {
            goto learn;
        } else {
            add_prevwd(pos, len, kh, 0);
            prev_learn(kh);
            clear_prevwd();
            pos += len;
        }
    }
}
