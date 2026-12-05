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

int sfadxt_GetTermSrc(SfdPly *h);

int sfadxt_GetTermDst(SfdPly *h);

void sfadxt_SetTermDst(SfdPly *h, int value);

void sfadxt_DoPause(SfdPly *h, int value);

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);

SfdRecAudio *sfadxt_GetHd(SfdPly *h);

// src: DW4 src/cri/sfadx.c sfadxt_HeadDecCallBack
void sfadxt_HeadDecCallBack(SfdPly *h)  {
    SfdTim *tim = &h->tim;
    AdxtObj *adxt = h->trn[3].hn.adxt->adxt;
    int w;
    int ht;
    if (tim->queue.wr == tim->queue.rd) {
        w = ADXT_GetNumSmpl(adxt);
        ht = ADXT_GetSfreq(adxt);
        if (w > 0 && ht > 0) {
            SFCON_WriteTotSmplQue(h, w, ht);
            return;
        }
    }
}

// src: DW4 src/cri/sfadx.c sfadxt_GetTermSrc
int sfadxt_GetTermSrc(SfdPly *h)  {
    SFBUF_GetTermFlg(h, h->trn[3].bufIn);
}

// src: DW4 src/cri/sfadx.c sfadxt_GetTermDst
int sfadxt_GetTermDst(SfdPly *h)  {
    SFBUF_GetTermFlg(h, h->trn[3].bufOut[0]);
}

// src: DW4 src/cri/sfadx.c sfadxt_SetTermDst
void sfadxt_SetTermDst(SfdPly *h, int value)  {
    SFBUF_SetTermFlg(h, h->trn[3].bufOut[0], value);
}

// src: DW4 src/cri/sfadx.c sfadxt_DoPause
void sfadxt_DoPause(SfdPly *h, int value)  {
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    SfdTst *blk = &h->tim.tst;
    AdxtObj *adxt = ctx->adxt;
    if (value != 0 || ctx->pause != 1) {
        sfadxt_WtPause(adxt, blk, value);
    }
}

void sfadxt_WtPause(AdxtObj *adxt, SfdTst *blk, int value);

// src: DW4 src/cri/sfadx.c sfadxt_GetHd
SfdRecAudio *sfadxt_GetHd(SfdPly *h)  {
    SfdRec *work = h->see.rec;
    SfdAdxCtx *ctx = h->trn[3].hn.adxt;
    if (work == 0) {
        return 0;
    }
    if (ctx->noHdr > 0) {
        return 0;
    }
    return &work->audio;
}
