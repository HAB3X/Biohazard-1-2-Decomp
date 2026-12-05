// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: BUF_strdup.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA7C0.c. */

#include "pes6/m2c.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
u32 strlen_call(s8 *) __asm__("strlen");

void *memcpy_call(void *, void *, u32) __asm__("memcpy");

extern void *memcpy_call(void *, void *, u32);

extern u32 strlen_call(s8 *);

extern void ERR_put_error(s32, s32, s32, s32, s32);

void *R_malloc(u32);

// src: PES6 src/overlays/https/func_00BAA7C0.c func_00BAA7C0
s32 BUF_strdup(s32 arg0) {
    u32 temp_s2;
    void *temp_v0;

    if (arg0 == 0) {
        return 0;
    }
    temp_s2 = strlen_call((s8 *)arg0) + 1;
    temp_v0 = R_malloc(temp_s2);
    if (temp_v0 == NULL) {
        ERR_put_error(7, 0x66, 0x21, 0, 0);
        return 0;
    }
    memcpy_call(temp_v0, (void *)arg0, temp_s2);
    return (s32)temp_v0;
}
