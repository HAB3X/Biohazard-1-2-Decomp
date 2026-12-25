// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_fsvr.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/adx_fsvr.c. The functions below compile to the same bytes as Outbreak's. They keep the
   donor's names, which are also Outbreak's names in the game's symbol lists. The donor file's other parts are only
   declared here (named, without their code). The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/adx_crs.h"
#include "cri/adx_stmc.h"
#include "cri/cri_cvfs_2.h"
#include "cri/cri_srd_2.h"
#include "cri/cri_adxf_2.h"
#include "cri/cri_xpt_2.h"

extern Sint32 adxt_fssvr_enter_cnt;

/* Does one round of the sound library's file work, in this order: the file readers, the file layer, the disc reader,
   the file layer again, the file readers again, and the open files. If a round is already running, it does nothing.
   A counter notes how far the round has got, for finding hangs. The library's file job runs it whenever it wakes
   (adxt_exec_fssvr), and the server rounds run it too (ADXPS2_ExecServerEx and the like).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_fsvr.c ADXT_ExecFsSvr
void ADXT_ExecFsSvr()  {
    ADXCRS_Lock();

    if (adxt_fssvr_enter_cnt != 0) {
        ADXCRS_Unlock();
        return;
    }

    adxt_fssvr_enter_cnt = 1;
    ADXCRS_Unlock();
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt = 2;
    cvFsExecServer();
    adxt_fssvr_enter_cnt = 3;
    SRD_ExecServer();
    adxt_fssvr_enter_cnt = 4;
    cvFsExecServer();
    adxt_fssvr_enter_cnt = 5;
    ADXSTM_ExecServer();
    adxt_fssvr_enter_cnt = 6;
    ADXF_ExecServer();
    adxt_fssvr_enter_cnt = 0;
}
