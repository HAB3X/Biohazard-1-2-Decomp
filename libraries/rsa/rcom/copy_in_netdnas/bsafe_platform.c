// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > bsafe_platform.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: the lowest layer of RSA's BSAFE scrambling library, which the DNAS check uses (Sony's online disc check, run
   before the game goes online): filling, copying and comparing memory, a simple maker of random-looking numbers, and
   the starting numbers of SHA-1.
   SHA-1 is a fingerprint sum: it boils any amount of data down to 20 bytes, and changing one bit of the data changes
   the result, so two sides can check they hold the same data. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_0075EF70 f2_D_0074AD10
#define T_memcmp f2_func_00714300
#define func_00728598 f2_func_007144D8
#define func_007285D8 f2_func_00714518
#define func_00728610 f2_func_00714550
#endif

#include "http/types_5.h"

extern u64 D_0075EF70;      /* the generator's state */
extern void func_00728598(void *p, s32 c, u32 n);
extern s32 func_00728610(void *a, void *b, u32 n);
extern s32 func_007285D8(void *p, void *q, u32 n);
extern u64 D_00763448;      /* the state of its second copy */

/* Fills memory with one byte value, through the C library's fill routine; does nothing for a length of 0 bytes.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_memset(void *p, s32 c, u32 n) {
    if (n != 0) {
        func_00728598(p, c, n);
    }
}

/* Copies memory, through the C library's copy routine; does nothing for a length of 0 bytes.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void T_memcpy(void *p, void *q, u32 n) {
    if (n != 0) {
        func_007285D8(p, q, n);
    }
}

/* Compares two stretches of memory byte by byte, through the C library's compare routine. Out: 0 when they are the same
   (also for a length of 0 bytes), else not 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 T_memcmp(void *a, void *b, u32 n) {
    if (n == 0) {
        return 0;
    }
    return func_00728610(a, b, n);
}

/* Sets the starting value (the seed) of the library's random-number maker; the routine below then makes the numbers
   from it. Called with a value from the console's clock (func_0072E280).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_0072E200(u32 v) {
    D_0075EF70 = v;
}

/* Gives the next random-looking number, from 0 to 2,147,483,647 (0x7FFFFFFF): the stored number is multiplied by a
   large fixed number and 1 is added, and the top half of the result is given. Anyone who knows one number can work out
   the next, so this is not safe for making keys; the DNAS check uses it to fill memory with random bytes, such as when
   it wipes its work memory.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072E218(void) {
    D_0075EF70 = D_0075EF70 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((D_0075EF70 >> 32) & 0x7FFFFFFF);
}

#ifdef VERSION_F1
/* Sets the starting value (the seed) of the second random-number maker, called with a value from the console's clock
   (func_0073E5B8).
   This is the second copy, in the part of File 1's DNAS program that handles protected data such as the online update
   (the DNAS installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
void func_0073E538(u32 v) {
    D_00763448 = v;
}
#endif /* VERSION_F1 */

/* Sets the five 4-byte starting numbers of a SHA-1 fingerprint sum. They are the fixed values the SHA-1 standard gives.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_0072FAA8(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

#ifdef VERSION_F1
/* Sets the five 4-byte starting numbers of a SHA-1 fingerprint sum, the fixed values the SHA-1 standard gives.
   This is the second copy, in the part of File 1's DNAS program that handles protected data such as the online update
   (the DNAS installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
void func_0073FDE0(u32 *c) {
    c[0] = 0x67452301;
    c[1] = 0xEFCDAB89;
    c[2] = 0x98BADCFE;
    c[3] = 0x10325476;
    c[4] = 0xC3D2E1F0;
}

/* Gives the next random-looking number from the second random-number maker, from 0 to 2,147,483,647 (0x7FFFFFFF), the
   same way as func_0072E218 does. Not safe for making keys.
   This is the second copy, in the part of File 1's DNAS program that handles protected data such as the online update
   (the DNAS installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073E550(void) {
    D_00763448 = D_00763448 * 0x5851F42D4C957F2DUL + 1;
    return (s32)((D_00763448 >> 32) & 0x7FFFFFFF);
}
#endif /* VERSION_F1 */
