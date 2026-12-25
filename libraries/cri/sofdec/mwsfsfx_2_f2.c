// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsfx_2_f2.c */
/* CRI Sofdec effects: colour adjustment, frame types and largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00228928[];

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

/* Switches a movie's colour correction on (1) or off (0), in its picture converter. It runs once per movie when the
   movie's header is checked (mwsffrm_SfhColAdj), each time a movie starts (MWSFFRM_ClearColAdj), and through
   MWSFD_SetColAdj.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value) {
    SFX_SetColAdj(ply->sfx, value);
}

/* Says whether the present picture's extra data marks it as split into two half-images (each every other line of the
   picture). mwsffrm_DecideFrmType asks it each time a picture is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply) {
    return SFX_GetTypeDivField(ply->sfx);
}

/* Sets the largest see-through value a movie's pictures are given (0 is clear, 128 fully solid). An invalid player is
   reported as an error. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetMaxAlpha
void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        /* @bug: the report names MWSFD_GetMaxAlpha, not this function. */
        MWSFSVM_Error(D_00228928 /* "E304162: MWSFD_GetMaxAlpha: handle is invalid." */);
        return;
    }
    SFX_SetMaxAlpha(MWSFSFX_GetSfxHn(ply), value);
}
