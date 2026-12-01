// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA15D0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA15D0 BER_ITEM_set_all
#define func_00BA1638 BER_ITEM_set_header
#define func_00BA16A0 BER_ITEM_set_data
#include "pes6/m2c.h"

extern void func_00BA1638(void *, s32, s32, s32);
extern void func_00BA16A0(void *, s32, s32);


// src: PES6 src/overlays/https/func_00BA15D0.c func_00BA15D0
void func_00BA15D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    func_00BA1638((void *)arg0, arg1, arg2, arg5);
    func_00BA16A0((void *)arg0, arg3, arg4);
    M2C_FIELD(arg0, u8 *, 0x16) = (u8)(M2C_FIELD(arg0, u8 *, 0x16) | arg6);
}
