// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sftrn_CallTrEntry(SfdTrnModules *modules, int k);
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns);
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config);
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config);
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);
void sftrn_ConnTrnBuf(char *ctx, int from, int slot, int to);
void sftrn_ConnBufTrn(char *ctx, int from, int to);

int SFTRN_Init(SfdTrnModules *dst, SfdTrnModules *src);

int SFTRN_Finish(SfdTrnModules *modules);

int sftrn_CallTrEntry(SfdTrnModules *modules, int k);

void SFTRN_InitHn(void *sfd, SfdTrnSlot *s, SfdCrePrm *prm, int arg);

void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns);

int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config);

void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);


// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf
void sftrn_ConnTrnBuf(char *ctx, int from, int slot, int to) {
    int off44 = from * 0x44;
    ((SfdPly *)(ctx + off44))->trn[0].bufOut[slot] = to;
    /* matching construct: manual — advancing ctx in place reproduces retail's register reuse */
    ctx += to * 0x74;
    ((SfdPly *)ctx)->buf[0].inTr = from;
}


// src: DW4 src/cri/sfdtrn.c sftrn_ConnBufTrn
void sftrn_ConnBufTrn(char *ctx, int from, int to) {
    /* matching construct: manual — byte offsets in int temporaries keep ctx as the first addu operand */
    int off44 = to * 0x44;
    int off74 = from * 0x74;
    ((SfdPly *)(ctx + off44))->trn[0].bufIn = from;
    ((SfdPly *)(ctx + off74))->buf[0].outTr = to;
}

int SFTRN_CallTrSetup(void *sfd, int k);

int SFTRN_CallTrtTrif(void *sfd, int index, int k, int a, int b);


// src: DW4 src/cri/sfdtrn.c SFTRN_SetPrepFlg
void SFTRN_SetPrepFlg(void *sfd, int index, int value) {
    SfdPly *hn = sfd;
    hn = (SfdPly *)((char *)hn + index * 0x44);
    hn->trn[0].prepFlg = value;
}


// src: DW4 src/cri/sfdtrn.c SFTRN_GetPrepFlg
int SFTRN_GetPrepFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    hn = (SfdPly *)((char *)hn + index * 0x44);
    return hn->trn[0].prepFlg;
}

void SFTRN_SetTermFlg(void *sfd, int index, int value);


// src: DW4 src/cri/sfdtrn.c SFTRN_GetTermFlg
int SFTRN_GetTermFlg(void *sfd, int index) {
    SfdPly *hn = sfd;
    hn = (SfdPly *)((char *)hn + index * 0x44);
    return hn->trn[0].termFlg;
}


// src: DW4 src/cri/sfdtrn.c SFTRN_IsSetup
int SFTRN_IsSetup(void *sfd, int index) {
    SfdPly *hn = sfd;
    hn = (SfdPly *)((char *)hn + index * 0x44);
    return hn->trn[0].fns != 0;
}
