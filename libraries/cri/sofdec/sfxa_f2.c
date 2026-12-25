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

/* Finds a free see-through record. Out: the record, or 0.
   Code note: the record's in-use word is read as `volatile` (fetched from memory every time), as the movie player's own
   records are; only that rebuilds the original program, and God Hand's and Digimon World 4's decomps needed the same.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and a see-through record is taken
   (SFXA_Create).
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
