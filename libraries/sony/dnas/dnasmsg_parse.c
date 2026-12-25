// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > dnas > dnasmsg_parse.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: three routines of the DNAS library's messages. The first two read messages, the third builds a message part.
   -0x6A is the library's "bad message" result. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_007547E8 f2_D_007405E8
#define func_006C2B08 f2_func_006B2240
#define func_006C2F20 f2_func_006B2658
#define func_006C3020 f2_func_006B2758
#define func_006C3100 f2_func_006B2838
#define func_006C6A40 f2_func_006B6178
#define func_006C6B30 f2_func_006B6268
#define func_006C6C90 f2_func_006B63C8
#define func_0072A430 f2_func_00716370
#define func_0072ADA8 f2_func_00716CE8
#define func_0072AEC0 f2_func_00716E00
#define func_0072B0C0 D_0072B0C0
#endif

#include "http/types_5.h"

extern s32 D_007547E8;
extern u8 D_00744564[];
extern s32 func_006C29C8(u8 *out);
extern s32 func_006C2B08(u8 *p);
extern void func_006C2F20(u8 *p);
extern s32 func_006C3020(u8 *buf);
extern s32 func_006C3100(u8 *buf);
extern s32 func_006C6A40(u8 *msg);
extern s32 func_006C6B30(s32 kind, s32 b, u8 *msg);
extern s32 func_006C6C90(u8 *msg);
extern u32 func_006C7B20(u32 v);
extern s32 func_0072A430(void *a, void *b);
extern s32 func_0072ADA8(u8 *p);
extern s32 func_0072AEC0(u8 *p);
extern s32 func_0072B0C0(void);

/* Checks the 40-byte header of a message from the disc check server. In: `kind`, which message is expected; `b`, a
   value for the check; `outLen`, where to put the length of the body that follows; `msg`, the header; `flag`, set to 1
   when the kind test answers 0 (a special answer; what it stands for is not known yet). Out: 40 (the header's size in
   bytes) when the header is good, -106 (-0x6A) when it is not.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that read Sony's server's answer.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C6D80(s32 kind, s32 b, u32 *outLen, u8 *msg, s32 *flag) {
    s32 r;

    /* Step 1. The header's fixed parts must be right. */
    if (func_006C6A40(msg) < 0) {
        return -0x6A;
    }
    /* Step 2. It must be the kind of message expected. */
    r = func_006C6B30(kind, b, msg);
    if (r < 0) {
        return -0x6A;
    }
    if (r == 0) {
        *flag = 1;
    }
    /* Step 3. A further check of its contents, by kind. */
    if (kind == 5) {
        func_006C2F20(msg + 4);
    } else if (func_006C6C90(msg) < 0) {
        return -0x6A;
    }
    /* Step 4. Read the body's length from the header (the tenth 4-byte number, 36 bytes in), turned into this
       console's byte order. */
    *outLen = func_006C7B20(*(u32 *)(msg + 0x24));
    return 0x28;
}

/* Measures the parts of a disc check message and checks they add up to the length the header gave. In: `buf`, the
   message body; `len`, the expected length. Out: the length when it agrees, -106 (-0x6A) when not, or an error from
   the library's sealed routine (a routine not yet decompiled).
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it is
   one of the steps that read Sony's server's answer.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C6E50(u8 *buf, s32 len) {
    s32 r;
    u8 *p;

    /* Ask the sealed routine which optional part this message has. */
    r = func_0072B0C0();
    if (r < 0) {
        return r;
    }
    p = buf;
    if (r != 0) {
        if ((D_007547E8 & 1) == 0) {
            p = buf + func_006C3020(buf);
        }
    }
    /* Step over each part in turn, then compare. A length that does not add up gives -0x6A (-106). */
    p = p + func_006C3100(p);
    return (len == p - buf) ? (s32)(p - buf) : -0x6A;
}

/* Builds the body of the disc check's first message to Sony's server: two small parts, a 256-byte block that a sealed
   routine makes from the library's working data, and for some checks two further parts. In: `buf`, where to build it.
   Out: the bytes used, or a negative error.
   Part of the disc check (DNAS, Sony's online check that the disc is genuine). No direct call was found yet; it
   builds part of a message for Sony's server.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_006C53E8(u8 *buf) {
    u8 *p;
    s32 n;
    u32 i;
    u8 empty;
    u8 *src;
    u8 *base;

    /* Step 1. The two small parts. */
    p = buf + func_006C29C8(buf);
    p += func_006C2B08(p);
    /* Step 2. Have the sealed routine make the 256-byte block, and copy it in. */
    base = D_00744564;
    src = base + 0x10000;
    n = func_0072A430(D_00744564, src);
    if (n < 0) {
        return n;
    }
    for (i = 0; i < 0x100; i++) {
        p[i] = src[i];
    }
    p += n;
    /* Step 3. Ask whether the further parts are needed. On an error it measures an empty part in a one-byte spot of
       its own (`empty`, not the message) and returns only that size; nothing more is added to the message. */
    n = func_0072B0C0();
    if (n < 0) {
        empty = 0;
        return func_006C3020(&empty);
    }
    /* Step 4. Add the two further parts when they are needed. */
    if (n > 0 && !(D_007547E8 & 1)) {
        n = func_0072ADA8(p);
        if (n < 0) {
            return n;
        }
        p += n;
        n = func_0072AEC0(p);
        if (n < 0) {
            return n;
        }
        p += n;
    }
    return p - buf;
}
