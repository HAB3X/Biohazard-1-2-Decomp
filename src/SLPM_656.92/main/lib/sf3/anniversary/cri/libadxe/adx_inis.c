// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_inis.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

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

// src: SF3 src/anniversary/cri/libadxe/adx_inis.c adxt_exec_main_thrd
Sint32 adxt_exec_main_thrd(void* object)  {
    LSC_ExecServer();
    return 0;
}
