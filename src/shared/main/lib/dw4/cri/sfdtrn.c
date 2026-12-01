// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtrn.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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


// src: DW4 src/cri/sfdtrn.c SFTRN_Init
int SFTRN_Init(SfdTrnModules *dst, SfdTrnModules *src) {
    *dst = *src;
    return sftrn_CallTrEntry(src, 0);
}


// src: DW4 src/cri/sfdtrn.c SFTRN_Finish
int SFTRN_Finish(SfdTrnModules *modules) {
    return sftrn_CallTrEntry(modules, 1);
}


// src: DW4 src/cri/sfdtrn.c sftrn_CallTrEntry
int sftrn_CallTrEntry(SfdTrnModules *modules, int k) {
    SfdTrnFn **tbl = modules->fns;
    int i;
    int r = 0;
    for (i = 0; i < 15; i++) {
        SfdTrnFn *t = *tbl++;
        if (t == 0) break;
        r = t[k](0, 0, 0, 0);
        if (r != 0) break;
    }
    return r;
}


// src: DW4 src/cri/sfdtrn.c SFTRN_InitHn
void SFTRN_InitHn(void *sfd, SfdTrnSlot *s, SfdCrePrm *prm, int arg) {
    SfdPly *hn = sfd;
    SfdTrnConfig *config = prm->trnConfig;
    int i;
    for (i = 0; i < 9; i++) {
        s[i].hn.obj = 0;
        sftrn_InitTrData(&s[i], config->fns[i]);
    }
    if (sftrn_BuildAll(hn, config) != 0) {
        sfd_ReportError(hn, 0xFF000302);
    }
}


// src: DW4 src/cri/sfdtrn.c sftrn_InitTrData
void sftrn_InitTrData(SfdTrnSlot *slot, SfdTrnFn *fns) {
    int i;
    slot->termFlg = 0;
    slot->prepFlg = 0;
    slot->fns = fns;
    slot->bufIn = 8;
    /* The three nops in the retail loop are the EE short-loop padding the toolchain inserts, not source. */
    for (i = 2; i >= 0; i--) {
        slot->bufOut[i] = 8;
    }
    slot->readTot = -1;
}

int sftrn_BuildAll(SfdPly *hn, SfdTrnConfig *config);

void sftrn_BuildSystem(SfdPly *hn, SfdTrnConfig *config);


// src: DW4 src/cri/sfdtrn.c sftrn_BuildVideo
void sftrn_BuildVideo(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn((char *)hn, 1, 2);
    sftrn_ConnTrnBuf0(hn, 2, 3);
    if (config->fns[4] != 0) {
        sftrn_ConnBufTrn((char *)hn, 3, 4);
        sftrn_ConnTrnBuf0(hn, 4, 5);
        sftrn_ConnBufTrn((char *)hn, 5, 6);
        return;
    }
    sftrn_ConnBufTrn((char *)hn, 3, 6);
}


// src: DW4 src/cri/sfdtrn.c sftrn_BuildAudio
void sftrn_BuildAudio(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn((char *)hn, 2, 3);
    sftrn_ConnTrnBuf0(hn, 3, 4);
    if (config->fns[5] != 0) {
        sftrn_ConnBufTrn((char *)hn, 4, 5);
        sftrn_ConnTrnBuf0(hn, 5, 6);
        sftrn_ConnBufTrn((char *)hn, 6, 7);
        return;
    }
    sftrn_ConnBufTrn((char *)hn, 4, 7);
}


// src: DW4 src/cri/sfdtrn.c sftrn_BuildUsr
void sftrn_BuildUsr(SfdPly *hn, SfdTrnConfig *config) {
    sftrn_ConnBufTrn((char *)hn, 7, 8);
}


// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBuf0
void sftrn_ConnTrnBuf0(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf((char *)hn, from, 0, to);
}


// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufV
void sftrn_ConnTrnBufV(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf((char *)hn, from, 0, to);
}


// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufA
void sftrn_ConnTrnBufA(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf((char *)hn, from, 1, to);
}


// src: DW4 src/cri/sfdtrn.c sftrn_ConnTrnBufU
void sftrn_ConnTrnBufU(SfdPly *hn, int from, int to) {
    sftrn_ConnTrnBuf((char *)hn, from, 2, to);
}

void sftrn_ConnTrnBuf(char *ctx, int from, int slot, int to);

void sftrn_ConnBufTrn(char *ctx, int from, int to);

int SFTRN_CallTrSetup(void *sfd, int k);

int SFTRN_CallTrtTrif(void *sfd, int index, int k, int a, int b);

void SFTRN_SetPrepFlg(void *sfd, int index, int value);

int SFTRN_GetPrepFlg(void *sfd, int index);

void SFTRN_SetTermFlg(void *sfd, int index, int value);

int SFTRN_GetTermFlg(void *sfd, int index);

int SFTRN_IsSetup(void *sfd, int index);
