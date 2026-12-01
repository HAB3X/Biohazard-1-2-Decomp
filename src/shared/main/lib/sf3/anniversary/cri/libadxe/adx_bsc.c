// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_bsc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_bahx.h"
#include "sf3/private/libadxe/adx_baif.h"
#include "sf3/private/libadxe/adx_bau.h"
#include "sf3/private/libadxe/adx_bsc.h"
#include "sf3/private/libadxe/adx_bsps.h"
#include "sf3/private/libadxe/adx_bwav.h"
#include "sf3/private/libadxe/adx_dcd.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_xpnd.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/stdio.h"
#include "sf3/string.h"

#define ADXB_MAX_OBJ 16
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern Char8* skg_build;
extern Sint32 skg_init_count;
extern Sint32 skg_err_func;
extern Sint32 skg_err_obj;
extern void (*ahxsetextfunc)(Sint32, Sint16*);
extern Sint32 pl2encodefunc;
extern void (*pl2resetfunc)();
extern Sint16 adxb_def_k0;
extern Sint16 adxb_def_km;
extern Sint16 adxb_def_ka;
extern ADXB_OBJ adxb_obj[ADXB_MAX_OBJ];

void ADXB_Destroy(ADXB adxb);
Sint32 adxb_get_key(ADXB adxb, Uint8 arg1, Uint8 arg2, Sint32 arg3, Sint16* arg4, Sint16* arg5, Sint16* arg6);





Sint32 SKG_Init();


#if defined(TARGET_PS2)
void SKG_GenerateKey(void*, Sint32, Sint16*, Sint16*, Sint16*);
#else

void SKG_GenerateKey(void*, Sint32, Sint16*, Sint16*, Sint16*);
#endif




void ADXB_Init();

#if defined(TARGET_PS2)
void ADXB_Finish();
#else
#endif

void* adxb_DefGetWr(void* object, Sint32* arg1, Sint32* arg2, Sint32* arg3);

void adxb_DefAddWr(void* object, Sint32 arg1, Sint32 arg2);

ADXB ADXB_Create(Sint32 arg0, void* arg1, Sint32 arg2, Sint32 arg3);

void ADXB_Destroy(ADXB adxb);

Sint32 ADXB_DecodeHeaderAdx(ADXB adxb, void* header, Sint32 len);

Sint32 ADXB_DecodeHeader(ADXB adxb, void* header, Sint32 len);

void ADXB_EntryGetWrFunc(ADXB adxb, void* (*get_wr)(void*, ptrdiff_t*, Sint32*, Sint32*), void* object);


void* ADXB_GetPcmBuf(ADXB adxb);

Sint32 ADXB_GetFormat(ADXB adxb);

Sint32 ADXB_GetSfreq(ADXB adxb);

Sint32 ADXB_GetNumChan(ADXB adxb);



// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetOutBps
Sint32 ADXB_GetOutBps(ADXB adxb) {
    Sint16 format;
    Sint16 temp_v1;
    Sint32 var_v0;

    format = adxb->format;

    if (format == 0) {
        return 16;
    }

    if (format == 2) {
        temp_v1 = adxb->unk9A;

        if (temp_v1 == format) {
            return 4;
        }

        return (temp_v1 == 1) ? 8 : 16;
    }

    if (format == 1) {
        temp_v1 = adxb->unk9A;
        return (temp_v1 == 2) ? 4 : 16;
    }

    return 16;
}

Sint32 ADXB_GetBlkSmpl(ADXB adxb);


Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);



Sint32 ADXB_GetNumLoop(ADXB adxb);






// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetAinfLen
Sint32 ADXB_GetAinfLen(ADXB adxb) {
    return adxb->unkC8;
}


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetDefOutVol
Sint16 ADXB_GetDefOutVol(ADXB adxb) {
    return adxb->unkDC;
}


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetDefPan
Sint16 ADXB_GetDefPan(ADXB adxb, Sint32 arg1) {
    return adxb->unkDE[arg1];
}







extern char D_0021B830[];
// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c adxb_get_key
Sint32 adxb_get_key(ADXB adxb, Uint8 arg1, Uint8 arg2, Sint32 arg3, Sint16* arg4, Sint16* arg5, Sint16* arg6) {
    Char8 sp[9];

    if (arg1 >= 4) {
        if (arg2 >= 0x10) {
            sprintf(sp, D_0021B830 /* "%08X" */, arg3);
            SKG_GenerateKey(sp, 8, arg4, arg5, arg6);
        } else if (arg2 >= 8) {
            if ((adxb->unk9C == 0) && (adxb->unk9E == 0) && (adxb->unkA0 == 0)) {
                adxb->unk9C = adxb_def_k0;
                adxb->unk9E = adxb_def_km;
                adxb->unkA0 = adxb_def_ka;
            }

            *arg4 = adxb->unk9C;
            *arg5 = adxb->unk9E;
            *arg6 = adxb->unkA0;
        } else {
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
        }
    } else {
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
    }

    return 0;
}


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_GetStat
Sint32 ADXB_GetStat(ADXB adxb) {
    return adxb->stat;
}


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_EntryData
void ADXB_EntryData(ADXB adxb, Sint32 arg1, Sint32 arg2) {
    if (adxb->format == 0) {
        adxb->unk48.unk0 = arg1;
        adxb->unk48.unk4 = arg2 / adxb->block_size;
        adxb->unk74 = 0;
        adxb->dec_num_sample = 0;
        adxb->dec_data_len = 0;
    } else {
        adxb->unk48.unk0 = arg1;
        adxb->unk48.unk4 = arg2 / ((adxb->sample_bitdepth / 8) * adxb->channel_count);
        adxb->unk74 = 0;
        adxb->dec_num_sample = 0;
        adxb->dec_data_len = 0;
    }
}


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_Start
void ADXB_Start(ADXB adxb) {
    if (adxb->stat == 0) {
        adxb->stat = 1;
    }
}

void ADXB_Stop(ADXB adxb);

void ADXB_Reset(ADXB adxb);

Sint32 ADXB_GetDecDtLen(ADXB adxb);

Sint32 ADXB_GetDecNumSmpl(ADXB adxb);


#if defined(TARGET_PS2)
#else
void ADXB_EvokeExpandMono(ADXB adxb, Sint32 arg1);
#endif

void ADXB_EvokeExpandSte(ADXB adxb, Sint32 arg1);

#if defined(TARGET_PS2)
#else
void ADXB_EvokeExpandPl2(ADXB adxb, Sint32 arg1);
#endif

void ADXB_EvokeDecode(ADXB adxb);

void memcpy2(void* dest, const void* src, Sint32 count);

void ADXB_CopyExtraBufSte(void* arg0, Sint32 arg1, Sint32 arg2, Sint32 arg3);

#if defined(TARGET_PS2)
#else
void ADXB_CopyExtraBufMono(void* arg0, Sint32 arg1, Sint32 arg2, Sint32 arg3);
#endif

void ADXB_EndDecode(ADXB adxb);

void ADXB_ExecOneAdx(ADXB adxb);


// src: SF3 src/anniversary/cri/libadxe/adx_bsc.c ADXB_ExecHndl
void ADXB_ExecHndl(ADXB adxb) {
    if (adxb->format == 0) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->format == 10) {
        ADXB_ExecOneAhx(adxb);
    } else if (adxb->format == 2) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->format == 3) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->format == 4) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->format == 1) {
        ADXB_ExecOneWav(adxb);
    } else if (adxb->format == 15) {
        ADXB_ExecOneAc3(adxb);
    }
}

