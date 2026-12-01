// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_sjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_bahx.h"
#include "sf3/private/libadxe/adx_bsc.h"
#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_dcd.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/sj_rbf.h"

#include "sf3/cri_xpts.h"
#include "sf3/sj.h"

#include "sf3/string.h"

extern void (*pl2setsfreqfunc)(ADXB, Sint32);
extern ADXSJD_OBJ adxsjd_obj[ADXSJD_MAX_OBJ];

void* adxsjd_get_wr(ADXSJD sjd, ptrdiff_t* arg1, Sint32* arg2, Sint32* arg3);

void ADXSJD_Init();

void ADXSJD_Finish();


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_clear
void adxsjd_clear(ADXSJD sjd) {
    sjd->trap_num_samples = -1;
    sjd->unk38 = SJCK_LEN_MAX;
    sjd->unk98 = 0;
    sjd->unk2C = 0;
    sjd->unk30 = 0;
    sjd->unk34 = 0;
    sjd->trap_count = 0;
    sjd->trap_dt_len = 0;
    sjd->unk3 = 0;
}

ADXSJD ADXSJD_Create(SJ sj, Sint32 maxnch, SJ* sjo);

void ADXSJD_Destroy(ADXSJD sjd);

Sint8 ADXSJD_GetStat(ADXSJD sjd);

void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);


void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 max_samples);

void ADXSJD_TermSupply(ADXSJD sjd);

void ADXSJD_Start(ADXSJD sjd);

void ADXSJD_Stop(ADXSJD sjd);

void adxsjd_decode_prep(ADXSJD sjd);

void* adxsjd_get_wr(ADXSJD sjd, ptrdiff_t* arg1, Sint32* arg2, Sint32* arg3);

#define READ_MAGIC(ptr) ((((Uint8*)(ptr))[1] | ((Uint16*)(ptr))[0] << 8) & 0xFFFF)

#if defined(TARGET_PS2)
#else

void adxsjd_decexec_start(ADXSJD sjd);
#endif

void adxsjd_decexec_end(ADXSJD sjd);

#if defined(TARGET_PS2)
#else
void adxsjd_decexec_extra(ADXSJD sjd);
#endif


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c adxsjd_decode_exec
void adxsjd_decode_exec(ADXSJD sjd) {
    ADXB adxb = sjd->adxb;
    Sint16 format;

    if (ADXB_GetStat(adxb) == 0) {
        adxsjd_decexec_start(sjd);
    }

    ADXB_ExecHndl(adxb);

    if (ADXB_GetStat(adxb) == 3) {
        adxsjd_decexec_end(sjd);
    }

    format = adxb->format;

    if ((format == 0xA) || (format == 0x14) || (format == 0xB) || (format == 0xF)) {
        adxsjd_decexec_extra(sjd);
    }
}


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_ExecHndl
void ADXSJD_ExecHndl(ADXSJD sjd) {
    Sint8 state = sjd->state;

    if (state == 2) {
        adxsjd_decode_exec(sjd);
    } else if (state == 1) {
        adxsjd_decode_prep(sjd);
    }
}

void ADXSJD_ExecServer();


Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd);



void ADXSJD_SetLnkSw(ADXSJD sjd, Sint32 sw);





void ADXSJD_EntryTrapFunc(ADXSJD sjd, void (*func)(void*), void* obj);

void ADXSJD_SetTrapNumSmpl(ADXSJD sjd, Sint32 samples);


void ADXSJD_SetTrapCnt(ADXSJD sjd, Sint32 cnt);


void ADXSJD_SetTrapDtLen(ADXSJD sjd, Sint32 dt_len);


Sint32 ADXSJD_GetFormat(ADXSJD sjd);

Sint32 ADXSJD_GetSfreq(ADXSJD sjd);

Sint32 ADXSJD_GetNumChan(ADXSJD sjd);

Sint32 ADXSJD_GetOutBps(ADXSJD sjd);

Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd);


Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);


Sint32 ADXSJD_GetNumLoop(ADXSJD sjd);


#if defined(TARGET_PS2)
#else
Sint32 ADXSJD_GetLpStartPos(ADXSJD sjd);
#endif


#if defined(TARGET_PS2)
#else
Sint32 ADXSJD_GetLpEndPos(ADXSJD sjd);
#endif

#if defined(TARGET_PS2)
#else
Sint32 ADXSJD_GetLpEndOfst(ADXSJD sjd);
#endif


Sint32 ADXSJD_GetDefOutVol(ADXSJD sjd);

Sint16 ADXSJD_GetDefPan(ADXSJD sjd, Sint32 arg1);




#if defined(TARGET_PS2)
#else
Sint32 ADXSJD_GetSpsdInfo(ADXSJD sjd);
#endif


