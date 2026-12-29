// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_1.c */
/* CRI Sofdec user output element: its ready mark. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the
   author's permission): src/cri/sfdainf.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd.h"
#include "cri/sfdply.h"

#define SFAINF_SLOT 8

int sfuo_IsPrepEnd(SfdPly *hn);

/* Marks the extra-output stage (stage 8) as ready, once its input area is ready and the stage itself has nothing to
   wait for (sfuo_IsPrepEnd). A stage already marked is left alone. SFUO_ExecServer runs it at the end of each of the
   stage's rounds.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name). */
// src: DW4 src/cri/sfdainf.c sfuo_ChkPrepFlg
void sfuo_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFAINF_SLOT, 1);
    }
}
