// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > adxt_10.c */
/* CRI M2V movie decoder hooks: the link flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   Words used here: the MPEG-2 decoder (M2V) is the picture decoder's part for MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/m2v_ob.h" /* Outbreak's layout */

extern void (*m2vapi_GetLinkFlg)(M2vObj *hn, int *closed_gop, int *broken_link);

/* Asks whether the current group of movie pictures stands alone and whether an edit cut it off from the group before.
   It only passes the call on to the MPEG-2 decoder (the part that unpacks MPEG-2, the newer movie format), when it is
   installed; otherwise it does nothing. The picture decoder asks it when it reads a movie's details (mpv_GetLowerInf).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_DetachAhx (the same bytes as this function, under the donor's name)
void M2V_GetLinkFlg(M2vObj *hn, int *closed_gop, int *broken_link) {
    if (m2vapi_GetLinkFlg != 0) {
        m2vapi_GetLinkFlg(hn, closed_gop, broken_link);
    }
}
