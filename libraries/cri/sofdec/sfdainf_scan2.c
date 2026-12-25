// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdainf_scan2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdainf.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block below gives each
   one the Outbreak name of its address.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* This function has the code of the donor's sfuo_ChkPrepFlg, with the end flags in place of the prepared ones. */
#define SFBUF_GetPrepFlg SFBUF_GetTermFlg
#define SFTRN_GetPrepFlg SFTRN_GetTermFlg
#define SFTRN_SetPrepFlg Sofdec_set_component_cached_status_word_four_candidate
#define sfuo_ChkPrepFlg Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate
#define sfuo_IsPrepEnd sfuo_IsTerm
#ifdef VERSION_F2   /* File 2's names for these */
#define sfuo_IsTerm f2_func_001787B8
#endif
#include "cri/sfd_ob.h" /* Outbreak's layout */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/mwply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd.h"
#include "cri/sfdply.h"

#define SFAINF_SLOT 8

int sfuo_IsPrepEnd(SfdPly *hn);

/* Marks the extra-output stage (stage 8) as ended, once its input area has ended and the stage itself has nothing left
   to finish (sfuo_IsTerm). A stage already marked is left alone. Despite the name, this is the "end" twin of
   sfdainf_1.c's sfuo_ChkPrepFlg: the lines at the top of this file swap each "ready" test and mark for its "ended" one,
   so CRI's name for it would be sfuo_ChkTermFlg. SFUO_ExecServer runs it at the start of each of the stage's rounds.
   Name: worked out from what it does; the spelling sfuo_ChkPrepFlg is its twin's (CRI's, from Capcom Fighting
   Evolution's symbol table), borrowed through the lines at the top.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdainf.c sfuo_ChkPrepFlg
void sfuo_ChkPrepFlg(SfdPly *hn) {
    if (SFTRN_GetPrepFlg(hn, SFAINF_SLOT) != 1 && SFBUF_GetPrepFlg(hn, hn->trn[SFAINF_SLOT].bufIn) == 1
        && sfuo_IsPrepEnd(hn) != 0) {
        SFTRN_SetPrepFlg(hn, SFAINF_SLOT, 1);
    }
}
