// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > bsafe_thunks.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: forwarding routines of the BSAFE ciphers: each passes its arguments on to one routine, some with a constant
   key length or with one argument given twice. How many arguments most of the targets read is not known, so those
   forward all they could be given. */

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define func_0072E308 f2_func_0071A248
#define func_0072EBD0 f2_func_0071AB10
#define func_0072EC88 f2_func_0071ABC8
#define func_0072F338 f2_func_0071B278
#define func_0072F3F0 f2_func_0071B330
#define func_0072F670 f2_func_0071B5B0
#define func_0072F700 f2_func_0071B640
#define func_0072F790 f2_func_0071B6D0
#define func_0072F820 f2_func_0071B760
#define func_0072F9E8 f2_func_0071B928
#endif

#include "http/types_5.h"

extern s32 func_0073E640(u32 *p);
extern s32 func_0072EBD0();
extern s32 func_00740CF8();
extern s32 func_00741308();
extern s32 func_0072F790();
extern s32 func_0072EC88();
extern s32 func_0072F338();
extern s32 func_0072F3F0();
extern s32 func_0073C6B8();
extern s32 func_0073C7D8();
extern s32 func_0073EF08();
extern s32 func_0073EFC0();
extern s32 func_0073F670();
extern s32 func_0073F728();
extern s32 func_00741550();
extern s32 func_00741860();
extern s32 func_00741928();
extern s32 func_00740F40();
extern s32 func_00741618();
extern s32 func_0072F820();
extern s32 func_0072F9E8();
extern s32 func_0073FAC8();
extern s32 func_0073FB58();
extern s32 func_0073FD20();
extern s32 func_0072E308(u32 *p);
extern s32 func_0072F670();
extern s32 func_0072F700();
extern s32 func_0073F9A8();
extern s32 func_0073FA38();

/* Runs a scrambler record over a number of whole blocks.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC50(void *cipher, const u8 *input, u8 *output, s32 blocks) {
    return func_0072EBD0(cipher, input, output, blocks);
}

/* Frees a scrambler record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072ECD0(void *cipher) {
    return func_0072EC88(cipher);
}

/* A thin wrapper: passes all its values straight on to func_0072F338. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F3B8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0072F338(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_0072F3F0. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F438(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0072F3F0(a, b, c, d, e, f, g);
}

#ifdef VERSION_F1
/* A thin wrapper: passes all its values straight on to func_0073C6B8. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734650(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073C6B8(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_00741928. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734668(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_00741928(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_0073C7D8. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734680(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073C7D8(a, b, c, d, e, f, g);
}

/* Runs a scrambler record over a number of whole blocks. This is a second copy: the game's network programs each
   carry their own copy of the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EF88(void *cipher, const u8 *input, u8 *output, s32 blocks) {
    return func_0073EF08(cipher, input, output, blocks);
}

/* Frees a scrambler record. This is a second copy: the game's network programs each carry their own copy of the
   library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F008(void *cipher) {
    return func_0073EFC0(cipher);
}

/* A thin wrapper: passes all its values straight on to func_0073F670. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F6F0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073F670(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_0073F728. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F770(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073F728(a, b, c, d, e, f, g);
}
#endif /* VERSION_F1 */

