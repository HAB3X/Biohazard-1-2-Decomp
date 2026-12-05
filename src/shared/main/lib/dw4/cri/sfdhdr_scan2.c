// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdhdr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size);

void sfhds_SetHdrSeek(SfdPly *hn);

void sfhds_SetMvInf(SfdPly *hn);

// src: DW4 src/cri/sfdhdr.c sfhdr_SetHdr
int sfhdr_SetHdr(SfdPly *hn, unsigned char *data, int size)  {
    int len;
    SfdHdrInf *hdr;

    hdr = &hn->hdr; /* Outbreak's has no header callback */
    if (hdr->valid != 0) {
        return 0;
    }
    len = size > 2048 ? 2048 : size;
    MEM_Copy(hn->hdr.data, (char *)data, len);
    hdr->size = len;
    SFHDS_ProcessHdr(hdr);
    sfhds_SetMvInf(hn);
    sfhds_SetHdrSeek(hn);
    return 1;
}

void sfhds_SetHdrSeek(SfdPly *hn);

void SFHDS_ProcessHdr(SfdHdrInf *hdr);

void sfhds_SetMvInf(SfdPly *hn);
