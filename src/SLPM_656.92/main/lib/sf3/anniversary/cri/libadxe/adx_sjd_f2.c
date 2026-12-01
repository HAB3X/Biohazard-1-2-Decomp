// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_sjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define ADXB_GetBlkSmpl func_00124BA8
#define ADXB_GetSfreq func_00124B30
#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj func_00122CB0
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

void adxsjd_clear(ADXSJD sjd);

ADXSJD ADXSJD_Create(SJ sj, Sint32 maxnch, SJ* sjo);

void ADXSJD_Destroy(ADXSJD sjd);

Sint8 ADXSJD_GetStat(ADXSJD sjd);


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj) {
    sjd->sji = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}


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

void adxsjd_decode_exec(ADXSJD sjd);

void ADXSJD_ExecHndl(ADXSJD sjd);

void ADXSJD_ExecServer();


Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd);



void ADXSJD_SetLnkSw(ADXSJD sjd, Sint32 sw);





void ADXSJD_EntryTrapFunc(ADXSJD sjd, void (*func)(void*), void* obj);

void ADXSJD_SetTrapNumSmpl(ADXSJD sjd, Sint32 samples);


void ADXSJD_SetTrapCnt(ADXSJD sjd, Sint32 cnt);


void ADXSJD_SetTrapDtLen(ADXSJD sjd, Sint32 dt_len);


Sint32 ADXSJD_GetFormat(ADXSJD sjd);


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetSfreq
Sint32 ADXSJD_GetSfreq(ADXSJD sjd) {
    return ADXB_GetSfreq(sjd->adxb);
}

Sint32 ADXSJD_GetNumChan(ADXSJD sjd);

Sint32 ADXSJD_GetOutBps(ADXSJD sjd);


// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetBlkSmpl
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd) {
    return ADXB_GetBlkSmpl(sjd->adxb);
}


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


