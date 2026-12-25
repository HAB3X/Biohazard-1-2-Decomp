// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00178850.gcc.c */
/* CRI Sofdec player (MWSFD): the flow limit of seamless playback, and the size of the sound stream's work area.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00178850.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

void LSC_SetFlowLimit(struct LscObj *lsc, int min);
int MWSST_CalcAdxWorkSize(int *size0, int *size1, int *size2);

/* Sets how little unread data a movie's file reader may hold before it reads more, if the player has such a reader
   (LSC, CRI's queue of files to read). Runs when the movie player sets the limit (MWSFD_SetFlowLimit). In: `ply`;
   `min`, the amount of data in the reader's pipe, in bytes, below which reading carries on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178B48 (the same bytes as this function, under the donor's name)
void MWSFLSC_SetFlowLimit(MwsfdPly *ply, int min) {
    if (ply->lsc != 0) {
        LSC_SetFlowLimit(ply->lsc, min);
    }
}

/* Says how many bytes of work memory Dolby Digital sound would need. In this build it simply gives the ADX sound's
   work-memory size instead (MWSST_CalcAdxWorkSize), which also writes three part sizes that this function throws away;
   why CRI's library answers a Dolby Digital question with the ADX sum is not known. Nothing in the game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178CA8 (the same bytes as this function, under the donor's name)
int mwPlyGetDolbyDigitalWorkSize() {
    int size0;
    int size1;
    int size2;

    return MWSST_CalcAdxWorkSize(&size0, &size1, &size2);
}
