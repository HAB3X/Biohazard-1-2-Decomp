// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_obj_verify.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_verify.c).
   RSA_verify: decrypts a signature with the public key and compares its tail with the digest.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - @bug: a mistake in the original code, kept because the game has it.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

#line 14

/* Checks an RSA signature against a fingerprint (`m`, `m_len` bytes): undoes the signature with the public key and
   compares its end with the fingerprint. Out: 1 when it fits, 0 when not.
   @bug: only the last `m_len` bytes of the undone signature are compared; the method's identifier before them, and
   the `type` the caller names, are never checked.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_verify.c RSA_verify
int RSA_verify(int type, unsigned char *m, unsigned int m_len, unsigned char *sigbuf, unsigned int siglen, RSA *rsa) {
    int result = 0;
    int itemLen2;
    unsigned char *buf = 0;
    void *ctx = 0;
    R_EITEM *item = 0;
    int itemLen = 0;

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (R_EITEMS_find_item(rsa->eitems, 16, 16, &itemLen, &item, 0) != 0) {
        goto end;
    }

    if (item == 0) {
        goto end;
    }

    itemLen2 = item->length;
    if ((buf = R_malloc(itemLen2)) == 0) {
        goto end;
    }

    if (PK_pub_dec(ctx, buf, &itemLen2, (void *)itemLen2, sigbuf, (void *)siglen, 0) != 0) {
        goto end;
    }

    if ((m_len != 0) && ((unsigned int)itemLen2 > m_len) && (memcmp(m, (char *)buf + (itemLen2 - m_len), m_len) == 0)) {
        result = 1;
    } else {
        result = 0;
    }

end:
    if (buf != 0) {
        R_free(buf);
    }
    return result;
}
