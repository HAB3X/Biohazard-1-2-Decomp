// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/cri_adxt.h"
#include "cri/string_2.h"
#include "sdk/libkernl.h"
#include "cri/adx_ps2.h"
#include "cri/adxrna.h"
#include "cri/adxsjd.h"
#include "cri/adxstm.h"
#include "cri/adxamp.h"
#include "cri/adxdcd.h"
#include "cri/adxcrs.h"
#include "cri/adxerrs.h"
#include "cri/cri_adxf.h"
#include "cri/sj.h"
#include "cri/lsc.h"
#include "cri/ps2rna.h"

/* Takes the movie library's lock by taking CRI's sound lock (ADXM_Lock). While one job holds the lock, the library's
   other jobs that run side by side wait, so two jobs never change the same data at once. The movie player takes it
   around its picture and data queues (SFPLY_Stop, SFMPVF_AllocFrm and others).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode (the same bytes: a function that only calls another)
void SFLIB_LockCs(void)  {
    ADXM_Lock();
}

/* Would give a sound player's direct level (how loud the sound is without added effects); always answers 0 in this
   version of the library. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games; File 1 also has its own copy in adxt_1_ADXT_GetDrctLvl_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int ADXT_GetDrctLvl(AdxtObj *adxt)  {
    return 0;
}
