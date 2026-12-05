// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdring.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"

int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item);

/* Outbreak's has no full flag */
// src: DW4 src/cri/sfdring.c sfpts_WritePtsQueSub
int sfpts_WritePtsQueSub(SfdRing *ring, SfdItem *item)  {
    int wr;
    if (ring->count == ring->size) {
        return -1;
    }
    wr = ring->wr;
    ring->items[wr] = *item;
    ring->wr = (wr + 1 < ring->size) ? wr + 1 : wr - ring->size + 1;
    ring->count++;
    return 0;
}
