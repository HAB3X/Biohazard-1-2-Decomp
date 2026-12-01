// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA170.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA29D8 BIO_new
#define func_00BA2FA0 BIO_int_ctrl
#define func_00BAA160 BIO_s_socket
#define func_00BAA170 BIO_new_socket
#include "pes6/m2c.h"

s32 func_00BA29D8(s32);
M2C_UNK func_00BA2FA0(s32, M2C_UNK, s32, s32);
extern s32 *func_00BAA160(void);


// src: PES6 src/overlays/https/func_00BAA170.c func_00BAA170
s32 func_00BAA170(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_00BA29D8(func_00BAA160());
    if (temp_v0 == 0) {
        return 0;
    }
    func_00BA2FA0(temp_v0, 0x68, arg1, arg0);
    return temp_v0;
}
