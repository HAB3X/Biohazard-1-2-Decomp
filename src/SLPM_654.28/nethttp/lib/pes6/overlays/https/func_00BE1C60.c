// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1C60.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F690 ASN1_STRING_free
#define func_00BC0778 R_locked_add
#define func_00BC0A88 R_free
#define func_00BE0280 X509_ALGOR_free
#define func_00BE1BD0 X509_CRL_INFO_free
#define func_00BE1C60 X509_CRL_free
#include "pes6/m2c.h"

M2C_UNK func_00B9F690(s32);
s32 func_00BC0778(s32, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_00BC0A88(void *);
M2C_UNK func_00BE0280(s32);
M2C_UNK func_00BE1BD0(s32);
extern char D_0071FA98[];


// src: PES6 src/overlays/https/func_00BE1C60.c func_00BE1C60
void func_00BE1C60(void *arg0) {
    if (arg0 != NULL) {
        if (func_00BC0778(arg0 + 0xC, -1, 6, ((void *)D_0071FA98), 0x115) <= 0) {
            func_00BE1BD0(M2C_FIELD(arg0, s32 *, 0));
            func_00BE0280(M2C_FIELD(arg0, s32 *, 4));
            func_00B9F690(M2C_FIELD(arg0, s32 *, 8));
            func_00BC0A88(arg0);
        }
    }
}
