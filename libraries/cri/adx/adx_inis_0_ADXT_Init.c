// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_inis_0_ADXT_Init.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/structs_2.h" // This import shouldn't be necessary, but right now it is
#include "cri/adx_crs.h"
#include "cri/adx_errs.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/adx_tlk.h"
#include "cri/dtx_2.h"
#include "cri/lsc_2.h"
#include "cri/lsc_err.h"
#include "cri/lsc_ini.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/cri_mw.h"
#include "cri/string_5.h"

extern Char8* volatile adxt_build;

extern Sint32 adxt_init_cnt;

extern Sint32 adxt_svr_main_id;

extern Sint32 adxt_vsync_svr_flag;

extern Sint32 adxt_svr_fs_id;

extern Sint32 volatile adxt_vsync_cnt;

ADX_TALK adxt_obj[ADXT_MAX_OBJ] = {0};

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

void adxini_rnaerr_cbfn(void* object, Char8* msg);

void adxini_lscerr_cbfn(void* object, Char8* msg);

Sint32 adxt_exec_main_thrd(void* object);

Sint32 adxt_exec_main_nothrd(void* object);

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

/* Starts the sound library. The game calls it once before any music or voice can play. The first caller starts every
   part and registers the library's regular rounds; later callers are only counted.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_inis.c ADXT_Init
void ADXT_Init()  {
    Bool is_thread_setup;
    adxt_build;   /* names the version text, so that it stays in the program; it does nothing else */

    if (adxt_init_cnt == 0) {
        /* Step 1. With the library's lock held, start the parts: pipes, error path, file readers, decoders, files,
           sound output. */
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();

#if defined(TARGET_PS2)
        ADXRNA_Init();
#endif

        LSC_Init();
        SVM_Init();
        /* Step 2. Route the output's and the file reader's errors to the library's error path, and clear the
           players. */
        ADXRNA_EntryErrFunc(adxini_rnaerr_cbfn, NULL);
        LSC_EntryErrFunc(adxini_lscerr_cbfn, NULL);
        memset(adxt_obj, 0, sizeof(adxt_obj));
        /* Step 3. Register the regular rounds. With the library's own background jobs set up, and the switch set by
           ADXT_ConfigVsyncSvr on, three rounds run separately; otherwise one round does all three. */
        is_thread_setup = ADXM_IsSetupThrd();

        if ((is_thread_setup == 1) && (adxt_vsync_svr_flag == 1)) {
            SVM_SetCbSvrId(2, 1, adxt_exec_tsvr, NULL);
            adxt_svr_fs_id = SVM_SetCbSvr(4, adxt_exec_fssvr, NULL);
            adxt_svr_main_id = SVM_SetCbSvr(5, adxt_exec_main_thrd, NULL);
        } else {
            adxt_svr_main_id = SVM_SetCbSvr(5, adxt_exec_main_nothrd, NULL);
        }

        /* Step 4. Rounds are taken to run 60 times a second. */
        adxt_vsync_cnt = 0;
        ADXT_SetDefSvrFreq(60);
        ADXCRS_Unlock();
    }

    adxt_init_cnt += 1;
}
