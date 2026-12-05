// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfadx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/string.h"
#include "dw4/math.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/sfdply.h"

void sfadxt_HeadDecCallBack(SfdPly *h);

int sfadxt_ExecServerSub(SfdPly *h);

int sfadxt_SupplyData(SfdPly *h, int *out);

void sfadxt_ChkPrepFlg(SfdPly *h);

void sfadxt_ChkTermFlg(SfdPly *h, int flag);

int sfadxt_GetTermDst(SfdPly *h);

void sfadxt_SetAdxtHd(SfdPly *h);

void sfadxt_SetSvrFreq(SfdPly *h);

void sfadxt_HeadDecCallBack(SfdPly *h);

// src: DW4 src/cri/sfadx.c sfadxt_ExecServerSub
int sfadxt_ExecServerSub(SfdPly *h)  {
    int out;
    int r;
    if (SFSET_GetCond(h, SFD_COND_AUDIO) == 0) {
        return 0;
    }
    if (sfadxt_GetTermDst(h) == 1) {
        return 0;
    }
    r = sfadxt_SupplyData(h, &out); /* Outbreak's prepares no supply first */
    sfadxt_ChkPrepFlg(h);
    sfadxt_ChkTermFlg(h, out);
    sfadxt_SetAdxtHd(h);
    sfadxt_SetSvrFreq(h);
    sfadxt_HeadDecCallBack(h);
    return r;
}

int sfadxt_SupplyData(SfdPly *h, int *out);

void sfadxt_ChkPrepFlg(SfdPly *h);

void sfadxt_ChkTermFlg(SfdPly *h, int flag);

int sfadxt_GetTermDst(SfdPly *h);

void sfadxt_SetAdxtHd(SfdPly *h);

void sfadxt_SetSvrFreq(SfdPly *h);
