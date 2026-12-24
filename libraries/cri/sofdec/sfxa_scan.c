// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxa_scan.c */
/* CRI SFX, alpha part (SFXA): its work and a handle's start values.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/string_2.h"

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

/* Clears the see-through part's shared record, with room for 8 see-through records.
   Games: Both games; File 2 also has its own copy in sfxalp_InitLibWork_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = 8;
}

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the in-use word is `volatile int used` in the handle (cri/sfx_ob.h): the same library declares the
   identical flag volatile in its player handles (MwsfdPly, cri/mwply_ob.h), where the server thread reads it. God
   Hand's and DW4's decomps needed a volatile read at the same places; no other function changes with it. */
/* Finds a free see-through record. Out: the record, or 0.
   Games: Both games; File 2 also has its own copy in sfxa_f2.c.
   Versions: Japanese. */
// src: DW4 src/cri/sfxa.c sfxalp_SearchFreeHn
SfxaHn *sfxalp_SearchFreeHn(void) {
    int maxhn = sfxa_lib.maxhn;
    SfxaHn *tbl = sfxa_lib.hn;
    SfxaHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxaHn *)hn;
        }
    }
    return 0;
}

/* Gives a see-through record its starting settings: the ordinary way round, brightness limits 31 and 100, table
   still to be built.
   Games: Both games.
   Versions: Japanese. */
void sfxalp_InitHn(SfxaHn *hn) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = 0;
    prm->lo = 31;
    prm->hi = 100;
    hn->changed = 1;
}
