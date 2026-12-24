// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxt_2.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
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

/* Takes the movie library's lock (sflib's critical section: while it is held, the library's other threads, the jobs
   the program runs side by side, wait), by taking CRI's sound lock (ADXM_Lock).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetOutMode (the same bytes: a function that only calls another)
void SFLIB_LockCs(void)  {
    ADXM_Lock();
}

/* Always answers 0 in this version of the library.
   Games: Both games; File 1 also has its own copy in adxt_1_ADXT_GetDrctLvl_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int ADXT_GetDrctLvl(AdxtObj *adxt)  {
    return 0;
}
