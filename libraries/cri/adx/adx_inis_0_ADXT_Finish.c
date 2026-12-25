// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_inis_0_ADXT_Finish.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_inis.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). The words these comments use are explained in libraries/README.md.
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

extern Sint32 adxt_init_cnt;

extern Sint32 adxt_svr_main_id;

extern Sint32 adxt_svr_fs_id;

/* Counts one user of the sound library out. The last one shuts every part down in order and takes the library's
   regular rounds off the list. The movie player runs it when a movie's sound is closed (SFADXT_Finish,
   mwPlyFinishSfdFx).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_inis.c ADXT_Finish
void ADXT_Finish()  {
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
