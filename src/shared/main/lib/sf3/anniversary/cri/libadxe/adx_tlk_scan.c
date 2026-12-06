// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_tlk.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define adxt_def_svrfreq D_001FDCD8
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001FDCD8 adxt_def_svrfreq
#endif
#include "sf3/common.h"
#include "sf3/private/libadxe/adx_amp.h"
#include "sf3/private/libadxe/adx_crs.h"
#include "sf3/private/libadxe/adx_dcd3.h"
#include "sf3/private/libadxe/adx_errs.h"
#include "sf3/private/libadxe/adx_inis.h"
#include "sf3/private/libadxe/adx_rnap.h"
#include "sf3/private/libadxe/adx_sjd.h"
#include "sf3/private/libadxe/adx_stmc.h"
#include "sf3/private/libadxe/lsc.h"
#include "sf3/private/libadxe/ps2_rna.h"
#include "sf3/private/libadxe/structs.h"
#include "sf3/cri_adxt.h"
#include "sf3/sj.h"
#include "sf3/string.h"

extern Sint32 adxt_def_svrfreq;

#if defined(TARGET_PS2)
#else
#endif

// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_SetDefSvrFreq
void ADXT_SetDefSvrFreq(Sint32 freq)  {
    adxt_def_svrfreq = freq;
}
