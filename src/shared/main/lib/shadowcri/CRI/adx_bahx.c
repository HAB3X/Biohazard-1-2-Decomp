// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE
/* From Shadow the Hedgehog's GameCube decomp (dev-camo/shadow-decomp, used with the owner's permission, PERMISSIONS.md round 3): its CRI C, recompiled for the PS2: src/CRI/adx_bahx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ahxexecfunc D_001EDCB4

#include "shadowcri/CRI/adx_b.h"

extern void (*ahxsetsjifunc)(void *ahx, void *sji);
extern void (*ahxsetdecsmplfunc)(void *ahx, Sint32 nsmpl);
extern void (*ahxtermsupplyfunc)(void *ahx);
extern void (*ahxexecfunc)(ADXB adxb);

void adxbahx_BssOrder(void **out);

void ADXB_AhxTermSupply(ADXB adxb);


/* One decode step of an AHX stream (through the registered hook). */
// src: SHADOWCRI src/CRI/adx_bahx.c ADXB_ExecOneAhx
void ADXB_ExecOneAhx(ADXB adxb) {
    ahxexecfunc(adxb);
}

void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 nsmpl);

void ADXB_SetAhxInSj(ADXB adxb, void *sji);
