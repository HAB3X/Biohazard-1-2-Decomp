// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfxz_f2.c */
/* CRI Sofdec effects: finding a free Z handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

extern SfxZLib sfxz_work;

#ifdef NON_MATCHING /* sfxzmv_SearchFreeHn: 9 words off (same length): the game leaves the delay slot of the loop's
   branch empty; this compiler fills it. Reading the in-use word through a volatile pointer gives the game's code, but
   CRI's own headers declare such flags plain (cri_adxt_2.h, cri_adxf_2.h) and the other handle searches match without
   it (the volatile came with the DW4 donor) */
/* The first free Z handle, or 0. */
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
#endif
