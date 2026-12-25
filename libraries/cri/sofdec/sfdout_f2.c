// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfdout_f2.c */
/* CRI Sofdec video output: its prepared and ended flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdout.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFTRN_SetTermFlg func_00177920
#define sfvom_IsPrepEnd Sofdec_return_one_output_admission_leaf_178ED8_candidate
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#define SFOUT_SLOT 6

int sfvom_IsTerm(SfdPly *hn);
int sfvom_IsPrepEnd(SfdPly *hn);

/* Marks the picture-output stage (stage 6) as ended, once its input area has had its last data and the last picture's
   time has passed. A stage already marked is left alone. SFVOM_ExecServer runs it at the start of each of the stage's
   rounds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_ChkTermFlg
void sfvom_ChkTermFlg(SfdPly *hn) {
    if (SFTRN_GetTermFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetTermFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsTerm(hn) != 0) {
        SFTRN_SetTermFlg(hn, SFOUT_SLOT, 1);
    }
}

/* Marks the picture-output stage (stage 6) as ready, once its input area is ready and the stage itself has nothing to
   wait for. A stage already marked is left alone. SFVOM_ExecServer runs it at the end of each of the stage's rounds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfdout.c sfvom_ChkPrepFlg
void sfvom_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFOUT_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFOUT_SLOT].bufIn) == 1
        && sfvom_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFOUT_SLOT, 1);
    }
}
