// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > bsafe_thunks.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* netdnas: short forwarding routines of the DNAS check's scrambling (Sony's online disc check, run before the game goes
   online). Each passes its values on to one routine, some with a fixed key size or with one value given twice. Where
   the routine underneath reads fewer values than could be given, all are passed on anyway.
   Words used here: to scramble is to encrypt (turn data into bytes only the holder of the key, a secret number, can
   turn back); to unscramble is to decrypt. A block scrambler works on fixed-size pieces of data (blocks). DES is an old
   standard one with 8-byte blocks and 8-byte keys; triple DES runs DES three times with three keys (with two keys, the
   first is used again as the third). AES is a newer standard one with 16-byte blocks and keys of 16, 24 or 32 bytes. A
   scrambler record is the memory that holds one scrambling job: which scrambler, its key and how far it has got; making
   one sets a job up, finishing it writes out the last bytes and frees it. A starting value is a made-up block that the
   chaining rule (the way each block is mixed with the one before, so equal blocks do not come out equal) mixes into the
   first block. */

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

/* Scrambles a number of 8-byte blocks with a scrambler record that is already set up (func_0072EBD0 runs the library's
   scramble step, B_EncryptUpdate, over them). Out: 0 when it worked, -2 when not every byte came out, else the
   library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC50(void *cipher, const u8 *input, u8 *output, s32 blocks) {
    return func_0072EBD0(cipher, input, output, blocks);
}

/* Finishes a scrambling job and frees its scrambler record (func_0072EC88 runs the library's finish step,
   B_EncryptFinal, then frees the record). Out: 0 when the finish worked, else its error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072ECD0(void *cipher) {
    return func_0072EC88(cipher);
}

/* Unscrambles a number of 8-byte blocks with an unscrambling record that is already set up (func_0072F338 runs the
   library's unscramble step, B_DecryptUpdate, over them). Out: 0 when it worked, -2 when not every byte came out, else
   the library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F3B8(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0072F338(a, b, c, d, e, f, g);
}

/* Finishes an unscrambling job and frees its record (func_0072F3F0 runs the library's finish step, B_DecryptFinal, then
   frees the record). Out: 0 when the finish worked, else its error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F438(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0072F3F0(a, b, c, d, e, f, g);
}

#ifdef VERSION_F1
/* Calls func_0073C6B8. Its code is kept scrambled in the program and only unscrambled when it first runs (it calls
   func_0073AC58 to do that), so what it does cannot be read from the disc copy yet. The DNAS installer's steps
   (installer_steps_f1.c) call it first, to open the library before they handle a block of protected data such as the
   online update. Out: its answer; below 0 is a failure. File 1 only: File 2's installer lives in INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734650(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073C6B8(a, b, c, d, e, f, g);
}

/* Restarts the second processor (the IOP, which runs the disc and network drivers) from a given file of system
   programs, if a check accepts the file: func_00741928 does it, a copy of func_00732FA8 in
   libraries/sony/dnas/dnas_glue.c. Out: the restart's result, or 0 when it was not done.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734668(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_00741928(a, b, c, d, e, f, g);
}

/* Calls func_0073C7D8, whose code is kept scrambled in the program until it first runs (it calls func_0073AC58 to
   unscramble itself), so what it does cannot be read from the disc copy yet. The DNAS installer's steps
   (installer_steps_f1.c) call it last, to close the library, whether the job worked or failed. File 1 only: File 2's
   installer lives in INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00734680(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073C7D8(a, b, c, d, e, f, g);
}

/* Scrambles a number of 8-byte blocks with a scrambler record that is already set up, like func_0072EC50. Out: 0 when
   it worked, -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EF88(void *cipher, const u8 *input, u8 *output, s32 blocks) {
    return func_0073EF08(cipher, input, output, blocks);
}

/* Finishes a scrambling job and frees its scrambler record, like func_0072ECD0. Out: 0 when the finish worked, else its
   error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F008(void *cipher) {
    return func_0073EFC0(cipher);
}

/* Unscrambles a number of 8-byte blocks with an unscrambling record that is already set up, like func_0072F3B8. Out: 0
   when it worked, -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F6F0(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073F670(a, b, c, d, e, f, g);
}

/* Finishes an unscrambling job and frees its record, like func_0072F438. Out: 0 when the finish worked, else its error
   number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F770(void *a, void *b, void *c, void *d, void *e, void *f, void *g) {
    return func_0073F728(a, b, c, d, e, f, g);
}
#endif /* VERSION_F1 */

