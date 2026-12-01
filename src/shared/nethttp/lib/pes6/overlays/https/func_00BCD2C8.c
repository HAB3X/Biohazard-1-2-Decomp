// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD2C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACAC0 SSLCERT_STORE_CTX_cleanup_ex_data
#define func_00BB3308 ERR_free_strings
#define func_00BB36F0 ERR_remove_state
#define func_00BB4B10 EVP_OBJ_cleanup
#define func_00BB7C28 OBJ_NAME_cleanup
#define func_00BB7F70 OBJ_cleanup
#define func_00BC0F80 R_rand_free
#define func_00BC1088 R_rand_get_default
#define func_00BCD2C8 SSL_library_cleanup
#define func_00BCF2A0 SSL_feature_reset
#include "pes6/types.h"
extern void *func_00BC1088(void);
extern void func_00BB4B10(void), func_00BC0F80(void *), func_00BB7C28(s32), func_00BB7F70(void),
    func_00BACAC0(void), func_00BCF2A0(void), func_00BB36F0(s32), func_00BB3308(void);

// src: PES6 src/overlays/https/func_00BCD2C8.c func_00BCD2C8
s32 func_00BCD2C8(void) {
    func_00BB4B10();
    func_00BC0F80(func_00BC1088());
    func_00BB7C28(-1);
    func_00BB7F70();
    func_00BACAC0();
    func_00BCF2A0();
    func_00BB36F0(0);
    func_00BB3308();
    return 1;
}
