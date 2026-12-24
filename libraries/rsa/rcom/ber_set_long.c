// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > ber_set_long.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (ber_set_long.c). BER_ITEM_set_long: encodes a long as
   the contents of a BER INTEGER item.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include "rcom/bsafe.h"
#include "nethttp/rcom-1.1.0/ber_item.h"
#include "rcom/r_com.h"

/* a static of BER_ITEM_set_long in the donor; it stays in the game's data */
extern const unsigned char D_0071B3C0[1];

/* Makes a packed item hold a whole number, in as few bytes as it needs. Memory for the bytes is taken if the caller
   gives none. Out: 0, or 2 when memory runs out.
   @bug: a negative value is written as its magnitude with the top bit set, not in two's complement as
   BER_ITEM_get_long reads it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/ber_set_long.c BER_ITEM_set_long
int BER_ITEM_set_long(BER_ITEM *item, long value, void *outBufArg) {
    int isNeg;
    int nbytes;
    int i;
    unsigned int absval;
    int allocated;
    unsigned char *p;

    item->state = item->state & 0xfb;

    if (value == 0) {
        BER_ITEM_set_all(item, 0, 2, (void *)D_0071B3C0, 1, 0, 0);
        return 0;
    }

    if (value < 0) {
        absval = (unsigned int)(-value);
        isNeg = 1;
    } else {
        absval = (unsigned int)value;
        isNeg = 0;
    }

    allocated = 0;
    if (outBufArg == 0) {
        if ((outBufArg = (char *)R_malloc(sizeof(long))) == 0) {
            return 2;
        } else {
            allocated = 1;
        }
    }
    memset(outBufArg, 0, sizeof(long));

    p = (unsigned char *)outBufArg + sizeof(long) - 1;
    nbytes = 1;
    for (;;) {
        *--p = (unsigned char)absval;
        if (absval < 128) {
            break;
        }
        absval = absval >> 8;
        nbytes++;
    }

    for (i = 0; i < nbytes; i++) {
        ((unsigned char *)outBufArg)[i] = p[i];
    }

    if (isNeg) {
        ((unsigned char *)outBufArg)[0] |= 0x80;
    }

    BER_ITEM_set_all(item, 0, 2, outBufArg, nbytes, 0, allocated);
    return 0;
}
