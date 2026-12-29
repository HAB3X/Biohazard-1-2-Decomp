// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_scan2.c */
/* CRI Sofdec user output element: its ended mark. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the
   author's permission): src/cri/sfdainf.c.
   The words these comments use are explained in libraries/README.md. */

#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd.h"
#include "cri/sfdply.h"

#define SFAINF_SLOT 8

int sfuo_IsTerm(SfdPly *hn);

/* Marks the extra-output stage (stage 8) as ended, once its input area has ended and the stage itself has nothing left
   to finish (sfuo_IsTerm). A stage already marked is left alone. SFUO_ExecServer runs it at the start of each of the
   stage's rounds.
   Name: worked out from what it does: the "ended" twin of sfuo_ChkPrepFlg, named as sfvom_ChkTermFlg is. */
// src: DW4 src/cri/sfdainf.c sfuo_ChkPrepFlg
void sfuo_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFAINF_SLOT, 1);
    }
}
