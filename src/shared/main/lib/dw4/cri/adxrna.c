// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define ADXMSG_PrintErr scePrintf
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxmsg.h"


// src: DW4 src/cri/adxrna.c ADXPS2_SetupVoice
void ADXPS2_SetupVoice(int nste, int nmono) {
    PS2RNA_SetupVoice(nste, nmono);
}


// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjtmp
unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_DATA) >> 1;
}


// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjtmp
unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch) {
    SfdSj *sj = adxt->rna->psj[ch]->sjuni;
    return (unsigned int)sj->vtbl->getNumData(sj, SJ_LIN_FREE) >> 1;
}


// src: DW4 src/cri/adxrna.c ADXPS2_GetNumDataSjiop
unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_DATA) >> 1;
}


// src: DW4 src/cri/adxrna.c ADXPS2_GetNumRoomSjiop
unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch) {
    return (unsigned int)SJRMT_GetNumData(adxt->rna->psj[ch]->sjrmt, SJ_LIN_FREE) >> 1;
}


// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_SendOutMode(outmode);
}


// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) __asm__("ADXPS2_BeginDolbyDigital");
void ADXPS2_StartAux(void) {
    PS2RNA_StartAux();
}


// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
void ADXPS2_StopAux(void) __asm__("ADXPS2_EndDolbyDigital");
void ADXPS2_StopAux(void) {
    PS2RNA_StopAux();
}


// src: DW4 src/cri/adxrna.c ADXPS2_RestoreIopSnd
void ADXPS2_RestoreIopSnd(AdxtObj *adxt, int sw) {
    PS2RNA_SetAuxSw(adxt->rna, sw);
}

void ADXPS2_BeginDolbyDigital(AdxtObj *adxt, int sw);

void ADXPS2_EndDolbyDigital(AdxtObj *adxt);

void ADXPS2_OpenPort(unsigned int port);

void ADXPS2_ClosePort(unsigned int port);

int ADXPS2_IsPortOpen(unsigned int port);


// src: DW4 src/cri/adxrna.c ADXRNA_Init
void ADXRNA_Init(void) {
    PS2RNA_Init();
}


// src: DW4 src/cri/adxrna.c ADXRNA_Finish
void ADXRNA_Finish(void) {
    PS2RNA_Finish();
}


// src: DW4 src/cri/adxrna.c ADXRNA_EntryErrFunc
void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj) {
}


// src: DW4 src/cri/adxrna.c ADXRNA_Create
Ps2Rna *ADXRNA_Create(SfdSj **sjo, int maxnch) {
    return PS2RNA_Create(sjo, maxnch);
}


// src: DW4 src/cri/adxrna.c ADXRNA_Destroy
void ADXRNA_Destroy(Ps2Rna *rna) {
    PS2RNA_SetPlaySw(rna, 0);
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_Destroy(rna);
}


// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}


// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

void ADXRNA_SetTransSw(Ps2Rna *rna, int sw);


// src: DW4 src/cri/adxrna.c ADXRNA_SetPlaySw
void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw) {
    PS2RNA_SetPlaySw(rna, sw);
}


// src: DW4 src/cri/adxrna.c ADXRNA_GetTime
void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale) {
    PS2RNA_GetTime(rna, ncount, tscale);
}


// src: DW4 src/cri/adxrna.c ADXRNA_GetNumData
int ADXRNA_GetNumData(Ps2Rna *rna) {
    return PS2RNA_GetNumData(rna);
}


// src: DW4 src/cri/adxrna.c ADXRNA_GetNumRoom
int ADXRNA_GetNumRoom(Ps2Rna *rna) {
    return PS2RNA_GetNumRoom(rna);
}


extern char D_0021C9A8[];
// src: DW4 src/cri/adxrna.c ADXRNA_GetStat
void ADXRNA_GetStat(void) {
    ADXMSG_PrintErr(D_0021C9A8 /* "ADXRNA_GetStat: not implemented\n" */);
    for (;;) {
    }
}


// src: DW4 src/cri/adxrna.c ADXRNA_ExecServer
void ADXRNA_ExecServer(void) {
    PS2RNA_ExecServer();
}


// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}


// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}


// src: DW4 src/cri/adxrna.c ADXRNA_SetSfreq
void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq) {
    PS2RNA_SetSfreq(rna, sfreq);
}

void ADXRNA_SetOutVol(Ps2Rna *rna, int vol);

void ADXRNA_SetOutPan(Ps2Rna *rna, int ch, int pan);

void ADXRNA_SetOutBalance(Ps2Rna *rna, int balance);

void ADXRNA_SetBitPerSmpl(Ps2Rna *rna, int bps);

int ADXRNA_GetSfreq(Ps2Rna *rna);

int ADXRNA_GetOutVol(Ps2Rna *rna);

int ADXRNA_GetOutPan(Ps2Rna *rna, int ch);

int ADXRNA_GetOutBalance(Ps2Rna *rna);

int ADXRNA_GetBitPerSmpl(void);

int ADXRNA_DiscardData(Ps2Rna *rna, int nsmpl);

void ADXRNA_ClearBuf(void);

void ADXRNA_SetPcmType(void);

void ADXRNA_SetOutMode(int mode);

int ADXRNA_GetOutMode(void);

void ADXRNA_SetTotalNumSmpl(Ps2Rna *rna, int nsmpl);

void ADXRNA_SetWavFname(void);

int ADXRNA_SetStmHdInfo(Ps2Rna *rna, char *info);
