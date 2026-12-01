// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/structs.h" // This import shouldn't be necessary, but right now it is

#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_rnap.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/adx_stmc.h"
#include "sf3/private/libadxe/adx_tlk.h"
#include "sf3/private/libadxe/dtx.h"
#include "sf3/private/libadxe/lsc.h"
#include "sf3/private/libadxe/lsc_err.h"
#include "sf3/private/libadxe/lsc_ini.h"
#include "sf3/private/libadxe/svm.h"

#include "sf3/cri_adxt.h"
#include "sf3/cri_mw.h"

#include "sf3/string.h"

extern Char8* volatile adxt_build;
extern Char8 adxt_obj_mark[16];
extern Sint32 adxt_init_cnt;
extern Sint32 adxt_svr_id;
extern Sint32 adxt_svr_main_id;
extern Sint32 adxt_vsync_svr_flag;
extern Sint32 adxt_svr_fs_id;
extern Sint32 volatile adxt_vsync_cnt;
extern ADX_TALK adxt_obj[ADXT_MAX_OBJ];

Sint32 adxt_exec_tsvr(void* object);
Sint32 adxt_exec_fssvr(void* object);

void ADXT_ConfigVsyncSvr(Sint32 flag);

void adxini_rnaerr_cbfn(void* object, Char8* msg);

void adxini_lscerr_cbfn(void* object, Char8* msg);

void ADXT_VsyncProc();

Sint32 adxt_exec_main_thrd(void* object);

Sint32 adxt_exec_main_nothrd(void* object);

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

void ADXT_Init();

void ADXT_ResetLibrary();


// src: SF3 src/anniversary/cri/libadxe/adx_inis.c ADXT_Finish
void ADXT_Finish() {
    if (--adxt_init_cnt == 0) {
        dtx_send_sw = 0;
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSTM_Finish();
        LSC_Finish();
        ADXCRS_Lock();
        SVM_DelCbSvr(2, 1);
        SVM_DelCbSvr(4, adxt_svr_fs_id);
        SVM_DelCbSvr(5, adxt_svr_main_id);
        SVM_Finish();
        ADXSJD_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
        dtx_send_sw = 1;
    }
}