/* Scrambles a number of 8-byte blocks where they lie (the same memory is given as input and output), with a scrambler
   record that is already set up; func_0072EBD0 does the work. Out: 0 when it worked, -2 when not every byte came out,
   else the library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC30(void *a, void *b, void *c) {
    return func_0072EBD0(a, b, b, c);
}

/* The same as func_0072EC30 (a second, identical routine): scrambles 8-byte blocks where they lie with a ready
   scrambler record. Out: 0 when it worked, -2 when not every byte came out, else the library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072EC68(void *a, void *b, void *c) {
    return func_0072EBD0(a, b, b, c);
}

/* Unscrambles a number of 8-byte blocks where they lie (the same memory is given as input and output), with an
   unscrambling record that is already set up; func_0072F338 does the work. Out: 0 when it worked, -2 when not every
   byte came out, else the library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F398(void *a, void *b, void *c) {
    return func_0072F338(a, b, b, c);
}

/* The same as func_0072F398 (a second, identical routine): unscrambles 8-byte blocks where they lie with a ready
   record. Out: 0 when it worked, -2 when not every byte came out, else the library's error number.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F3D0(void *a, void *b, void *c) {
    return func_0072F338(a, b, b, c);
}

#ifdef VERSION_F1
/* Scrambles a number of 8-byte blocks where they lie, with a ready scrambler record, like func_0072EC30. Out: 0 when it
   worked, -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EF68(void *a, void *b, void *c) {
    return func_0073EF08(a, b, b, c);
}

/* The same as func_0073EF68 (a second, identical routine): scrambles 8-byte blocks where they lie. Out: 0 when it
   worked, -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073EFA0(void *a, void *b, void *c) {
    return func_0073EF08(a, b, b, c);
}

/* Unscrambles a number of 8-byte blocks where they lie, with a ready record, like func_0072F398. Out: 0 when it worked,
   -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F6D0(void *a, void *b, void *c) {
    return func_0073F670(a, b, b, c);
}

/* The same as func_0073F6D0 (a second, identical routine): unscrambles 8-byte blocks where they lie. Out: 0 when it
   worked, -2 when not every byte came out, else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073F708(void *a, void *b, void *c) {
    return func_0073F670(a, b, b, c);
}

/* Scrambles a number of 16-byte (AES-sized) blocks where they lie, with a scrambler record that is already set up;
   func_00741550 runs the library's scramble step over them. Out: 0 when it worked, -2 when not every byte came out,
   else the library's error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007415B0(void *a, void *b, void *c) {
    return func_00741550(a, b, b, c);
}

/* Unscrambles a number of 16-byte (AES-sized) blocks where they lie, with a ready record; func_00741860 runs the
   library's unscramble step over them. Out: 0 when it worked, -2 when not every byte came out, else the library's error
   number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007418C0(void *a, void *b, void *c) {
    return func_00741860(a, b, b, c);
}

/* Scrambles data with AES and a 16-byte key (128 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741188(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x10);
}

/* Unscrambles data with AES and a 16-byte key (128 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411A0(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x10);
}

/* Scrambles data with AES and a 24-byte key (192 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411B8(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x18);
}

/* Unscrambles data with AES and a 24-byte key (192 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411D0(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x18);
}

/* Scrambles data with AES and a 32-byte key (256 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007411E8(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740CF8(a, b, c, d, e, 0x20);
}

/* Unscrambles data with AES and a 32-byte key (256 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. Out: 0 when it worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741200(void *a, void *b, void *c, void *d, s32 e) {
    return func_00740F40(a, b, c, d, e, 0x20);
}

/* Sets up an AES scrambler record with a 16-byte key (128 bits): the routine underneath (func_00741308) makes the key
   and the record and starts the job, ready for the 16-byte block scramble steps. Out: 0 when it worked, else an error
   number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007414F0(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x10, c);
}

/* Sets up an AES scrambler record with a 24-byte key (192 bits): the routine underneath (func_00741308) makes the key
   and the record and starts the job, ready for the 16-byte block scramble steps. Out: 0 when it worked, else an error
   number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741510(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x18, c);
}

/* Sets up an AES scrambler record with a 32-byte key (256 bits): the routine underneath (func_00741308) makes the key
   and the record and starts the job, ready for the 16-byte block scramble steps. Out: 0 when it worked, else an error
   number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741530(void *a, void *b, s32 c) {
    return func_00741308(a, b, 0x20, c);
}

/* Sets up an AES unscrambling record with a 16-byte key (128 bits): the routine underneath (func_00741618) makes the
   key and the record and starts the job, ready for the 16-byte block unscramble steps. Out: 0 when it worked, else an
   error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741800(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x10, c);
}

/* Sets up an AES unscrambling record with a 24-byte key (192 bits): the routine underneath (func_00741618) makes the
   key and the record and starts the job, ready for the 16-byte block unscramble steps. Out: 0 when it worked, else an
   error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741820(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x18, c);
}

/* Sets up an AES unscrambling record with a 32-byte key (256 bits): the routine underneath (func_00741618) makes the
   key and the record and starts the job, ready for the 16-byte block unscramble steps. Out: 0 when it worked, else an
   error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741840(void *a, void *b, s32 c) {
    return func_00741618(a, b, 0x20, c);
}
#endif /* VERSION_F1 */

