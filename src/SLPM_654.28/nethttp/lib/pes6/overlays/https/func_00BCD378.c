// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD378.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BCD378 ssl_cert_new
#include "pes6/m2c.h"

M2C_UNK func_001C48E8__as_memset(void *, M2C_UNK, M2C_UNK) __asm__("memset");
M2C_UNK func_001C48E8__as_memset(void *, M2C_UNK, M2C_UNK);
M2C_UNK func_00BB3380(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
void *func_00BC0A38(M2C_UNK);


// src: PES6 src/overlays/https/func_00BCD378.c func_00BCD378
void *func_00BCD378(void) {
    void *temp_v0;

    temp_v0 = func_00BC0A38(0x70);
    if (temp_v0 == NULL) {
        func_00BB3380(0x14, 0xA3, 0x21, 0, 0);
        return NULL;
    }
    func_001C48E8__as_memset(temp_v0, 0, 0x70);
    M2C_FIELD(temp_v0, void **, 4) = (void *)(temp_v0 + 0x40);
    M2C_FIELD(temp_v0, s32 *, 0x6C) = 1;
    return temp_v0;
}
