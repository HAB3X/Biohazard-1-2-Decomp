// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfxa_f2.c */
/* CRI Sofdec effects: finding a free alpha handle.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

#ifdef NON_MATCHING /* sfxalp_SearchFreeHn: 9 words off (same length): the game leaves the delay slot of the loop's
   branch empty; this compiler fills it. Reading the in-use word through a volatile pointer gives the game's code, but
   CRI's own headers declare such flags plain (cri_adxt_2.h, cri_adxf_2.h) and the other handle searches match without
   it (the volatile came with the DW4 donor) */
/* The first free alpha handle, or 0. */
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
#endif
