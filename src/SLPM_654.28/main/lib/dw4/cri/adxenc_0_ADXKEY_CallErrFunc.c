// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXKEY_CallErrFunc invoke_registered_adxb_diagnostic_callback_with_cookie_and_input
#define adxkey_err_func D_001EDEC0
#define adxkey_err_obj D_001EDEC4
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

extern void (*adxkey_err_func)(void *obj, const char *msg);

extern void *adxkey_err_obj;

// src: DW4 src/cri/adxenc.c ADXKEY_CallErrFunc
int ADXKEY_CallErrFunc(const char *msg)  {
    if (adxkey_err_func != 0) {
        adxkey_err_func(adxkey_err_obj, msg);
    }
    return 0;
}
