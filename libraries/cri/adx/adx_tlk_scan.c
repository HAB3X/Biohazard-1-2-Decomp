// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_tlk_scan.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_tlk.c.
   The functions below compile to the same bytes as Outbreak's. The donor file's other parts are only
   declared here.
   The words these comments use are explained in libraries/README.md. */

#define adxt_def_svrfreq D_001FDCD8
#ifdef VERSION_F2   /* File 2's names for these */
#define D_001FDCD8 adxt_def_svrfreq
#endif
#include "cri/common_11.h"
#include "cri/adx_amp.h"
#include "cri/adx_crs.h"
#include "cri/adx_dcd3.h"
#include "cri/adx_errs.h"
#include "cri/adx_inis.h"
#include "cri/adx_rnap.h"
#include "cri/adx_sjd.h"
#include "cri/adx_stmc.h"
#include "cri/lsc_2.h"
#include "cri/ps2_rna.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/sj_3.h"
#include "cri/string_5.h"

extern Sint32 adxt_def_svrfreq;

#if defined(TARGET_PS2)
#else
#endif

/* Sets how many rounds a second the library takes itself to be run at.
   Name: CRI's, from Monster Hunter's symbol list. */
// src: SF3 src/anniversary/cri/libadxe/adx_tlk.c ADXT_SetDefSvrFreq
void ADXT_SetDefSvrFreq(Sint32 freq)  {
    adxt_def_svrfreq = freq;
}
