// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

extern const char text_ADXENC_DLL_Ver_1_09_Oct_6_2004[];

// src: DW4 src/cri/adxenc.c ADXSJE_GetVerStr
const char *ADXSJE_GetVerStr(void)  {
    return text_ADXENC_DLL_Ver_1_09_Oct_6_2004;
}
