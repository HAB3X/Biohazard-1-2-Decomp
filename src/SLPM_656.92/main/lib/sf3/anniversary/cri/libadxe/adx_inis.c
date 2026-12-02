// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define LSC_ExecServer func_0013CD00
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


// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_thrd
Sint32 adxt_exec_main_thrd(void* object) {
    LSC_ExecServer();
    return 0;
}

Sint32 adxt_exec_main_nothrd(void* object);

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

void ADXT_Init();

void ADXT_ResetLibrary();

void ADXT_Finish();
