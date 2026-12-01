// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDF98.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BC0358 R_time
#define func_00BC1228 R_time_new
#define func_00BC1288 R_time_free
#define func_00BC1398 R_time_cmp
#define func_00BC13F0 mpvhook_IsDecodable
#define func_00BDDF98 X509_cmp_current_time
#include "pes6/m2c.h"

M2C_UNK func_00BC0358(s32);
extern s32 func_00BC1228(void);
M2C_UNK func_00BC1288(s32);
s32 func_00BC1398(s32, s32);
M2C_UNK func_00BC13F0(s32, s32, M2C_UNK, s32);


// src: PES6 src/overlays/https/func_00BDDF98.c func_00BDDF98
s32 func_00BDDF98(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = func_00BC1228();
    temp_s1 = func_00BC1228();
    func_00BC0358(temp_s2);
    if (M2C_FIELD(arg0, s32 *, 4) == 0x17) {
        func_00BC13F0(M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0), 1, temp_s1);
    }
    temp_s0 = func_00BC1398(temp_s1, temp_s2);
    func_00BC1288(temp_s1);
    func_00BC1288(temp_s2);
    return temp_s0;
}