/* Scrambles a number of 8-byte blocks with triple DES, two keys and a starting value, in one call (func_0072F790 makes
   the record, runs it and frees it). Two-key triple DES: the routine underneath takes three keys, and this gives the
   first key again as the third. Out: 0 when it worked, -1 when it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F900(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F790(a, b, c, b, d, e, f);
}

/* Unscrambles a number of 8-byte blocks with triple DES, two keys and a starting value, in one call (func_0072F820
   makes the record, runs it and frees it). Two-key triple DES: the routine underneath takes three keys, and this gives
   the first key again as the third. Out: 0 when it worked, -1 when it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F930(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F820(a, b, c, b, d, e, f);
}

/* Does the same as func_0072F930 through func_0072F9E8, a second routine with the same code as func_0072F820:
   unscrambles 8-byte blocks with triple DES, two keys and a starting value. Two-key triple DES: the routine underneath
   takes three keys, and this gives the first key again as the third. Out: 0 when it worked, -1 when it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072FA78(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0072F9E8(a, b, c, b, d, e, f);
}

#ifdef VERSION_F1
/* Scrambles a number of 8-byte blocks with triple DES, two keys and a starting value, in one call, like func_0072F900.
   Two-key triple DES: the routine underneath takes three keys, and this gives the first key again as the third. Out: 0
   or -1.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC38(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FAC8(a, b, c, b, d, e, f);
}

/* Unscrambles a number of 8-byte blocks with triple DES, two keys and a starting value, in one call, like
   func_0072F930. Two-key triple DES: the routine underneath takes three keys, and this gives the first key again as the
   third. Out: 0 or -1.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC68(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FB58(a, b, c, b, d, e, f);
}

/* Unscrambles a number of 8-byte blocks with triple DES, two keys and a starting value, like func_0073FC68 (through a
   second routine with the same code). Two-key triple DES: the routine underneath takes three keys, and this gives the
   first key again as the third. Out: 0 or -1.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FDB0(void *a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_0073FD20(a, b, c, b, d, e, f);
}
#endif /* VERSION_F1 */

