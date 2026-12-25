// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > dsa > dsa_sign_cb_sign_cb.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dsa_sign_cb.c). dsa_sign_cb and dsa_sign_setup_cb: DSA_sign and
   DSA_sign_setup of SSLeay (crypto/dsa/dsa_sign.c) with BIGNUMs on the stack, the Montgomery context cached and BN_rand
   with a random object.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - list (stack): a growing list of entries.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "nethttp/sslc-2.1.0/crypto/asn1/asn1.h"
#include "nethttp/sslc-2.1.0/crypto/dsa/dsa.h"
#include "rcom/r_rand.h"
/* Signs a fingerprint with a DSA private key and writes the signature's two numbers (r and s) as packed items into
   `sig`, setting `siglen` to its length. A fingerprint longer than the key's number q or than 52 bytes (the room
   kept for each number) is refused. It uses the values prepared ahead (see dsa_sign_setup_cb) when the key holds
   them, else prepares them now. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
#line 30  /* the line number is part of the binary */

// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_sign_cb.c dsa_sign_cb
#line 30

int dsa_sign_cb(type, dgst, dlen, sig, siglen, dsa)
int type;
unsigned char *dgst;
int dlen;
unsigned char *sig;
unsigned int *siglen;
DSA *dsa;
{
    int ret = 0;
    int i;
    int reason = ERR_R_BN_LIB;
    BN_CTX ctx;
    BIGNUM m;
    BIGNUM xr;
    BIGNUM s;
    BIGNUM *r = NULL;
    BIGNUM *kinv = NULL;
    unsigned char rbuf[52];
    unsigned char sbuf[52];
    ASN1_INTEGER rbs;
    ASN1_INTEGER sbs;
    long len; /* match: a long (64 bits here) is needed for the lengths' sum to rebuild the same code */
    unsigned char *p;

    BN_CTX_init(&ctx);
    BN_init(&m);
    BN_init(&xr);
    BN_init(&s);

    i = BN_num_bytes(dsa->q);
    if ((dlen > i) || (dlen > 52)) {
        reason = 100;
        goto err;
    }

    if ((dsa->kinv == NULL) || (dsa->r == NULL)) {
        if (!DSA_sign_setup(dsa, &ctx, &kinv, &r)) {
            goto err;
        }
    } else {
        kinv = dsa->kinv;
        r = dsa->r;
        dsa->kinv = NULL;
        dsa->r = NULL;
    }

    if (BN_bin2bn(dgst, dlen, &m) == NULL) {
        goto err;
    }

    if (!BN_mod_mul(&xr, dsa->priv_key, r, dsa->q, &ctx)) {
        goto err;
    }
    if (!BN_add(&s, &xr, &m)) {
        goto err;
    }
    if (BN_cmp(&s, dsa->q) > 0) {
        BN_sub(&s, &s, dsa->q);
    }
    if (!BN_mod_mul(&s, &s, kinv, dsa->q, &ctx)) {
        goto err;
    }

    rbs.data = rbuf;
    rbs.type = V_ASN1_INTEGER;
    rbs.length = BN_bn2bin(r, rbs.data);
    sbs.data = sbuf;
    sbs.type = V_ASN1_INTEGER;
    sbs.length = BN_bn2bin(&s, sbs.data);

    len = i2d_ASN1_INTEGER(&rbs, NULL);
    len += i2d_ASN1_INTEGER(&sbs, NULL);

    p = sig;
    ASN1_put_object(&p, 1, len, V_ASN1_SEQUENCE, 0);
    i2d_ASN1_INTEGER(&rbs, &p);
    i2d_ASN1_INTEGER(&sbs, &p);
    *siglen = (p - sig);
    ret = 1;
    goto end;
err:
    DSAerr(105, reason);
end:
    BN_CTX_free(&ctx);
    if (kinv != NULL) {
        BN_clear_free(kinv);
    }
    if (r != NULL) {
        BN_clear_free(r);
    }
    BN_clear_free(&m);
    BN_clear_free(&xr);
    BN_clear_free(&s);
    return (ret);
}
