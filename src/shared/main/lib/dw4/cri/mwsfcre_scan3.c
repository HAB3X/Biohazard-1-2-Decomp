// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"

int mwsfcre_ConvBufFmtFromMwsfd(int format);

void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight);

/* the decoder's frame pool, and the picture buffers of nfrmPoolWk frames; both 0 when the caller supplies buffers */
// src: DW4 src/cri/mwsfcre.c mwsfcre_CalcWorkFrmBuf
void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *frmSize, int *picBufSize)  {
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    int nfrm;
    int fmt;
    int mbWidth;
    int mbHeight;
    int size;

    nfrm = cprm->nfrmPoolWk; /* Outbreak's has no preset frame buffers */
    mwsfcre_CalcFrmRes(cprm, &width, &height, &halfWidth, &halfHeight);
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    *frmSize = width * height * 9 / 2 + 551184;
    mbWidth = width / 16;
    mbHeight = height / 16;
    if (fmt == 2) {
        size = nfrm * (mbWidth * mbHeight * 1024 + 64);
    } else {
        size = nfrm * (mbWidth * mbHeight * 384 + 64);
    }
    *picBufSize = size;
}

int mwsfcre_ConvBufFmtFromMwsfd(int format);
