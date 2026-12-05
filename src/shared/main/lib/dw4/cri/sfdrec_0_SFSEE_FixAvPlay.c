// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

// src: DW4 src/cri/sfdrec.c SFSEE_FixAvPlay
void SFSEE_FixAvPlay(void *sfd, int id3512, int id3516)  {
    SfdPly *hn = sfd;
    SfdRec *record = hn->see.rec;
    if (record != 0) {
        if (record->id3512 < 0) {
            record->id3512 = id3512;
        }
        if (record->id3516 < 0) {
            record->id3516 = id3516;
        }
    }
}
