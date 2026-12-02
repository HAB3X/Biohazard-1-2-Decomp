// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* From Resident Evil 4's GameCube decomp (adonis-singh/re4, used at the owner's word, PERMISSIONS.md round 4): its CRI C, recompiled for the PS2: src/lib/adx_rnaa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ADXERR_CallErrFunc1 scePrintf
#define ADXRNA_GetStat func_0013EDC8
#include "re4cri/cri_xpt.h"

typedef struct AXRNA_OBJ *AXRNA;

extern void AXRNA_SetAdjsfreqFlg(AXRNA rna, Sint32 flg);
extern void AXRNA_SetStmHdInfo(AXRNA rna, void *hdinfo);
extern void AXRNA_DiscardData(AXRNA rna, Sint32 nsmpl);
extern void AXRNA_SetBitPerSmpl(AXRNA rna, Sint32 bps);
extern void AXRNA_SetOutPan(AXRNA rna, Sint32 ch, Sint32 pan);
extern void AXRNA_SetOutVol(AXRNA rna, Sint32 vol);
extern void AXRNA_SetSfreq(AXRNA rna, Sint32 sfreq);
extern void AXRNA_SetNumChan(AXRNA rna, Sint32 nch);
extern void AXRNA_ExecServer(void);
extern Sint32 AXRNA_GetNumRoom(AXRNA rna);
extern Sint32 AXRNA_GetNumData(AXRNA rna);
extern void AXRNA_SetPlaySw(AXRNA rna, Sint32 sw);
extern void AXRNA_SetTransSw(AXRNA rna, Sint32 sw);
extern void AXRNA_Destroy(AXRNA rna);
extern AXRNA AXRNA_Create(Sint32 nch, void *sj);
extern void AXRNA_EntryErrFunc(void (*func)(void *obj, Char8 *msg), void *obj);
extern void AXRNA_Finish(void);
extern void AXRNA_Init(void);
extern void ADXERR_CallErrFunc1(Char8 *msg);

void ADXRNA_SetAdjsfreqFlg(AXRNA rna, Sint32 flg);

Sint32 ADXRNA_SetStmHdInfo(AXRNA rna, void *hdinfo);

void ADXRNA_SetTotalNumSmpl(AXRNA rna, Sint32 nsmpl);

void ADXRNA_DiscardData(AXRNA rna, Sint32 nsmpl);

void ADXRNA_SetBitPerSmpl(AXRNA rna, Sint32 bps);

void ADXRNA_SetOutBalance(AXRNA rna, Sint32 bal);

void ADXRNA_SetOutPan(AXRNA rna, Sint32 ch, Sint32 pan);

void ADXRNA_SetOutVol(AXRNA rna, Sint32 vol);

void ADXRNA_SetSfreq(AXRNA rna, Sint32 sfreq);

void ADXRNA_SetNumChan(AXRNA rna, Sint32 nch);

void ADXRNA_ExecServer(void);

Sint32 ADXRNA_GetNumRoom(AXRNA rna);

Sint32 ADXRNA_GetNumData(AXRNA rna);

void ADXRNA_SetPlaySw(AXRNA rna, Sint32 sw);

void ADXRNA_SetTransSw(AXRNA rna, Sint32 sw);


/* dead-stripped by the linker; its message stays in .rodata */
extern char D_002261B8[];
// src: RE4CRI src/lib/adx_rnaa.c ADXRNA_GetStat
Sint32 ADXRNA_GetStat(AXRNA rna) {
	ADXERR_CallErrFunc1(D_002261B8 /* "ADXRNA_GetStat: not implemented\n" */);
	return 0;
}

void ADXRNA_Destroy(AXRNA rna);

AXRNA ADXRNA_Create(Sint32 nch, void *sj);

void ADXRNA_EntryErrFunc(void (*func)(void *obj, Char8 *msg), void *obj);

void ADXRNA_Finish(void);

void ADXRNA_Init(void);
