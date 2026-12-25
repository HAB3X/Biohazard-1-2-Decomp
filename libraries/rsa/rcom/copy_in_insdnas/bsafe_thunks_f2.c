// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_thunks_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the passing-on routines of RSA's crypto library. Each passes its values on
   to one routine of the same scrambler, some with a key size fixed (16, 24 or 32 bytes), some with one memory given
   as both input and output, some with the first key given again as the third. The same code as netdnas's
   bsafe_thunks.c. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library to
   scramble, unscramble and check its data; the player sees only the check's progress. Source: decompiled for this
   project from the game's code; no donor. Words such as block, round keys and record are explained in
   libraries/README.md. What the routines underneath do, read from the game's code: func_006D4058 runs a scrambler
   record over whole blocks (through B_EncryptUpdate); func_006D47C0 runs an unscrambler record over whole blocks
   (through B_DecryptUpdate); func_006D4110 and func_006D4878 finish and destroy those records; func_006D66A0 and
   func_006D69B0 scramble and unscramble data with a record; func_006D5E48 makes an algorithm record and a key record
   and scrambles or unscrambles data with them in one call; func_006D6458 makes the two records and starts
   scrambling.
   Games: File 2 only.
   Versions: Japanese. */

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

/* Passes all its values on to func_006D1808, the first library call of the DNAS installer's unpacking steps
   (inetdnas_f2.c step 0, "open the library"). Runs once at the start of each block of protected data the installer
   unpacks.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C97A0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D1808(a, b, c, d, e, f, g);
}

/* Passes all its values on to func_006D6A78, which calls four other library routines (not read yet). No caller was
   found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006C97B8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D6A78(a, b, c, d, e, f, g);
}

/* Runs a scrambler record over whole blocks: passes all its values on to func_006D4058. Runs during the DNAS check:
   the triple DES one-call scrambler (func_006D4C18) uses it as its "run" step.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40D8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4058(a, b, c, d, e, f, g);
}

/* Finishes and destroys a scrambler record: passes all its values on to func_006D4110. Runs during the DNAS check:
   the triple DES one-call scrambler (func_006D4C18) uses it as its "finish" step.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4158(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4110(a, b, c, d, e, f, g);
}

/* Runs an unscrambler record over whole blocks: passes all its values on to func_006D47C0. Runs during the DNAS
   check: the two-key triple DES one-call unscramblers (func_006D4CA8, func_006D4E70) use it as their "run" step.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4840(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D47C0(a, b, c, d, e, f, g);
}

/* Finishes and destroys an unscrambler record: passes all its values on to func_006D4878. Runs during the DNAS
   check: the two-key triple DES one-call unscramblers (func_006D4CA8, func_006D4E70) use it as their "finish" step.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D48C0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_006D4878(a, b, c, d, e, f, g);
}

/* Scrambles whole blocks in place with a scrambler record: calls func_006D4058 with the same memory as input and
   output. No caller was found in the C or the asm (the library may reach it through a function table).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40B8(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

/* Scrambles whole blocks in place with a scrambler record, the same as func_006D40B8: calls func_006D4058 with the
   same memory as input and output. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D40F0(void *a, void *b, void *c) {
    return func_006D4058(a, b, b, c);
}

/* Unscrambles whole blocks in place with an unscrambler record: calls func_006D47C0 with the same memory as input
   and output. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4820(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

/* Unscrambles whole blocks in place with an unscrambler record, the same as func_006D4820: calls func_006D47C0 with
   the same memory as input and output. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4858(void *a, void *b, void *c) {
    return func_006D47C0(a, b, b, c);
}

/* Scrambles data in place with a scrambler record: calls func_006D66A0 (which goes through B_EncryptUpdate) with the
   same memory as input and output. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6700(void *a, void *b, void *c) {
    return func_006D66A0(a, b, b, c);
}

/* Unscrambles data in place with an unscrambler record: calls func_006D69B0 (which goes through B_DecryptUpdate)
   with the same memory as input and output. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6A10(void *a, void *b, void *c) {
    return func_006D69B0(a, b, b, c);
}

/* One-call scramble or unscramble with a 16-byte (128-bit) key: passes its values on to func_006D5E48 with the key
   size fixed at 16. Key sizes of 16, 24 and 32 bytes are those of AES, a standard block scrambler, but the code here
   does not show which scrambler it is. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D62D8(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x10);
}

/* Passes its values on to func_006D6090 (the other routine of the same family, not read yet) with the key size fixed
   at 16 bytes (128 bits). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D62F0(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x10);
}

/* One-call scramble or unscramble with a 24-byte (192-bit) key: passes its values on to func_006D5E48 with the key
   size fixed at 24. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6308(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x18);
}

/* Passes its values on to func_006D6090 (the other routine of the same family, not read yet) with the key size fixed
   at 24 bytes (192 bits). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6320(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x18);
}

/* One-call scramble or unscramble with a 32-byte (256-bit) key: passes its values on to func_006D5E48 with the key
   size fixed at 32. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6338(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D5E48(a, b, c, d, e, 0x20);
}

/* Passes its values on to func_006D6090 (the other routine of the same family, not read yet) with the key size fixed
   at 32 bytes (256 bits). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6350(void *a, void *b, void *c, void *d, s32 e) {
    return func_006D6090(a, b, c, d, e, 0x20);
}

/* Starts scrambling with a 16-byte (128-bit) key: passes its values on to func_006D6458, which makes the algorithm
   and key records and starts them. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6640(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x10, c);
}

/* Starts scrambling with a 24-byte (192-bit) key: passes its values on to func_006D6458. No caller was found in the
   C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6660(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x18, c);
}

/* Starts scrambling with a 32-byte (256-bit) key: passes its values on to func_006D6458. No caller was found in the
   C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6680(void *a, void *b, s32 c) {
    return func_006D6458(a, b, 0x20, c);
}

/* Passes its values on to func_006D6768 (the matching start routine of the same family, not read yet) with the key
   size fixed at 16 bytes (128 bits). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6950(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x10, c);
}

/* Passes its values on to func_006D6768 (not read yet) with the key size fixed at 24 bytes (192 bits). No caller was
   found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6970(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x18, c);
}

/* Passes its values on to func_006D6768 (not read yet) with the key size fixed at 32 bytes (256 bits). No caller was
   found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6990(void *a, void *b, s32 c) {
    return func_006D6768(a, b, 0x20, c);
}

/* Two-key triple DES, scrambling, in one call: passes its values on to the triple DES one-call scrambler
   func_006D4C18 (func_00BFD0E8_f2.c), giving the first key again as the third. No caller was found in the C or the
   asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D88(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4C18(a, b, c, b, d, e, f);
}

/* Two-key triple DES, unscrambling, in one call: passes its values on to func_006D4CA8 (a one-call unscrambler that
   runs through func_006D4840 and func_006D48C0), giving the first key again as the third. No caller was found in the
   C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4DB8(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4CA8(a, b, c, b, d, e, f);
}

/* Two-key triple DES, unscrambling, in one call: passes its values on to func_006D4E70 (another one-call unscrambler
   that runs through func_006D4840 and func_006D48C0), giving the first key again as the third. No caller was found
   in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4F00(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_006D4E70(a, b, c, b, d, e, f);
}

/* Two-key triple DES in one call: passes its values on to func_006D4AF8 (not read yet; it takes one value fewer than
   func_006D4C18), giving the first key again as the third. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D38(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4AF8(a, b, c, b, d, e);
}

/* Two-key triple DES in one call: passes its values on to func_006D4B88 (not read yet; it takes one value fewer than
   func_006D4C18), giving the first key again as the third. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D4D60(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_006D4B88(a, b, c, b, d, e);
}

/* One-call scramble or unscramble in place with a 16-byte (128-bit) key: calls func_006D5E48 with the first value
   given again as the third (the same memory as input and output). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6368(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x10);
}

/* Passes its values on to func_006D6090 (not read yet) in place (the first value given again as the third), with the
   key size fixed at 16 bytes (128 bits). No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6390(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x10);
}

/* One-call scramble or unscramble in place with a 24-byte (192-bit) key: calls func_006D5E48 with the first value
   given again as the third. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D63B8(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x18);
}

/* Passes its values on to func_006D6090 (not read yet) in place, with the key size fixed at 24 bytes (192 bits). No
   caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D63E0(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x18);
}

/* One-call scramble or unscramble in place with a 32-byte (256-bit) key: calls func_006D5E48 with the first value
   given again as the third. No caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6408(s32 a, s32 b, s32 c, s32 d) {
    return func_006D5E48(a, b, a, c, d, 0x20);
}

/* Passes its values on to func_006D6090 (not read yet) in place, with the key size fixed at 32 bytes (256 bits). No
   caller was found in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D6430(s32 a, s32 b, s32 c, s32 d) {
    return func_006D6090(a, b, a, c, d, 0x20);
}

/* Fills four 4-byte numbers in a row (16 bytes) with bytes from the library's simple number maker: func_006D3790
   builds each number from four of the maker's answers, each scaled to a byte (0 to 255). Out: 0. No caller was found
   in the C or the asm.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_006D3988(u32 *p) {
    func_006D3790(p);
    func_006D3790(p + 1);
    func_006D3790(p + 2);
    func_006D3790(p + 3);
    return 0;
}
