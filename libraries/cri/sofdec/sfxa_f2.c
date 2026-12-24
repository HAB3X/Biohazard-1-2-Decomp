// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfxa_f2.c */
/* CRI Sofdec effects: finding a free alpha handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. the in-use word is `volatile int used` in the handle (cri/sfx_ob.h): the same library declares the
   identical flag volatile in its player handles (MwsfdPly, cri/mwply_ob.h), where the server thread reads it. God
   Hand's and DW4's decomps needed a volatile read at the same places; no other function changes with it. */
/* Finds a free see-through record. Out: the record, or 0.
   Games: File 2 only.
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
