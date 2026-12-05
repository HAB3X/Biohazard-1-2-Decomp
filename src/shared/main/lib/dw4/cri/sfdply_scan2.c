// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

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

extern SfdPly *sfply_handles[8];

void sfply_ExecOne(SfdPly *h);

int sfply_ChkCrePara(SfdCrePrm *prm);

int sfply_SearchFreeHn(void);

SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);

void SFPLY_SetResetFlg(int on);

int sfply_TrStop(SfdPly *h);

int sfply_ResetHn(SfdPly *h);

// src: DW4 src/cri/sfdply.c SFD_ExecOne
int SFD_ExecOne(void *sfd)  {
    SfdPly *h = sfd;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000138);
    }
    h->pending = 1; /* Outbreak's marks a change for the server */
    sfply_ExecOne(h);
    return 0;
}

void sfply_ExecOne(SfdPly *h);

// src: DW4 src/cri/sfdply.c SFD_Create
void *SFD_Create(SfdCrePrm *prm, int arg)  {
    SfdPly **handles = sfply_handles;
    int slot;
    SfdPly *h;
    /* Outbreak's reports a bad parameter itself and no error when no handle is free */
    if (sfply_ChkCrePara(prm) != 0) {
        sfd_ReportError(0, 0xFF000203);
        return 0;
    }
    slot = sfply_SearchFreeHn();
    if (slot == -1) {
        return 0;
    }
    h = sfply_InitHn(prm, arg);
    handles[slot] = h;
    return h;
}

int sfply_ChkCrePara(SfdCrePrm *prm);

int sfply_SearchFreeHn(void);

SfdPly *sfply_InitHn(SfdCrePrm *prm, int arg);

void SFLIB_LockCs(int *cs);

void SFLIB_UnlockCs(int *cs);

// src: DW4 src/cri/sfdply.c SFPLY_Stop
int SFPLY_Stop(void *sfd)  {
    SfdPly *h = sfd;
    int cs;
    int result;
    if (h->stat == 1) {
        return 0;
    }
    result = sfply_TrStop(h);
    if (result != 0) {
        return result;
    }
    /* Outbreak's resets the handle inside the library's lock and leaves the states to sfply_ResetHn */
    SFLIB_LockCs(&cs);
    SFPLY_SetResetFlg(1);
    result = sfply_ResetHn(h);
    SFPLY_SetResetFlg(0);
    SFLIB_UnlockCs(&cs);
    return result;
}

void SFPLY_SetResetFlg(int on);

int sfply_TrStop(SfdPly *h);

int sfply_ResetHn(SfdPly *h);

// src: DW4 src/cri/sfdply.c SFD_TermSupply
int SFD_TermSupply(void *sfd)  {
    SfdPly *h = sfd;
    int id;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000135);
    }
    id = h->trn[0].bufOut[0];
    SFBUF_SetTermFlg(h, id, 1); /* Outbreak's sets it again when it is set */
    h->pending = 1;
    return 0;
}
