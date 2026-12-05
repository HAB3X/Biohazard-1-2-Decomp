// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sf3/common.h"
#include "sf3/private/libadxe/sj_err.h"
#include "sf3/cri_xpts.h"
#include "sf3/sj.h"
#include "sf3/string.h"

extern char D_0021F6E8[];

// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Error
void SJMEM_Error(void* obj, Sint32 ecode) __asm__("SJRBF_Error");

void SJMEM_Error(void* obj, Sint32 ecode)  {
    SJERR_CallErr(D_0021F6E8 /* "SJMEM Error" */);
}
