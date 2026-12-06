// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxenc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXKEY_Init increment_adxb_key_module_reference_word_without_setup
#define adxkey_init_cnt skg_init_count
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxenc.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/skg.h"

extern int adxkey_init_cnt;

// src: DW4 src/cri/adxenc.c ADXKEY_Init
int ADXKEY_Init(void)  {
    adxkey_init_cnt += 1;
    return 0;
}
