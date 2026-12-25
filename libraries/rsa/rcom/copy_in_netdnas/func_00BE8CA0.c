// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BE8CA0.c */
/* netdnas: unpacks a 2-byte number that must equal a set value. Packing (BER or DER, the standard way) writes each
   value as a kind number, its length, then its bytes; unpacking reads it back. The words these comments use are
   explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Unpacks a whole number from 0 to 65,535 and checks it equals the value the caller expects (a version number in a
   message, say). Out: 0 when it does, the wrong-data error when it differs, or the unpacker's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE8CA0.c func_00BE8CA0
s32 BERConstraintUint2(const BER_ELEMENT *item, const u16 *expected) {
    u16 number;
    s32 status = BERDecodeUint2(item, &number);

    if (status) {
        return status;
    }
    return number == *expected ? 0 : BER_ERR_INPUT_DATA;
}
