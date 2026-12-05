// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfsee_IsSeekAble(SfdRec *record, int *ready);

void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);

void sfsee_IsSeekAble(SfdRec *record, int *ready);

// src: DW4 src/cri/sfdrec.c SFD_CnvPosToTime
int SFD_CnvPosToTime(SfdPly *hn, int value, int *out, int *pending)  {
    SfdRec **timing;
    int ready;
    *out = 0;
    *pending = 1;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000157);
    }
    /* matching construct: the record address is taken after the guard */
    timing = &hn->see.rec;
    sfsee_IsSeekAble(*timing, &ready);
    if (ready == 0) {
        return 0;
    }
    sfsee_CnvPosToTime(*timing, value, out, pending);
    return 0;
}

void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);
