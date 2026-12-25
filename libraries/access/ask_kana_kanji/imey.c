/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imey.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): a word class table and the dictionary's name.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imey.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

u8 tab_2to3[30] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x0E, 0x13, 0x14, 0x16,
    0x18, 0x28, 0x1B, 0x1C, 0x1A, 0x1D, 0x1E, 0x1F, 0x1F, 0x32, 0x20, 0x21, 0x22, 0x26,
};

u8 dic_name[128] = "ask3.dic";

int strcpy();

/* Turns a part of speech as the game numbers it (1 to 30) into the engine's own grammar class, from a table. Out: the
   class, or -1 for a number out of range. api_touroku runs it for a word it is asked to add (a request the game never
   sends).
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249D20
int syn_2to3(int n) {
    n--;
    if (n < 0 || n >= 0x1E) {
        return -1;
    }
    return tab_2to3[n];
}

/* Request 32: set the file name of the dictionary to open. None of the game's request helpers sends it, so the game
   never runs this. In: `a`, the request's values: the first is the name. Out: 0.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00249D60
int apis_dicname(int *a) {
    strcpy(dic_name, a[0]);
    return 0;
}
