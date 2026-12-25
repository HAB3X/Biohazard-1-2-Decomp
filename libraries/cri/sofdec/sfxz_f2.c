// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfxz_f2.c */
/* CRI Sofdec effects: finding a free Z handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

extern SfxZLib sfxz_work;

/* Finds a free depth record. Out: the record, or 0.
   Code note: the record's in-use word is read as `volatile` (fetched from memory every time), as the movie player's own
   records are; only that rebuilds the original program, and God Hand's and Digimon World 4's decomps needed the same.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and a depth record is taken (SFXZ_Create).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_SearchFreeHn
SfxZHn *sfxzmv_SearchFreeHn(void) {
    int maxhn = sfxz_work.maxhn;
    SfxZHn *tbl = sfxz_work.hn;
    SfxZHn *zhn;
    int i;

    for (i = 0; i < maxhn; i++) {
        zhn = &tbl[i];
        if (zhn->used == 0) {
            return (SfxZHn *)zhn;
        }
    }
    return 0;
}
