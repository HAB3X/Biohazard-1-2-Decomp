// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_platform_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the layer under RSA's crypto library that ties it to the console: memory
   fill, copy and compare, a simple number maker and the starting numbers of SHA-1. The same code as netdnas's
   bsafe_platform.c. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library
   to scramble, unscramble and check its data; the player sees only the check's progress. Source: decompiled for this
   project from the game's code; no donor. The T_ names are RSA's, from the RCOM 1.1.0 source in open-bn (the
   published source of Sony's BB Navigator).
   Games: File 2 only.
   Versions: Japanese. */

#include "http/types_5.h"

extern void func_006C8F70(void *p, s32 c, u32 n);
extern s32 func_006C8FE8(void *a, void *b, u32 n);
extern s32 func_006C8FB0(void *p, void *q, u32 n);
extern u64 func_006DE950;   /* (data) the generator's state */

/* Fills memory with one byte value, through the program's own fill function (func_006C8F70, not named yet); nothing
   for a length of 0. Runs during the DNAS check, whenever the library clears or wipes memory.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void T_memset(void *p, s32 c, u32 n) {
    if (n != 0) {
        func_006C8F70(p, c, n);
    }
}

/* Copies memory, through the program's own copy function (func_006C8FB0, not named yet); nothing for a length of 0.
   Runs during the DNAS check, whenever the library copies data.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void T_memcpy(void *p, void *q, u32 n) {
    if (n != 0) {
        func_006C8FB0(p, q, n);
    }
}

/* Compares two stretches of memory, through the program's own compare function (func_006C8FE8, not named yet). Out:
   0 when they are the same (also for a length of 0). Runs during the DNAS check, when the library compares names or
   keys.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
s32 T_memcmp(void *a, void *b, u32 n) {
    if (n == 0) {
        return 0;
    }
    return func_006C8FE8(a, b, n);
}

/* Sets the starting value (the seed) of the library's simple number maker, func_006D36A0 below. Runs during the DNAS
   check, from func_006D3708, which seeds it from a clock reading.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D3688(u32 v) {
    func_006DE950 = v;
}

/* Sets the five starting numbers of SHA-1, a standard fingerprint sum: it turns any data into 20 bytes that change
   completely if one bit of the data changes. The five numbers are the ones the SHA-1 standard sets. Runs during the
   DNAS check, when it starts a fingerprint.
   Games: File 2 only.
   Versions: Japanese. */
void func_006D4F30(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

/* Gives the next number from the library's simple number maker: 31 bits, from a plain multiply-and-add formula, the
   same as the C library's rand in newlib (multiply by the standard 0x5851F42D4C957F2D, add 1, keep the top half). It
   is not safe for keys. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D36A0(void) {
    func_006DE950 = func_006DE950 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((func_006DE950 >> 32) & 0x7FFFFFFF);
}
