// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_rand.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_rand.c). BN_rand of RCOM: the random bytes come
   from R_rand_bytes on the random object rng, the buffer has one more byte, buf[1] is set only when there are two
   bytes, and a failed allocation reports no error.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bn/bn_lcl_2.h"
#include "rcom/r_rand.h"

/* Makes a random big number of a given number of bits (binary digits). Its top bit is always set, so the number has
   that many bits; when `top` asks, the top two are set; when `bottom` asks, the lowest is set (an odd number). Keys
   are made from such numbers. Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The security code makes such
   numbers while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_rand.c BN_rand
#line 13

int BN_rand(rnd, rd, bits, top, bottom)
BIGNUM *rnd;
void *rd;
int bits;
int top;
int bottom;
{
    unsigned char *buf = NULL;
    int ret = 0, bit, bytes, mask;

    /* Step 1. How many bytes, which bit of the first byte is the top one, and the bits above it to clear. */
    bytes = (bits + 7) / 8;
    bit = (bits - 1) % 8;
    mask = 0xff << bit;

    buf = (unsigned char *)R_malloc(bytes + 1);
    if (buf == NULL) {
        goto err;
    }

    /* Step 2. Fill with random bytes, then set the top bit (or top two when asked) and clear the bits above it. */
    R_rand_bytes(rd, buf, bytes + 1);
    if (top) {
        if (bit == 0) {
            buf[0] = 1;
            if (bytes >= 2) {
                buf[1] |= 0x80;
            }
        } else {
            buf[0] |= (3 << (bit - 1));
            buf[0] &= ~(mask << 1);
        }
    } else {
        buf[0] |= (1 << bit);
        buf[0] &= ~(mask << 1);
    }
    if (bottom) {
        buf[bytes - 1] |= 1;
    }
    /* Step 3. Turn the bytes into the big number; wipe and free the bytes. */
    if (BN_bin2bn(buf, bytes, rnd) == NULL) {
        goto err;
    }
    ret = 1;
err:
    if (buf != NULL) {
        memset(buf, 0, bytes);
        R_free(buf);
    }
    return (ret);
}
