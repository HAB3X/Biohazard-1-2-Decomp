// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_sjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXB_GetBlkSmpl func_00124BA8
#define ADXB_GetSfreq func_00124B30
#define ADXB_SetAc3InSj func_00122B00
#define ADXB_SetAhxInSj notify_optional_AHX_plugin_of_outer_input_stream_replacement
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_bahx.h"
#include "sf3/private/libadxe/adx_bsc.h"
#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_dcd.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/sj_rbf.h"
#include "sf3/cri_xpts.h"
#include "sf3/sj.h"
#include "sf3/string.h"

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_SetInSj
void ADXSJD_SetInSj(ADXSJD sjd, SJ sj)  {
    sjd->sji = sj;
    ADXB_SetAhxInSj(sjd->adxb, sj);
    ADXB_SetAc3InSj(sjd->adxb, sj);
}

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetSfreq
Sint32 ADXSJD_GetSfreq(ADXSJD sjd)  {
    return ADXB_GetSfreq(sjd->adxb);
}

// src: SF3 src/anniversary/cri/libadxe/adx_sjd.c ADXSJD_GetBlkSmpl
Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd)  {
    return ADXB_GetBlkSmpl(sjd->adxb);
}

#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
#if defined(TARGET_PS2)
#else
#endif
