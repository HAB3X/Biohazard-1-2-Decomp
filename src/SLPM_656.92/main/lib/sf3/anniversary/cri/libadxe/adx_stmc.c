// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_stmc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_stmc.h"
#include "sf3/private/libadxe/cri_cvfs.h"
#include "sf3/private/libadxe/svm.h"

#include "sf3/cri_adxt.h"
#include "sf3/sj.h"

#include "sf3/string.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ADXSTMF_MAX_OBJ 40

extern Sint32 adxstmf_rtim_ofst;
extern Sint32 adxstmf_rtim_num;
extern Sint32 adxstmf_nrml_ofst;
extern Sint32 adxstmf_nrml_num;
extern Sint32 volatile adxstmf_execsvr_flg;
extern Sint32 adxstmf_num_rtry;
extern Sint32 adxstm_sj_internal_error_cnt;
extern ADXSTM_OBJ adxstmf_obj[ADXSTMF_MAX_OBJ];

void ADXSTM_StopNw();



Sint32 ADXSTM_Init();

void ADXSTM_Reset();

void ADXSTM_Finish();

void ADXSTMF_SetupHandleMember(ADXSTM stm, Sint32 offset, Sint32 arg2, Sint32 file_len, SJ sj);

ADXSTM ADXSTMF_CreateCvfsRt(Sint32 arg0, Sint32 offset, Sint32 file_len, SJ sj);

ADXSTM ADXSTMF_CreateCvfs(Sint32 arg0, Sint32 offset, Sint32 file_len, SJ sj);

ADXSTM ADXSTM_Create(SJ sj, Sint32 offset);

void ADXSTM_Destroy(ADXSTM stm);

void ADXSTM_BindFileNw(ADXSTM stm, const Char8* fname, void* dir, Sint32 arg3, Sint32 file_sct);

void ADXSTM_BindFile(ADXSTM stm, const Char8* fname, void* dir, Sint32 arg3, Sint32 file_sct);

void ADXSTM_ReleaseFileNw(ADXSTM stm);

void ADXSTM_ReleaseFile(ADXSTM stm);


Sint32 ADXSTM_GetStat(ADXSTM stm);
extern ;

Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 offset);

Sint32 ADXSTM_Tell(ADXSTM stm);

void adxstm_start_sub(ADXSTM stm);

Sint32 ADXSTM_Start(ADXSTM stm);

Sint32 ADXSTM_Start2(ADXSTM stm, Sint32 arg1);

void ADXSTM_StopNw(ADXSTM stm);

void ADXSTM_Stop(ADXSTM stm);

void ADXSTM_EntryEosFunc(ADXSTM stm, void (*func)(void*), void* context);

void ADXSTM_SetEos(ADXSTM stm, Sint32 eos);


// src: SF3 src/anniversary/cri/libadxe/adx_stmc.c adxstm_sj_internal_error
void adxstm_sj_internal_error() {
    adxstm_sj_internal_error_cnt += 1;
}

void adxstmf_stat_exec(ADXSTM stm);

void ADXSTMF_ExecHndl(ADXSTM stm);

void ADXSTM_ExecServer();




Sint32 ADXSTM_SetBufSize(ADXSTM stm, Sint32 arg1, Sint32 arg2);

Sint32 ADXSTM_SetReqRdSize(ADXSTM stm, Sint32 size);

void ADXSTM_EntryErrFunc();

Sint32 ADXSTM_GetFileLen(ADXSTM stm);

Sint32 ADXSTM_GetFileSct(ADXSTM stm);

void ADXSTM_SetPause(ADXSTM stm, Sint8 sw);






void ADXSTM_SetSj(ADXSTM stm, SJ sj);





void ADXSTM_OpenCvfs(ADXSTM stm);
