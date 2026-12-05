// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c. */
#define AXRNA_DiscardData PS2RNA_SetBitPerSmpl
#define AXRNA_SetAdjsfreqFlg func_0012C5A8
#define fn_8004ED3C func_00132C70
#include "fzero/types.h"

extern u32 AXRNA_SetAdjsfreqFlg(void);
extern u32 AXRNA_DiscardData(void);

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED3C
void fn_8004ED3C(void) {
    AXRNA_SetAdjsfreqFlg();
}

// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED84
void ADXRNA_SetBitPerSmpl(void) {
    AXRNA_DiscardData();
}
