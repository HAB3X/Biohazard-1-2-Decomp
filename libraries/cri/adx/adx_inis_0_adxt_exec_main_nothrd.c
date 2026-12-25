// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_inis_0_adxt_exec_main_nothrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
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

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);

Sint32 adxt_exec_main_thrd(void* object);

/* The one round used when the library has no jobs of its own: the timing round, the file round and the main round, one
   after another. Out: 0.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_nothrd
Sint32 adxt_exec_main_nothrd(void* object)  {
    adxt_exec_tsvr(NULL);
    adxt_exec_fssvr(NULL);
    adxt_exec_main_thrd(NULL);
    return 0;
}

Sint32 adxt_exec_tsvr(void* object);

Sint32 adxt_exec_fssvr(void* object);
