// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8868.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E0B0 a2d_ASN1_OBJECT
#define func_00B9E938 ASN1_OBJECT_free
#define func_00B9E9E0 ASN1_OBJECT_create
#define func_00BB3380 ERR_put_error
#define func_00BB7FD8 OBJ_new_nid
#define func_00BB7FF0 OBJ_add_object
#define func_00BB8868 OBJ_create
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free
#include "pes6/m2c.h"

extern s32 func_00B9E0B0(s32, s32, s32, s32);
extern void func_00BB3380(s32, s32, s32, s32, s32);
extern s32 func_00BB7FD8(s32);

M2C_UNK func_00B9E938(s32);
s32 func_00B9E9E0(s32, s32, s32, s32, s32);
s32 func_00BB7FF0(s32);
s32 func_00BC0A38(s32);
M2C_UNK func_00BC0A88(s32);


// src: PES6 src/overlays/https/func_00BB8868.c func_00BB8868
s32 func_00BB8868(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s5;

    temp_v0 = func_00B9E0B0(0, 0, arg0, -1);
    var_s5 = 0;
    if (temp_v0 <= 0) {
        return 0;
    }
    temp_v0_2 = func_00BC0A38(temp_v0);
    if (temp_v0_2 == 0) {
        func_00BB3380(8, 0x64, 0x64, 0, 0);
        return 0;
    }
    temp_s0 = func_00B9E0B0(temp_v0_2, temp_v0, arg0, -1);
    temp_v0_3 = func_00B9E9E0(func_00BB7FD8(1), temp_v0_2, temp_s0, arg1, arg2);
    if (temp_v0_3 != 0) {
        var_s5 = func_00BB7FF0(temp_v0_3);
    }
    func_00B9E938(temp_v0_3);
    func_00BC0A88(temp_v0_2);
    return var_s5;
}
