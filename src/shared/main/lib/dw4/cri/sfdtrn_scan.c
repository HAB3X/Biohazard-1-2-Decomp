// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/sfdtrn.c sftrn_BuildAll
int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config) {
    if (config->fns[1] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 0);
        sftrn_BuildSystem(hn, config);
    } else if (config->fns[2] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 1);
        sftrn_BuildVideo(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    } else if (config->fns[3] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 2);
        sftrn_BuildAudio(hn, config);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else if (config->fns[8] != 0) {
        sftrn_ConnTrnBuf0(hn, 0, 7);
        sftrn_BuildUsr(hn, config);
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
        hn->cond2[SFD_COND_VIDEO] = 0;
    } else {
        return -1;
    }
    return 0;
}


// src: DW4 src/cri/sfdtrn.c sftrn_BuildSystem
void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn((char *)hn, 0, 1);
    if (config->fns[2] != 0) {
        sftrn_ConnTrnBufV(hn, 1, 1);
        sftrn_BuildVideo(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
        hn->cond2[SFD_COND_VIDEO] = 0;
    }
    if (config->fns[3] != 0) {
        sftrn_ConnTrnBufA(hn, 1, 2);
        sftrn_BuildAudio(hn, config);
    } else {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
        hn->cond2[SFD_COND_AUDIO] = 0;
    }
    if (config->fns[8] != 0) {
        sftrn_ConnTrnBufU(hn, 1, 7);
        sftrn_BuildUsr(hn, config);
    }
}

void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config);

void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to);

void sftrn_ConnTrnBuf(char *ctx, int from, int slot, int to);

void sftrn_ConnBufTrn(char *ctx, int from, int to);


// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrSetup
int SFTRN_CallTrSetup(void *sfd, int k) {
    SfdPly *hn = sfd;
    int i;
    int r = 0;
    SfdTrnSlot *s = hn->trn;
    for (i = 0; i < 9; i++) {
        SfdTrnFn *t = (s++)->fns;
        if (t == 0) continue;
        r = t[k](hn, 0, 0, 0);
        if (r != 0) break;
    }
    return r;
}


// src: DW4 src/cri/sfdtrn.c SFTRN_CallTrtTrif
int SFTRN_CallTrtTrif(void *sfd, int index, int k, int a, int b) {
    SfdPly *hn = sfd;
    SfdPly *p = (SfdPly *)((char *)hn + index * 0x44);
    SfdTrnFn *fns = p->trn[0].fns;
    if (fns == 0) {
        return 0;
    }
    return fns[k](hn, a, b, 0);
}

void SFTRN_SetPrepFlg(void *sfd, int index, int value);

int SFTRN_GetPrepFlg(void *sfd, int index);

void SFTRN_SetTermFlg(void *sfd, int index, int value);

int SFTRN_GetTermFlg(void *sfd, int index);

int SFTRN_IsSetup(void *sfd, int index);
