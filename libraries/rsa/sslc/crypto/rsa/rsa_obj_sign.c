// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_obj_sign.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_sign.c).
   RSA_sign: wraps a digest in a DigestInfo for its type and signs it.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

extern char D_0071D7D0[];

extern char D_0071D7E0[];

extern char D_0071D7E8[];

extern char D_0071D7F0[];

extern char D_0071D800[];

/* Signs a fingerprint (`m`, `m_len` bytes) with an RSA private key. It first wraps the fingerprint with the packed
   identifier of its method, as the RSA signing rules ask, then signs that into `sigret`. `type` names the method by
   the library's number: 4 MD5, 3 MD2, 64 SHA-1, 41 the older SHA, 117 RIPEMD-160 (the bytes beside each are that
   method's identifier). Out: on success, the number the key work area gives for question 259, which is also passed
   to it as the room for the signature; -1 on failure or for any other method.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_sign.c RSA_sign
int RSA_sign(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret, unsigned int *siglen, RSA *rsa) {
    int result = -1;
    int info;
    int encLen;
    void *ctx = 0;
    void *algOid = 0;

    ctx = rsa_get_pk_ctx(rsa);
    if (ctx == 0) {
        goto end;
    }

    if (PK_get_info(ctx, 259, 0, &info) != 0) {
        goto end;
    }

    switch (type) {
    case 4:
        algOid = D_0071D7D0 /* "\x2a\x86\x48\x86\xf7\x0d\x02\x05" */;
        break;
    case 41:
        algOid = D_0071D7E0 /* "\x2b\x0e\x03\x02\x12" */;
        break;
    case 64:
        algOid = D_0071D7E8 /* "\x2b\x0e\x03\x02\x1a" */;
        break;
    case 3:
        algOid = D_0071D7F0 /* "\x2a\x86\x48\x86\xf7\x0d\x02\x02" */;
        break;
    case 117:
        algOid = D_0071D800 /* "\x2b\x24\x03\x02\x01" */;
        break;
    default:
        goto end;
    }

    PK_encode_pkcs1_digest(sigret, &encLen, 10000, algOid, m, m_len);

    if (PK_sign(ctx, sigret, siglen, (void *)info, sigret, (void *)encLen, 0) != 0) {
        goto end;
    }
    result = info;

end:
    return result;
}
