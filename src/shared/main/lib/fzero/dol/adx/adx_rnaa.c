// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c. */
#define AXRNA_SetBitPerSmpl func_0013EE20
#define AXRNA_SetOutPan func_0013EE28
#define AXRNA_SetOutVol func_0013EE30
#include "fzero/types.h"

extern u32 AXRNA_SetBitPerSmpl(void);
extern u32 AXRNA_SetOutPan(void);
extern struct AXRNAHandle;
extern void AXRNA_SetOutVol(struct AXRNAHandle *, s32);

// ADXRNA_ClearBuf: empty in retail (single blr).
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED80
void ADXRNA_ClearBuf(void) {
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDA4
void ADXRNA_GetSfreq(void) {
    AXRNA_SetBitPerSmpl();
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDC4
void ADXRNA_GetOutVol(void) {
    AXRNA_SetOutPan();
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004EDE4
void ADXRNA_GetOutPan(struct AXRNAHandle *handle, s32 value) {
    AXRNA_SetOutVol(handle, value);
}
