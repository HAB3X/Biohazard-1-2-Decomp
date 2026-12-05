// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmpv.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/string.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/stddef.h"
#include "dw4/cri/sfd.h"

int sfmpv_DecodeSomePic(SfdPly *player);

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);

int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);

/* Outbreak's sizes take two words, and it counts no flow here */
// src: DW4 src/cri/sfmpv.c sfmpv_DecodeSomePic
int sfmpv_DecodeSomePic(SfdPly *player)  {
    int a;
    int b;
    int more;
    int status;
    do {
        status = ((int (*)(SfdPly *, int *, int *))sfmpv_GetActiveSize)(player, &a, &b);
        if (status != 0) {
            break;
        }
        status = ((int (*)(SfdPly *, int, int, int *))sfmpv_DecodeOneUnit)(player, a, b, &more);
        if (status != 0) {
            break;
        }
    } while (more != 0);
    return status;
}

int sfmpv_GetActiveSize(SfdPly *player, int *size, int *code, int *flag);

int sfmpv_DecodeOneUnit(SfdPly *player, int size, int code, int flag, int *done);
