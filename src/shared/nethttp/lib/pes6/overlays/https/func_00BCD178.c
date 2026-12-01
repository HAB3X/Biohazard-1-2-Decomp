// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD178.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA8FA8 BN_default_init
#define func_00BAB748 SSLCERT_normal_setup
#define func_00BC0DC8 R_rand_set_default
#define func_00BC5F68 R_rand_meth_sha1
#define func_00BCD178 SSL_library_init
#define func_00BCD1C8 SSL_library_evp_setup
#define func_00BCF2A0 SSL_feature_reset
#define func_00BDB660 SSL_enable_time
#include "pes6/m2c.h"

extern s32 func_00BA8FA8(void);
extern s32 func_00BAB748(void);
M2C_UNK func_00BC0DC8(s32);
s32 func_00BC5F68(M2C_UNK);
extern void func_00BCD1C8(void);
extern s32 func_00BCF2A0(void);
extern void func_00BDB660(void);


// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 func_00BCD178(void) {
    func_00BCF2A0();
    func_00BCD1C8();
    func_00BAB748();
    func_00BA8FA8();
    func_00BC0DC8(func_00BC5F68(0));
    func_00BDB660();
    return 1;
}
