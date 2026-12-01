// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxrna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */
#define ADXPS2_RestoreIopSnd func_0012C2D8
#define ADXPS2_SendOutMode func_0012C290
#define ADXPS2_StartAux func_0012C2A8
#define ADXPS2_StopAux func_0012C2C0
#define ADXRNA_SetStartSmpl func_0012C470
#define ADXRNA_Start func_0012C378
#define ADXRNA_Stop func_0012C390
#define PS2RNA_SetNumChan func_0013EC38
#define PS2RNA_SetStartSmpl func_0013EC18
#define PS2RNA_Start func_0013E848
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxmsg.h"


void ADXPS2_SetupVoice(int nste, int nmono);


unsigned int ADXPS2_GetNumDataSjtmp(AdxtObj *adxt, int ch);


unsigned int ADXPS2_GetNumRoomSjtmp(AdxtObj *adxt, int ch);


unsigned int ADXPS2_GetNumDataSjiop(AdxtObj *adxt, int ch);


unsigned int ADXPS2_GetNumRoomSjiop(AdxtObj *adxt, int ch);


// src: DW4 src/cri/adxrna.c ADXPS2_SendOutMode
void ADXPS2_SendOutMode(int outmode) {
    PS2RNA_SendOutMode(outmode);
}


// src: DW4 src/cri/adxrna.c ADXPS2_StartAux
void ADXPS2_StartAux(void) {
    PS2RNA_StartAux();
}


// src: DW4 src/cri/adxrna.c ADXPS2_StopAux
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


void ADXRNA_Init(void);


void ADXRNA_Finish(void);


void ADXRNA_EntryErrFunc(AdxErrFunc func, void *obj);


Ps2Rna *ADXRNA_Create(SfdSj **sjo, int maxnch);


void ADXRNA_Destroy(Ps2Rna *rna);


// src: DW4 src/cri/adxrna.c ADXRNA_Start
void ADXRNA_Start(void) {
    PS2RNA_Start();
}


// src: DW4 src/cri/adxrna.c ADXRNA_Stop
void ADXRNA_Stop(Ps2Rna *rna) {
    PS2RNA_Stop(rna);
}

void ADXRNA_SetTransSw(Ps2Rna *rna, int sw);


void ADXRNA_SetPlaySw(Ps2Rna *rna, int sw);


void ADXRNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale);


int ADXRNA_GetNumData(Ps2Rna *rna);


int ADXRNA_GetNumRoom(Ps2Rna *rna);


extern char D_002235A8[];
void ADXRNA_GetStat(void);


void ADXRNA_ExecServer(void);


// src: DW4 src/cri/adxrna.c ADXRNA_SetStartSmpl
void ADXRNA_SetStartSmpl(void) {
    PS2RNA_SetStartSmpl();
}


// src: DW4 src/cri/adxrna.c ADXRNA_SetNumChan
void ADXRNA_SetNumChan(Ps2Rna *rna, int nch) {
    PS2RNA_SetNumChan(rna, nch);
}


void ADXRNA_SetSfreq(Ps2Rna *rna, int sfreq);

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
