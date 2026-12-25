// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > ssl > ssl_evp.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_evp.c). SSL_EVP_PKEY_* and SSL_X509_certificate_type*: SSL-C
   wrappers of the EVP_PKEY_* functions.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/ssl/ssl_locl_2.h"
#define SSL_EVP_GATED_TYPE 116

/* Gives a key's strength in bits; 0 for a DSA key when DSA is switched off.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_bits
int SSL_EVP_PKEY_bits(EVP_PKEY *pkey) {
    if (pkey->type == SSL_EVP_GATED_TYPE) {
        if (SSL_feature_test(2) == 0) {
            goto zero;
        }
    }
    return EVP_PKEY_bits(pkey);
zero:
    return 0;
}

/* Says whether a DSA key lacks shared numbers, when DSA is switched on. Out: 1 when some are missing; otherwise 0.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   ssl3_get_server_certificate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_missing_parameters
int SSL_EVP_PKEY_missing_parameters(EVP_PKEY *pkey) {
    if (SSL_feature_test(2) != 0) {
        return EVP_PKEY_missing_parameters(pkey);
    }
    return 0;
}

/* Gives the basic kind of key a key record holds.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   SSL_X509_certificate_type_ex.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_EVP_PKEY_key_type
int SSL_EVP_PKEY_key_type(int type) {
    return EVP_PKEY_key_type((EVP_PKEY *)type);
}

/* Works out what a certificate's key can be used for, as a set of marks: the kind of key (RSA, DSA, Diffie-Hellman),
   signing or scrambling, the kind of key it was signed with, and export strength. Out: the marks; 0 for no key.
   Numbers: key kinds 6 RSA, 116 DSA, 28 Diffie-Hellman (the object numbers NID_rsaEncryption, NID_dsa,
   NID_dhKeyAgreement); marks 0x01 RSA key, 0x02 DSA key, 0x04 Diffie-Hellman key, 0x10 can sign, 0x20 can
   scramble, 0x40 can agree keys, 0x100 signed with RSA, 0x200 signed with DSA (signature kind 512 is SSL-C's own),
   0x1000 export strength (EVP_PK_ and EVP_PKT_ in evp.h).
   @bug: the export test compares the key's size in bytes (from SSL_EVP_PKEY_size) with 512, a limit meant in bits,
   so keys up to 4,096 bits are marked export strength. SSLeay, the older library SSL-C grew from, does the same.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   SSL_X509_certificate_type and ssl3_check_cert_and_algorithm.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_X509_certificate_type_ex
int SSL_X509_certificate_type_ex(sig_type, pkey)
int sig_type;
EVP_PKEY *pkey;
{
    int ret;

    ret = 0;
    if (pkey == NULL) {
        return (0);
    }

    switch (SSL_EVP_PKEY_key_type((int)pkey)) {
    case 6:
        ret = 0x11;
        ret |= 0x20;
        break;
    case 116:
        ret = 0x12;
        break;
    case 28:
        ret = 0x44;
        break;
    default:
        break;
    }

    switch (sig_type) {
    case 6:
        ret |= 0x100;
        break;
    case 512:
        ret |= 0x200;
        break;
    default:
        break;
    }

    if (SSL_EVP_PKEY_size(pkey) < 513) {
        ret |= 0x1000;
    }

    return (ret);
}

/* Works out what a certificate's key can be used for, taking the key from the certificate when none is given. Out:
   the marks; 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link and the DNAS check (Sony's online disc check), but
   nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/ssl/ssl_evp.c SSL_X509_certificate_type
int SSL_X509_certificate_type(x, pkey)
X509 *x;
EVP_PKEY *pkey;
{
    EVP_PKEY *pk;

    if (x == NULL) {
        return (0);
    }
    if (pkey == NULL) {
        pk = SSLCERT_get_pubkey(x);
    } else {
        pk = pkey;
    }
    if (pk == NULL) {
        return (0);
    }
    return (SSL_X509_certificate_type_ex(SSLCERT_get_signature_type(x), pk));
}
