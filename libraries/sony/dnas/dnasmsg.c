// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnasmsg.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: small routines of the DNAS library's message building: each lays one part of a message into a buffer. */

#include "dnas2.h"

#ifdef VERSION_F2
/* File 2's symbol lists name these routines and variables D_<File 1 address>. */
#define func_006C2E20 D_006C2E20
#define func_006C34A0 D_006C34A0
#define func_006C35A0 D_006C35A0
#define func_006C3688 D_006C3688
#define func_006C5260 D_006C5260
#define func_0072AB00 D_0072AB00
#endif

extern u8 D_00744564[];
void func_006C34A0(u8 *buf);
void func_006C5260(void *a, void *b, u8 *out);
void func_006C2E20(u8 *out);
s32 func_0072AB00(void *a, void *b, void *c, s32 d, void *e);
s32 func_006C35A0(u8 *buf);
s32 func_006C3688(u8 *buf, void *in);
s32 func_006C7B20(s32 arg);

/* Builds a 40-byte part of a disc check message with three routines still named by their addresses: the first
   (func_006C34A0) fetches the 16-byte record the worker reads the kind of check from (see dnas2.c), the second
   (func_006C5260) works `a` and `b` into it, the third (func_006C2E20) writes from byte 4 on. In: `a`, `b`, values
   for the second; `out`, where to build it. Out: 40, the bytes built.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that read Sony's server's answer.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C5388(void *a, void *b, u8 *out) {
    func_006C34A0(out);
    func_006C5260(a, b, out);
    func_006C2E20(out + 4);
    return 0x28;
}

/* Runs one of the disc check's sealed routines over the library's working data. In: `arg`, a value for it. Out: 144
   (0x90, the size in bytes of what it produced) on success, or its error. The routine (func_0072AB00, not yet
   decompiled) gets the working data and three places in it: 65,536, 65,840 and 65,792 bytes in (0x10000, 0x10130, 0x10100).
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that build or read messages for Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C54D8(s32 arg) {
    u8 *p = D_00744564;
    s32 r = func_0072AB00(p, p + 0x10000, p + 0x10130, arg, p + 0x10100);

    return r < 0 ? r : 0x90;
}

/* Writes two parts of a disc check message one after the other, through two routines still named by their addresses
   (func_006C35A0 writes the first; func_006C3688 writes the second from `b`); each gives the bytes it wrote. In:
   `a`, where to write; `b`, a value for the second part. Out: the bytes used in all.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that build or read messages for Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C5530(u8 *a, void *b) {
    u8 *p = a + func_006C35A0(a);

    p += func_006C3688(p, b);
    return p - a;
}

/* Stores the length of a disc check message's body in its header (the tenth 4-byte number), in the byte order the
   server expects (the order a number's bytes are stored in), turned by a routine still named by its address
   (func_006C7B20). In: `obj`, the message; `arg`, the length in bytes.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that build or read messages for Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void func_006C55C0(s32 *obj, s32 arg) {
    obj[9] = func_006C7B20(arg);
}
