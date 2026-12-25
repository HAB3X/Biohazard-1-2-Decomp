// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_obj_crypt.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_crypt.c).
   RSA_public_encrypt, RSA_private_encrypt and RSA_public_decrypt through the object's PK context; they return the
   output length or 0.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

/* Scrambles a short block (`flen` bytes, shorter than the key) with an RSA public key, so that only the private
   key's holder can read it. Filling kind 2 (the filling for SSL 2 compatibility) is passed on as SSL-C's mark for it,
   2048; any other kind as 0 (the standard filling). Out: the result's length in bytes, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_public_encrypt
int RSA_public_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_pub_enc(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}

/* Runs a short block through an RSA private key: the step behind signing, which anyone can then undo with the public
   key. Filling kinds as in RSA_public_encrypt. Out: the result's length in bytes, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_private_encrypt
int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_priv_enc(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}

/* Undoes a block made with an RSA private key, using the public key: the step behind checking a signature. Filling
   kinds as in RSA_public_encrypt. Out: the result's length in bytes, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_crypt.c RSA_public_decrypt
int RSA_public_decrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding) {
    int result = 0;
    void *ctx = 0;
    int outLen;
    int padtype = 0;

    if (padding == 2) {
        padtype = 2048;
    }

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_pub_dec(ctx, to, &outLen, (void *)-1, from, (void *)flen, (void *)padtype) != 0) {
        goto end;
    }
    result = outLen;
end:
    return result;
}
