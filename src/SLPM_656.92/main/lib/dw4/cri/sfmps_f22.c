// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFBUF_RingAddRead Sofdec_move_indexed_SJ_channel_one_bytes_adapter_candidate
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

int sfmps_RingAddRead(SfdPly *hn, int len);

/* matching construct: hand search — declared int with no return statement, and the call wrapped in a
 * do-while(0) block, which keeps it from being a tail call */
// src: DW4 src/cri/sfmps.c sfmps_RingAddRead
int sfmps_RingAddRead(SfdPly *hn, int len)  {
    do {
        SFBUF_RingAddRead(hn, hn->trn[1].bufIn, len);
    } while (0);
}
