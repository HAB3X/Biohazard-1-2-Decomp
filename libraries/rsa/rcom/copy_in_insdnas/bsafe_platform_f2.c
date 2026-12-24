// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_platform_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* INSDNAS.BIN (File 2): the platform layer under BSAFE: memory fill, copy and compare, a pseudo-random number generator
   and the SHA-1 starting state; the same code as netdnas's bsafe_platform.c. */

#include "http/types_5.h"

extern void func_006C8F70(void *p, s32 c, u32 n);
extern s32 func_006C8FE8(void *a, void *b, u32 n);
extern s32 func_006C8FB0(void *p, void *q, u32 n);
extern u64 func_006DE950;   /* (data) the generator's state */

/* Fills memory with one byte value, through the library's fill function; nothing for a length of 0.
   Games: File 2 only.
   Versions: Japanese. */
void T_memset(void *p, s32 c, u32 n) {
    if (n != 0) {
        func_006C8F70(p, c, n);
    }
}

/* Copies memory through the library's copy function; nothing for a length of 0.
   Games: File 2 only.
   Versions: Japanese. */
void T_memcpy(void *p, void *q, u32 n) {
    if (n != 0) {
        func_006C8FB0(p, q, n);
    }
}

/* Compares two stretches of memory through the library's compare function. Out: 0 when equal (also for a length of
   0).
   Games: File 2 only.
   Versions: Japanese. */
s32 T_memcmp(void *a, void *b, u32 n) {
    if (n == 0) {
        return 0;
    }
    return func_006C8FE8(a, b, n);
}

/* Sets the starting value of the library's simple number mixer.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D3688(u32 v) {
    func_006DE950 = v;
}

/* Sets the five starting numbers of SHA-1, a standard fingerprint sum: it turns any data into 20 bytes that change
   completely if one bit of the data changes.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D4F30(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

/* Gives the next number from the library's simple number mixer (31 bits). It is a plain multiply-and-add formula,
   not safe for keys; real random bytes come from elsewhere.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D36A0(void) {
    func_006DE950 = func_006DE950 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((func_006DE950 >> 32) & 0x7FFFFFFF);
}
