/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imek_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the changed mark of the temporary dictionary pages.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imek.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"


extern u8 temp_updated;

/* Marks the short-term word list (the words the player picked lately) as changed, so it is saved into the dictionary
   when the dictionary closes (flush_temp).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x002440D0
void update_nowtmp(void) {
    temp_updated = 1;
}