/* Scrambles one 8-byte block with triple DES and a starting value, in one call. The three 8-byte keys and the 8-byte
   starting value come from 32 bytes laid one after another (keys at 0, 8 and 16 bytes, the starting value at 24). Out:
   0 when it worked, -1 when it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00732998(void *a, void *b, u8 *c) {
    return func_0072F790(b, (s32)c, (s32)(c + 8), (s32)(c + 0x10), (s32)a, (s32)(c + 0x18), 1);
}

/* Fills 16 bytes with random bytes: four 4-byte numbers in a row, each made by func_0072E308 from four random bytes
   (each byte a random number from 0 to 2,147,483,647 scaled to 0 to 255). The random numbers are not safe for keys (see
   func_0072E218). Out: 0.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072E500(u32 *p) {
    func_0072E308(p);
    func_0072E308(p + 1);
    func_0072E308(p + 2);
    func_0072E308(p + 3);
    return 0;
}

/* Scrambles a number of 8-byte blocks with triple DES and two keys, without a starting value (no chaining rule: each
   block on its own), in one call (func_0072F670 makes the record, runs it and frees it). Two-key triple DES: the
   routine underneath takes three keys, and this gives the first key again as the third. Out: 0 when it worked, -1 when
   it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F8B0(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0072F670(a, b, c, b, d, e);
}

/* Unscrambles a number of 8-byte blocks with triple DES, two keys and no starting value, in one call (func_0072F700
   makes the record, runs it and frees it). Two-key triple DES: the routine underneath takes three keys, and this gives
   the first key again as the third. Out: 0 when it worked, -1 when it failed.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0072F8D8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0072F700(a, b, c, b, d, e);
}

#ifdef VERSION_F1
/* Scrambles a number of 8-byte blocks with triple DES and two keys, no starting value, like func_0072F8B0. Two-key
   triple DES: the routine underneath takes three keys, and this gives the first key again as the third. Out: 0 or -1.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FBE8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0073F9A8(a, b, c, b, d, e);
}

/* Unscrambles a number of 8-byte blocks with triple DES and two keys, no starting value, like func_0072F8D8.
   Two-key triple DES: the routine underneath takes three keys, and this gives the first key again as the third. Out: 0
   or -1.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073FC10(s32 a, s32 b, s32 c, s32 d, s32 e) {
    return func_0073FA38(a, b, c, b, d, e);
}

/* Scrambles data with AES and a 16-byte key (128 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it worked, else
   an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741218(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x10);
}

/* Unscrambles data with AES and a 16-byte key (128 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it
   worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741240(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x10);
}

/* Scrambles data with AES and a 24-byte key (192 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it worked, else
   an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741268(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x18);
}

/* Unscrambles data with AES and a 24-byte key (192 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it
   worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_00741290(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x18);
}

/* Scrambles data with AES and a 32-byte key (256 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740CF8) makes the key and the scrambler record, runs it over the data, finishes and frees
   both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it worked, else
   an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007412B8(s32 a, s32 b, s32 c, s32 d) {
    return func_00740CF8(a, b, a, c, d, 0x20);
}

/* Unscrambles data with AES and a 32-byte key (256 bits; a bit is one on-off digit, 8 to a byte), in one call: the
   routine underneath (func_00740F40) makes the key and the unscrambling record, runs it over the data, finishes and
   frees both. The data is worked on where it lies (the same memory is given as input and output). Out: 0 when it
   worked, else an error number.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_007412E0(s32 a, s32 b, s32 c, s32 d) {
    return func_00740F40(a, b, a, c, d, 0x20);
}

/* Fills 16 bytes with random bytes, like func_0072E500, from the second random-number maker (func_0073E640 makes each
   4-byte number from four random bytes). Not safe for keys. Out: 0.
   A second copy, in the part of File 1's DNAS program that handles protected data such as the online update (the DNAS
   installer); File 2 keeps that part in its own program, INSDNAS.BIN.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
s32 func_0073E838(u32 *p) {
    func_0073E640(p);
    func_0073E640(p + 1);
    func_0073E640(p + 2);
    func_0073E640(p + 3);
    return 0;
}
#endif /* VERSION_F1 */
