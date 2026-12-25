// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_nsa_f2.c */
/* netdnas, File 2 only: a routine of RSA's scrambling library that File 2's DNAS program has here and the library list
   does not link (the code is the library's own, as open-bn has it). It is built with the compiler's
   -fno-strict-aliasing switch, which this one needs to come out the same as the game's. Packing (BER or DER, the
   standard way) writes each value as a kind number, its length, then its bytes; unpacking reads it back. The words
   these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define BERDecodeBitString f2_func_00706D70

#include "rcom/berder.h"

/* Unpacks a row of on-off bits. Its first byte says how many bits at the end of the last byte are not used (0 to 7);
   the bytes after it hold the bits. Out: 0, with the bits' place, their length in bytes and the unused count; or the
   wrong-data error for an unused count of 8 or more, or a count above 0 with no bytes after it.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 BERDecodeBitString
int BERDecodeBitString(BER_ELEMENT *item, BerBitString *out)
{
    unsigned char unused = *item->data;
    if (unused >= 8)
        return BER_ERR_INPUT_DATA;
    if (unused != 0) {
        if (item->len < 2)
            return BER_ERR_INPUT_DATA;
    }
    if (item->len == 1) {
        out->data = 0;
        out->len = 0;
        out->unused = 0;
    } else {
        out->data = item->data + 1;
        out->len = item->len - 1;
        out->unused = *item->data;
    }
    return 0;
}
