// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define MWSTM_SetTrSct func_00164108
#endif
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

/* the stream side does nothing and returns 0 */
// src: DW4 src/cri/mwplyprm.c MWSFD_SetTrSct
int MWSFD_SetTrSct(MwsfdPly *ply)  {
    return MWSTM_SetTrSct(ply->stm);
}
