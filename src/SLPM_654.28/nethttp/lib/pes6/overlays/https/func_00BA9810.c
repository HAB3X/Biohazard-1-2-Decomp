// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA9810.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0010AFA0 sceWrite
#define func_001C1AE8 __errno
#define func_00BA28E8 BIO_set_retry_write
#define func_00BA2910 BIO_clear_retry_flags
#define func_00BA9810 scefd_write
#define func_00BD7168 SIO_fd_should_retry
#include "pes6/m2c.h"

s32 func_0010AFA0(s32, s32, s32);
extern s32 *func_001C1AE8(void);
M2C_UNK func_00BA28E8(void *);
M2C_UNK func_00BA2910(void *);
s32 func_00BD7168(s32);


// src: PES6 src/overlays/https/func_00BA9810.c func_00BA9810
s32 func_00BA9810(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;

    *func_001C1AE8() = 0;
    temp_s0 = func_0010AFA0(M2C_FIELD(arg0, s32 *, 0x1C), arg1, arg2);
    func_00BA2910(arg0);
    if ((temp_s0 <= 0) && (func_00BD7168(temp_s0) != 0)) {
        func_00BA28E8(arg0);
    }
    return temp_s0;
}
