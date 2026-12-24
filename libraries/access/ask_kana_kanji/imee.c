/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imee.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the start of typing.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imee.c; MH1's names stay; where Outbreak's symbol lists use
   another name, a #define maps it.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#define im_state D_0023C0F0
#define kana_buf_size D_0023B7BC
#define learn_on D_0023C114

extern int im_state, learn_on;
extern int kana_buf_size;

int dic_getgaku();
void init_univmem();
void init_hchar();
void init_edit0();
int nwin_length();

/* Gets the typing engine ready for a new text. In: `mode`, 1 to also start typing, with room for as many kana as fit
   the typing line.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x0023F6C0
void into_editing(int mode) {
    int n;

    /* Note whether learning is switched on, then clear the engine's memory, lists and typing areas. */
    learn_on = dic_getgaku();
    init_univmem();
    init_hchar();
    init_edit0();
    if (mode == 1) {
        n = nwin_length() - 1;
        kana_buf_size = n / 2;
        im_state = 1;
    }
}
