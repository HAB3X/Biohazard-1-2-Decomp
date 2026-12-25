// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsffrm_f2.c */
/* CRI Sofdec player: frame sync and frames not shown.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define E2010801_mwPlyGetFrmSync_inv_hn f2_D_002274A0
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E2010801_mwPlyGetFrmSync_inv_hn[];
extern char E202231_mwPlyGetNumSkipDisp_inv_hn[];

int MWSFD_GetFrmSync(MwsfdPly *ply);

/* Gives a movie player's "hand out late pictures too" switch: 1, a late picture is still handed to the game; 0, it is
   dropped. 0 with an error report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetFrmSync
int mwPlyGetFrmSync(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2010801_mwPlyGetFrmSync_inv_hn);
        return 0;
    }
    return MWSFD_GetFrmSync(ply);
}

/* Gives how many decoded pictures were never shown because they were late. 0 with an error report for an invalid
   player. mwPlyGetNumDropFrm and mwPlyGetPlyInf call it; the game asks mwPlyGetPlyInf every frame while a movie
   plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetNumSkipDisp
int mwPlyGetNumSkipDisp(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E202231_mwPlyGetNumSkipDisp_inv_hn);
        return 0;
    }
    return ply->numSkipDisp;
}
