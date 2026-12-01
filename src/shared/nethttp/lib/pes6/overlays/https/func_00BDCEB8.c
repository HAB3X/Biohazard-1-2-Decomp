// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCEB8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2B20 BIO_free
#define func_00BA2E98 BIO_gets
#define func_00BA9C90 BIO_s_mem
#define func_00BDB408 ASN1_UTCTIME_print
#define func_00BDCEB8 X509_get_notBefore_buf
#define func_00BDD038 X509_get_notBefore
#include "pes6/m2c.h"

s32 func_00BA29D8(s32);
M2C_UNK func_00BA2B20(s32);
M2C_UNK func_00BA2E98(s32, s8 *, s32);
extern s32 *func_00BA9C90(void);
s32 func_00BDB408(s32, s32);
s32 func_00BDD038(s32);


// src: PES6 src/overlays/https/func_00BDCEB8.c func_00BDCEB8
s8 *func_00BDCEB8(s32 arg0, s8 *arg1, s32 arg2) {
    s32 temp_v0;

    *arg1 = 0;
    temp_v0 = func_00BA29D8(func_00BA9C90());
    if (temp_v0 != 0) {
        if (func_00BDB408(temp_v0, func_00BDD038(arg0)) != 0) {
            func_00BA2E98(temp_v0, arg1, arg2);
            func_00BA2B20(temp_v0);
            return arg1;
        }
        func_00BA2B20(temp_v0);
        return NULL;
    }
    return NULL;
}
