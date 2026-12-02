// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_rnaa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define AXRNA_SetBitPerSmpl func_0013EDC0

#include "shadowcri/CRI/adx_rna.h"

void ADXRNA_SetAdjsfreqFlg(AXRNA rna, Sint32 flg);

Sint32 ADXRNA_SetStmHdInfo(AXRNA rna, void *hdinfo);

void ADXRNA_SetTotalNumSmpl(AXRNA rna, Sint32 nsmpl);

Sint32 ADXRNA_DiscardData(AXRNA rna, Sint32 nsmpl);


/* Forwards the PCM bit depth. */
// src: SHADOWCRI src/CRI/adx_rnaa.c ADXRNA_SetBitPerSmpl
void ADXRNA_SetBitPerSmpl(AXRNA rna, Sint32 bps) {
    AXRNA_SetBitPerSmpl(rna, bps);
}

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

void ADXRNA_Destroy(AXRNA rna);

AXRNA ADXRNA_Create(SJ *sjo, Sint32 nch, void *work);

void ADXRNA_EntryErrFunc(void (*func)(void *obj, Char8 *msg), void *obj);

void ADXRNA_Finish(void);

void ADXRNA_Init(void);
