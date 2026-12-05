// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdana.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/cri/mpv.h"
#include "dw4/cri/sfd.h"

void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate);

// src: DW4 src/cri/sfdana.c sfcre_AnalyMuxRate
void sfcre_AnalyMuxRate(unsigned char *pack, int size, int *muxRate)  {
    MpsPackHd hd;
    int consumed;
    int flags;
    MpsHn *mps;

    mps = MPS_Create();
    if (mps != 0) {
        MPS_DecodeChunk(mps, pack, size, &consumed, &flags);
        if (flags & MPS_SC_PACK) {
            MPS_GetPackHd(mps, &hd);
            MPS_Destroy(mps);
            *muxRate = hd.muxRate;
        }
    }
}
