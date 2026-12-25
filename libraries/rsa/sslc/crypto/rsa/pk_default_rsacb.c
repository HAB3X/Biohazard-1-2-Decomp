// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > pk_default_rsacb.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pk_default_rsacb.c).
   RSA_sign_ASN1_OCTET_STRING and its verify, through the installed callbacks; 0 without one.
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
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#define rsa_asn1_octet_sign_hook D_00718724
#define rsa_asn1_octet_verify_hook D_0071872C
#include <stdio.h>
#include "ssl/crypto/rsa/rsa_2.h"

extern void *rsa_asn1_octet_sign_hook;

extern void *rsa_asn1_octet_verify_hook;

/* Signs a fingerprint with an RSA private key, with the fingerprint packed as a plain byte string (not with the
   method's name, as standard signatures are). The work is done by a function installed at start-up (a watcher
   function); this only passes the call on. Out: its answer, or 0 when none is installed.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_rsacb.c RSA_sign_ASN1_OCTET_STRING
int RSA_sign_ASN1_OCTET_STRING(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                               unsigned int *siglen, RSA *rsa) {
    int ret = 0;

    if (rsa_asn1_octet_sign_hook != 0) {
        ret = (*(int (*)(int, unsigned char *, unsigned int, unsigned char *, unsigned int *,
                         void *))rsa_asn1_octet_sign_hook)(type, m, m_len, sigret, siglen, rsa);
    }
    return ret;
}

/* Checks an RSA signature made over a fingerprint packed as a plain byte string (see the signing function above).
   The work is done by a function installed at start-up; this only passes the call on. Out: its answer, or 0 when none
   is installed.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_rsacb.c RSA_verify_ASN1_OCTET_STRING
int RSA_verify_ASN1_OCTET_STRING(int type, unsigned char *m, unsigned int m_len, unsigned char *sigbuf,
                                 unsigned int siglen, RSA *rsa) {
    int ret = 0;

    if (rsa_asn1_octet_verify_hook != 0) {
        ret = (*(int (*)(int, unsigned char *, unsigned int, unsigned char *, unsigned int,
                         void *))rsa_asn1_octet_verify_hook)(type, m, m_len, sigbuf, siglen, rsa);
    }
    return ret;
}
