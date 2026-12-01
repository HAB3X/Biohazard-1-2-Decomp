// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD9208.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0350 R_time_size
#define func_00BD9208 SSL_SESSION_get_time
#include "pes6/m2c.h"

M2C_UNK func_001C4730__as_memcpy(s32, s32, s32) __asm__("memcpy");
M2C_UNK func_001C4730__as_memcpy(s32, s32, s32);
extern s32 func_00BC0350(void);


// src: PES6 src/overlays/https/func_00BD9208.c func_00BD9208
s32 func_00BD9208(void *arg0, s32 arg1) {
    s32 temp_s0;

    if ((arg0 == NULL) || (arg1 == 0)) {
        return 0;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0xA8);
    func_001C4730__as_memcpy(arg1, temp_s0, func_00BC0350());
    return arg1;
}
