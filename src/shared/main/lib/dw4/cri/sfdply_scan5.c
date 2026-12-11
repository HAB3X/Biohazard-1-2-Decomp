// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define SFTMR_AddTsum func_001771B0
#define UTY_GetTmr func_0017E5B0
#define sfply_ExecOneSub func_00172438
#define sfply_StatFin func_00172918
#define sfply_StatPlay func_001728A8
#define sfply_StatPrep func_001724A8
#define sfply_StatStby func_00172808
#define sfply_StatStop func_00172478
#ifdef VERSION_F2   /* File 2's names for these */
#define func_001771B0 SFTMR_AddTsum
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define func_0017E5B0 UTY_GetTmr
#endif
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00172438 sfply_ExecOneSub
#define func_00172918 sfply_StatFin
#define func_001728A8 sfply_StatPlay
#define func_00172808 sfply_StatStby
#define func_001724A8 sfply_StatPrep
#define func_00172478 sfply_StatStop
#endif

void sfply_ExecOne(SfdPly *h);

void sfply_ExecOneSub(SfdPly *h);

int sfply_StatStop(SfdPly *h);

int sfply_StatPrep(SfdPly *h);

int sfply_StatStby(SfdPly *h);

int sfply_StatPlay(SfdPly *h);

int sfply_StatFin(SfdPly *h);

// src: DW4 src/cri/sfdply.c sfply_ExecOne
void sfply_ExecOne(SfdPly *h)  {
    int st = h->stat;
    long start;
    if (st < 1 || st > 4) return;
    if (h->pending == 0) return;
    *(volatile int *)&h->pending = 0;
    start = UTY_GetTmr();
    if (st >= 2 && st <= 4) {
        sfply_ExecOneSub(h);
    }
    st = h->stat;
    switch (st) {
    case 0:
        break;
    case 1:
        st = sfply_StatStop(h);
        break;
    case 2:
        st = sfply_StatPrep(h);
        break;
    case 3:
        st = sfply_StatStby(h);
        break;
    case 4:
        st = sfply_StatPlay(h);
        break;
    case 6:
        st = sfply_StatFin(h);
        break;
    }
    h->stat = st;
    SFTMR_AddTsum(&h->tmr.tsum[5], UTY_GetTmr() - start);
}

void sfply_ExecOneSub(SfdPly *h);

int sfply_StatStop(SfdPly *h);

int sfply_StatPrep(SfdPly *h);

int sfply_StatStby(SfdPly *h);

int sfply_StatPlay(SfdPly *h);

int sfply_StatFin(SfdPly *h);
