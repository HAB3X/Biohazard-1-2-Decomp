// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_bahx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_bahx.h"
#include "sf3/private/libadxe/adx_bsc.h"

#include "sf3/sj.h"

extern void (*ac3setsjifunc)(Sint32, SJ);
extern void (*ac3termsupplyfunc)(Sint32);
extern Sint32 ac3execfunc;
extern Sint32 padding;
extern void (*ahxsetsjifunc)(Sint32, SJ);
extern void (*ahxsetdecsmplfunc)(Sint32, Sint32);
extern void (*ahxtermsupplyfunc)(Sint32);
extern Sint32 ahxexecfunc;


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAc3InSj
void ADXB_SetAc3InSj(ADXB adxb, SJ sj) {
    Sint32 unkBC = adxb->unkBC;

    if (unkBC != 0) {
        ac3setsjifunc(unkBC, sj);
    }
}


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAc3DecSmpl
void ADXB_SetAc3DecSmpl(ADXB adxb, Sint32 samples) {
    adxb->ac3_dec_samples = samples;
    adxb->ac3_dec_frames = samples / 1536;
}


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_Ac3TermSupply
void ADXB_Ac3TermSupply(ADXB adxb) {
    if (adxb->unkBC != 0) {
        ac3termsupplyfunc(adxb->unkBC);
    }
}

#if defined(TARGET_PS2)
#else
void ADXB_ExecOneAc3(ADXB adxb);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXB_DecodeHeaderAc3(ADXB, void*, Sint32);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXB_CheckAc3(void*);
#endif


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAhxInSj
void ADXB_SetAhxInSj(ADXB adxb, SJ sj) {
    if (adxb->unkB0 != 0) {
        ahxsetsjifunc(adxb->unkB0, sj);
    }
}


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_SetAhxDecSmpl
void ADXB_SetAhxDecSmpl(ADXB adxb, Sint32 samples) {
    if (adxb->unkB0 != 0) {
        ahxsetdecsmplfunc(adxb->unkB0, samples);
    }

    adxb->ahx_dec_samples = samples;
    adxb->ahx_dec_frames = samples / 96;
}

#if defined(TARGET_PS2)
#else
void ADXB_ExecOneAhx(ADXB adxb);
#endif


// src: SF3 src/anniversary/cri/libadxe/adx_bahx.c ADXB_AhxTermSupply
void ADXB_AhxTermSupply(ADXB adxb) {
    if (adxb->unkB0 != 0) {
        ahxtermsupplyfunc(adxb->unkB0);
    }
}
