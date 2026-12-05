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

void sfsee_InitSeekInf(SfdRec *rec);

void sfsee_InitHeadInf(SfdRec *rec);

// src: DW4 src/cri/sfdrec.c sfsee_InitSeekInf
void sfsee_InitSeekInf(SfdRec *rec)  {
    UTY_MemsetDword(rec, 0, 881); /* sizeof(SfdRec) / 4 in Outbreak */
    sfsee_InitHeadInf(rec);
    rec->derived = 0;
    rec->default_value = 0;
    rec->default_divisor = -8;
    rec->default_scale = 1;
    rec->id3512 = -1;
    rec->id3516 = -1;
    rec->delegate = 0;
    rec->fsize = 0;
    rec->tottime = -8;
    rec->tunit = 1;
    rec->byterate = 0;
    rec->seekpos = -1;
}

void sfsee_InitHeadInf(SfdRec *rec);
