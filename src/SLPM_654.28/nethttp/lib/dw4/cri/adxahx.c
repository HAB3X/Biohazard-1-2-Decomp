// cc: ee-gcc2.9-991111 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxahx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define adxb_ahx_execfn D_00718684

#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"

#define ADXB_AHX_FRMSMPL 96

extern void (*adxb_ahx_setsjifn)(void *ahx, SfdSj *sji);
extern void (*adxb_ahx_setdecsmplfn)(void *ahx, int nsmpl);
extern void (*adxb_ahx_termsupplyfn)(void *ahx);
extern void (*adxb_ahx_execfn)(AdxbObj *adxb);

void ADXB_SetAhxInSj(AdxbObj *adxb, SfdSj *sji);

void ADXB_SetAhxDecSmpl(AdxbObj *adxb, int nsmpl);


// src: DW4 src/cri/adxahx.c ADXB_ExecOneAhx
void ADXB_ExecOneAhx(AdxbObj *adxb) __asm__("R_malloc_locked");
void ADXB_ExecOneAhx(AdxbObj *adxb) {
    adxb_ahx_execfn(adxb);
}

void ADXB_AhxTermSupply(AdxbObj *adxb);