/* A thin wrapper around func_0072EBD0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC30(void *a, void *b, void *c) {
    return func_0072EBD0(a, b, b, c);
}

/* A thin wrapper around func_0072EBD0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC68(void *a, void *b, void *c) {
    return func_0072EBD0(a, b, b, c);
}

/* A thin wrapper around func_0072F338 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F398(void *a, void *b, void *c) {
    return func_0072F338(a, b, b, c);
}

/* A thin wrapper around func_0072F338 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F3D0(void *a, void *b, void *c) {
    return func_0072F338(a, b, b, c);
}

#ifdef VERSION_F1
/* A thin wrapper around func_0073EF08 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EF68(void *a, void *b, void *c) {
    return func_0073EF08(a, b, b, c);
}

/* A thin wrapper around func_0073EF08 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EFA0(void *a, void *b, void *c) {
    return func_0073EF08(a, b, b, c);
}

/* A thin wrapper around func_0073F670 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F6D0(void *a, void *b, void *c) {
    return func_0073F670(a, b, b, c);
}

/* A thin wrapper around func_0073F670 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F708(void *a, void *b, void *c) {
    return func_0073F670(a, b, b, c);
}

/* A thin wrapper around func_00741550 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007415B0(void *a, void *b, void *c) {
    return func_00741550(a, b, b, c);
}

/* A thin wrapper around func_00741860 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007418C0(void *a, void *b, void *c) {
    return func_00741860(a, b, b, c);
}

/* A thin wrapper around func_00740CF8 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741188(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x10);
}

/* A thin wrapper around func_00740F40 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411A0(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x10);
}

/* A thin wrapper around func_00740CF8 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411B8(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x18);
}

/* A thin wrapper around func_00740F40 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411D0(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x18);
}

/* A thin wrapper around func_00740CF8 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411E8(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x20);
}

/* A thin wrapper around func_00740F40 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741200(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x20);
}

/* A thin wrapper around func_00741308 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007414F0(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x10, c);
}

/* A thin wrapper around func_00741308 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741510(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x18, c);
}

/* A thin wrapper around func_00741308 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741530(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x20, c);
}

/* A thin wrapper around func_00741618 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741800(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x10, c);
}

/* A thin wrapper around func_00741618 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741820(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x18, c);
}

/* A thin wrapper around func_00741618 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741840(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x20, c);
}
#endif /* VERSION_F1 */

/* A thin wrapper around func_0072F790 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F900(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F790(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_0072F820 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F930(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F820(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_0072F9E8 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072FA78(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F9E8(a, b, c, b, d, e, f);
}

#ifdef VERSION_F1
/* A thin wrapper around func_0073FAC8 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC38(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FAC8(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_0073FB58 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC68(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FB58(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_0073FD20 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FDB0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FD20(a, b, c, b, d, e, f);
}
#endif /* VERSION_F1 */

/* Runs triple DES with a starting value on data, taking the three 8-byte keys and the 8-byte starting value from 32
   bytes laid one after another.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00732998(void *a, void *b, u8 *c) {
    return func_0072F790(b, (s32)c, (s32)(c + 8), (s32)(c + 0x10), (s32)a, (s32)(c + 0x18), 1);
}

/* Runs func_0072E308 on each of four numbers in a row. Out: 0. What the function underneath does has not been worked
   out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072E500(u32 *p) {
    func_0072E308(p);
    func_0072E308(p + 1);
    func_0072E308(p + 2);
    func_0072E308(p + 3);
    return 0;
}

/* A thin wrapper around func_0072F670 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F8B0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0072F670(a, b, c, b, d, e);
}

/* A thin wrapper around func_0072F700 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F8D8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0072F700(a, b, c, b, d, e);
}

#ifdef VERSION_F1
/* A thin wrapper around func_0073F9A8 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FBE8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0073F9A8(a, b, c, b, d, e);
}

/* A thin wrapper around func_0073FA38 for two-key triple DES: the routine underneath takes three keys, and the first
   key is given again as the third.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC10(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0073FA38(a, b, c, b, d, e);
}

/* A thin wrapper around func_00740CF8 for working in place, with the key size fixed at 16 bytes (128 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741218(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x10);
}

/* A thin wrapper around func_00740F40 for working in place, with the key size fixed at 16 bytes (128 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741240(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x10);
}

/* A thin wrapper around func_00740CF8 for working in place, with the key size fixed at 24 bytes (192 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741268(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x18);
}

/* A thin wrapper around func_00740F40 for working in place, with the key size fixed at 24 bytes (192 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741290(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x18);
}

/* A thin wrapper around func_00740CF8 for working in place, with the key size fixed at 32 bytes (256 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007412B8(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x20);
}

/* A thin wrapper around func_00740F40 for working in place, with the key size fixed at 32 bytes (256 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007412E0(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x20);
}

/* Runs func_0073E640 on each of four numbers in a row. Out: 0. What the function underneath does has not been worked
   out yet; this comment says only what can be seen here.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073E838(u32 *p) {
    func_0073E640(p);
    func_0073E640(p + 1);
    func_0073E640(p + 2);
    func_0073E640(p + 3);
    return 0;
}
#endif /* VERSION_F1 */
