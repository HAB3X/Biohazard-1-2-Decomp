// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BUF_MEM_consume.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA730.c. */

#include "pes6/m2c.h"

/* BUF_MEM, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 data;
} BufMem;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

// src: PES6 src/overlays/https/func_00BAA730.c func_00BAA730
s32 BUF_MEM_consume(BufMem *buf, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a2;

    temp_a2 = buf->length;
    if (arg2 < temp_a2) {
        if (arg1 != 0) {
            memcpy_call(arg1, buf->data, arg2);
        }
        temp_a0 = buf->data;
        memcpy_call(temp_a0, temp_a0 + arg2, buf->length - arg2);
        buf->length = (s32)(buf->length - arg2);
    } else {
        if (arg1 != 0) {
            memcpy_call(arg1, buf->data, temp_a2);
        }
        buf->length = 0;
    }
    return arg2;
}
