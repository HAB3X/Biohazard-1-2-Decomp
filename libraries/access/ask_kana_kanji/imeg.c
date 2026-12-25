/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imeg.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): closing the dictionary.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imeg.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"


extern int dic_fd;

int close_dic();
int flush_head();
void flush_temp();
void flush_pages();

/* Writes the changed parts of the dictionary back (what the engine learned) and closes it, when the typing screen
   closes (api_dicclose). Out: 3 when done, -3 when none is open, -2 when the dictionary would not close. Nothing on
   screen shows these answers.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00240380
int dic_close(void) {
    if (dic_fd == -1) {
        return -3;
    }
    flush_head();
    flush_temp();
    flush_pages();
    if (close_dic() == -1) {
        return -2;
    }
    return 3;
}
