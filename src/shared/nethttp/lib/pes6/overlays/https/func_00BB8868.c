// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: OBJ_create.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8868.c. */

#include "pes6/m2c.h"

extern s32 a2d_ASN1_OBJECT(s32, s32, s32, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

extern s32 OBJ_new_nid(s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 ASN1_OBJECT_create(s32, s32, s32, s32, s32);

s32 OBJ_add_object(s32);

s32 R_malloc(s32);

M2C_UNK R_free(s32);

// src: PES6 src/overlays/https/func_00BB8868.c func_00BB8868
s32 OBJ_create(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s5;

    temp_v0 = a2d_ASN1_OBJECT(0, 0, arg0, -1);
    var_s5 = 0;
    if (temp_v0 <= 0) {
        return 0;
    }
    temp_v0_2 = R_malloc(temp_v0);
    if (temp_v0_2 == 0) {
        ERR_put_error(8, 0x64, 0x64, 0, 0);
        return 0;
    }
    temp_s0 = a2d_ASN1_OBJECT(temp_v0_2, temp_v0, arg0, -1);
    temp_v0_3 = ASN1_OBJECT_create(OBJ_new_nid(1), temp_v0_2, temp_s0, arg1, arg2);
    if (temp_v0_3 != 0) {
        var_s5 = OBJ_add_object(temp_v0_3);
    }
    ASN1_OBJECT_free(temp_v0_3);
    R_free(temp_v0_2);
    return var_s5;
}
