// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_tlk.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define adxt_def_svrfreq D_001FDCD8
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_amp.h"
#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_dcd3.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_inis.h"
#include "sf3/private/libadxe/adx_rnap.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/adx_stmc.h"
#include "sf3/private/libadxe/lsc.h"
#include "sf3/private/libadxe/ps2_rna.h"
#include "sf3/private/libadxe/structs.h"

#include "sf3/cri_adxt.h"
#include "sf3/sj.h"

#include "sf3/string.h"

extern Sint32 adxt_time_mode;
extern Sint32 adxt_tsvr_enter_cnt;
extern Sint32 adxt_def_svrfreq;
extern void (*ahxdetachfunc)(ADXT);
extern void (*ac3detachfunc)(ADXT);
extern void (*ac3stopfunc)(ADXT);
extern void (*pl2detachfunc)(ADXT);
extern Sint32 adxt_time_adjust_cnt;
extern Sint32 adxt_time_adjust_sw;
extern Sint32 adxt_svrcnt;
extern Sint32 adxt_svrcnt_sjd;
extern Sint32 adxt_svrcnt_rna;
extern Sint32 adxt_svrcnt_adxf;
extern Sint32 adxt_svrcnt_adxstm;
extern Sint32 adxt_svrcnt_hndl;
extern Sint32 adxt_mviop_f;
extern Sint32 adxt_mviop_d;
extern Sint32 adxt_mvtmp_d;
extern Sint32 adxt_time_unit;
extern Float32 adxt_diff_av;


ADXT ADXT_Create(Sint32 maxnch, void* work, Sint32 worksize);


void adxt_detach_ahx(ADXT adxt);

void adxt_detach_ac3(ADXT adxt);

void adxt_detach_pl2(ADXT adxt);

void ADXT_Destroy(ADXT adxt);



void adxt_start_sj(ADXT adxt, SJ sj);

void adxt_start_stm(ADXT adxt, const Char8* fname, void* dir, s32 arg3, Sint32 file_sct);


void ADXT_StopWithoutLsc(ADXT adxt);

void ADXT_Stop(ADXT adxt);

Sint32 ADXT_GetStat(ADXT adxt);



void ADXT_GetTimeSfreq2(ADXT adxt, Sint32* ncount, Sint32* tscale);

void adxt_time_adjust_trap();

void ADXT_GetTime(ADX_TALK* adxt, Sint32* ncount, Sint32* tscale);




#if defined(TARGET_PS2)
#else
Sint32 ADXT_GetNumChan(ADXT adxt);
#endif







void ADXT_SetOutVol(ADXT adxt, Sint32 vol);






// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_SetDefSvrFreq
void ADXT_SetDefSvrFreq(Sint32 freq) {
    adxt_def_svrfreq = freq;
}





Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno);





void ADXT_ExecServer();









void ADXT_Pause(ADXT adxt, Sint32 sw);

Sint32 ADXT_GetStatPause(ADXT adxt);



void ADXT_SetTranspose(ADXT adxt, Sint32 transps, Sint32 detune);

void ADXT_GetTranspose(ADXT adxt, Sint32* transps, Sint32* detune);



void ADXT_SetDrctLvl(ADXT adxt, Sint32 drctlvl);


void ADXT_SetFx(ADXT adxt, Sint32 fxch, Sint32 fxlvl);

void ADXT_GetFx(ADXT adxt, Sint32* fxch, Sint32* fxlvl);

void ADXT_SetFilter(ADXT adxt, Sint32 coff, Sint32 q);

void ADXT_GetFilter(ADXT adxt, Sint32* coff, Sint32* q);




void ADXT_SetLnkSw(ADXT adxt, Sint32 sw);







void ADXT_SetOutputMono(Sint32 flag);



