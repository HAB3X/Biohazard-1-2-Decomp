// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_nsa_f2.c */
/* netdnas, File 2 only: functions of the RSA RCOM library that the library list does not link and that need
   -fno-strict-aliasing. The bodies are the library's own; the #define below stands for this overlay's name.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define BERDecodeBitString f2_func_00706D70

#include "rcom/berder.h"

/* Reads a packed string of bits: a count of unused bits in the last byte, then the bytes. Out: 0, or an error for a
   count of 8 or more or other wrong data.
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
