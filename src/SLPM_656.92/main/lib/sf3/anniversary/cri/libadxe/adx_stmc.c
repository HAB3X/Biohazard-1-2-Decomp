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

extern Sint32 adxstm_sj_internal_error_cnt;

extern ;

// src: SF3 src/anniversary/cri/libadxe/adx_stmc.c adxstm_sj_internal_error
void adxstm_sj_internal_error()  {
    adxstm_sj_internal_error_cnt += 1;
}
