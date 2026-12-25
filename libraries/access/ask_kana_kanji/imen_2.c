/* FILE 1 JP/US + FILE 2 ONLY | libraries > access > ask kana kanji > imen_2.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the length of a clause.
   C from Monster Hunter's decomp (mh1-xbox, MIT licence, Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors: LICENSES/borrowed-mh1.txt), src/main/ime/imen.c; MH1's names stay, in the symbol lists too.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.".
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/types_4.h"

#include "access/ime_types.h"

extern HCHAR hchar[80];
extern int im_state;
extern int kana_len;

/* Gives the length of the clause (one unit of the sentence) that starts at a typed kana. In: `pos`, the kana's place.
   Out: the length; 0 past the end of the typed text, and 0 while the player is still typing (im_state, the engine's
   typing state, is 2) for a clause the conversion has not settled yet. The engine uses it whenever it steps from
   clause to clause.
   Name: ACCESS's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH1 0x00245650
int bunsetu_len(int pos) {
    HCHAR *h;

    if (pos >= kana_len) {
        return 0;
    }
    h = &hchar[pos];
    if (im_state == 2 && h->settled == 0) {
        return 0;
    }
    return h->clause_len;
}
