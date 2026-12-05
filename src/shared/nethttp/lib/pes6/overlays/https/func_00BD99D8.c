// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: sk_dup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD99D8.c. */

#include "pes6/m2c.h"

/* SSLeay's stack, with its data as the address the copies take */
typedef struct {
    /* 0x00 */ s32 num;
    /* 0x04 */ s32 data;
    /* 0x08 */ s32 sorted;
    /* 0x0C */ s32 num_alloc;
    /* 0x10 */ s32 comp;
} StackWords;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memcpy_call(s32, s32, s32) __asm__("memcpy");

s32 R_realloc(s32, s32, M2C_UNK);

void *sk_new(s32);

// src: PES6 src/overlays/https/func_00BD99D8.c func_00BD99D8
void *sk_dup(void *arg0) {
    s32 temp_v0_2;
    void *temp_v0;

    temp_v0 = sk_new(((StackWords *)arg0)->comp);
    if (temp_v0 != NULL) {
        temp_v0_2 = R_realloc(((StackWords *)temp_v0)->data, ((StackWords *)arg0)->num_alloc * 4, 0);
        if (temp_v0_2 != 0) {
            ((StackWords *)temp_v0)->data = temp_v0_2;
            ((StackWords *)temp_v0)->num = (s32)((StackWords *)arg0)->num;
            memcpy_call(temp_v0_2, ((StackWords *)arg0)->data, ((StackWords *)arg0)->num * 4);
            ((StackWords *)temp_v0)->sorted = (s32)((StackWords *)arg0)->sorted;
            ((StackWords *)temp_v0)->num_alloc = (s32)((StackWords *)arg0)->num_alloc;
            ((StackWords *)temp_v0)->comp = (s32)((StackWords *)arg0)->comp;
            return temp_v0;
        }
    }
    return NULL;
}
