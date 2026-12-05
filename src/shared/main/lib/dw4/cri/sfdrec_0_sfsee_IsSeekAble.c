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

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

void sfsee_IsSeekAble(SfdRec *record, int *ready);

void sfsee_IsHeadAnalyEnd(SfdRec *record, int *running);

// src: DW4 src/cri/sfdrec.c sfsee_IsSeekAble
void sfsee_IsSeekAble(SfdRec *record, int *ready)  {
    int running;
    *ready = 0;
    if (record == 0) {
        return;
    }
    sfsee_IsHeadAnalyEnd(record, &running);
    if (running != 0) {
        if (record->delegate != 0 || record->derived > 0) {
            *ready = 1;
        }
    }
}
