// cc: ee-gcc2.9-991111 -Os -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDA10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C405F8 D_00719AB8
#define D_00C405FC D_00719ABC
#define func_00BB4C60 CRYPTO_EX_DATA_FUNCS_free
#define func_00BDA010 sk_pop_free
#define func_00BDDA10 X509_STORE_CTX_cleanup_ex_data
#include "pes6/types.h"
extern void func_00BDA010(void *, void (*)(void *));
extern void *D_00C405F8;
extern s32 D_00C405FC[];
extern void func_00BB4C60(void *);

// src: PES6 src/overlays/https/func_00BDDA10.c func_00BDDA10
s32 func_00BDDA10(void) {
    if (D_00C405F8 != 0) {
        func_00BDA010(D_00C405F8, &func_00BB4C60);
        D_00C405F8 = 0;
        D_00C405FC[0] = 0;
    }
    return 1;
}
