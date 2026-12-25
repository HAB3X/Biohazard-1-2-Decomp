// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_thunks_f2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* INSDNAS.BIN (File 2): the forwarding routines of the BSAFE algorithm layer's method tables: each passes its arguments
   on to one routine of the same cipher or mode, some with a constant key length (0x10, 0x18 or 0x20) or with an input
   used as the output as well; the same code as netdnas's bsafe_thunks.c. */

#include "http/types_5.h"

extern s32 func_006D3790(u32 *p);
extern s32 func_006D5E48();
extern s32 func_006D6458();
extern s32 func_006D1808();
extern s32 func_006D4058();
extern s32 func_006D4110();
extern s32 func_006D47C0();
extern s32 func_006D4878();
extern s32 func_006D66A0();
extern s32 func_006D69B0();
extern s32 func_006D6A78();
extern s32 func_006D6090();
extern s32 func_006D6768();
extern s32 func_006D4C18();
extern s32 func_006D4CA8();
extern s32 func_006D4E70();
extern s32 func_006D4AF8();
extern s32 func_006D4B88();

/* A thin wrapper: passes all its values straight on to func_006D1808. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C97A0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D1808(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_006D6A78. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C97B8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D6A78(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_006D4058. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40D8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4058(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_006D4110. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4158(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4110(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_006D47C0. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4840(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D47C0(a, b, c, d, e, f, g);
}

/* A thin wrapper: passes all its values straight on to func_006D4878. What the function underneath does has not been
   worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D48C0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4878(a, b, c, d, e, f, g);
}

/* A thin wrapper around func_006D4058 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40B8(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

/* A thin wrapper around func_006D4058 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40F0(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

/* A thin wrapper around func_006D47C0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4820(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

/* A thin wrapper around func_006D47C0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4858(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

/* A thin wrapper around func_006D66A0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6700(void *a, void *b, void *c) {
    return func_006D66A0(a, b, b, c);
}

/* A thin wrapper around func_006D69B0 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6A10(void *a, void *b, void *c) {
    return func_006D69B0(a, b, b, c);
}

/* A thin wrapper around func_006D5E48 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D62D8(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x10);
}

/* A thin wrapper around func_006D6090 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D62F0(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x10);
}

/* A thin wrapper around func_006D5E48 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6308(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x18);
}

/* A thin wrapper around func_006D6090 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6320(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x18);
}

/* A thin wrapper around func_006D5E48 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6338(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x20);
}

/* A thin wrapper around func_006D6090 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6350(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x20);
}

/* A thin wrapper around func_006D6458 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6640(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x10, c);
}

/* A thin wrapper around func_006D6458 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6660(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x18, c);
}

/* A thin wrapper around func_006D6458 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6680(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x20, c);
}

/* A thin wrapper around func_006D6768 that fixes the key size at 16 bytes (128 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6950(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x10, c);
}

/* A thin wrapper around func_006D6768 that fixes the key size at 24 bytes (192 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6970(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x18, c);
}

/* A thin wrapper around func_006D6768 that fixes the key size at 32 bytes (256 bits). By the three sizes (16, 24 and
   32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6990(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x20, c);
}

/* A thin wrapper around func_006D4C18 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D88(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4C18(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_006D4CA8 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4DB8(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4CA8(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_006D4E70 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4F00(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4E70(a, b, c, b, d, e, f);
}

/* A thin wrapper around func_006D4AF8 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D38(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4AF8(a, b, c, b, d, e);
}

/* A thin wrapper around func_006D4B88 for working in place: the same memory is given as both input and output. What
   the function underneath does has not been worked out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D60(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4B88(a, b, c, b, d, e);
}

/* A thin wrapper around func_006D5E48 for working in place, with the key size fixed at 16 bytes (128 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6368(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x10);
}

/* A thin wrapper around func_006D6090 for working in place, with the key size fixed at 16 bytes (128 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6390(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x10);
}

/* A thin wrapper around func_006D5E48 for working in place, with the key size fixed at 24 bytes (192 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D63B8(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x18);
}

/* A thin wrapper around func_006D6090 for working in place, with the key size fixed at 24 bytes (192 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D63E0(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x18);
}

/* A thin wrapper around func_006D5E48 for working in place, with the key size fixed at 32 bytes (256 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6408(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x20);
}

/* A thin wrapper around func_006D6090 for working in place, with the key size fixed at 32 bytes (256 bits). By the
   three sizes (16, 24 and 32 bytes) this family belongs to the AES block scrambler.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6430(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x20);
}

/* Runs func_006D3790 on each of four numbers in a row. Out: 0. What the function underneath does has not been worked
   out yet; this comment says only what can be seen here.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D3988(u32 *p) {
    func_006D3790(p);
    func_006D3790(p + 1);
    func_006D3790(p + 2);
    func_006D3790(p + 3);
    return 0;
}
