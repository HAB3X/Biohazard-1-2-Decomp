// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD56E8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   rsa_sign_ASN1_OCTET_STRING_cb: signs data wrapped as a DER OCTET STRING with the private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD56E8.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it;
   callback: a function handed over to be run later, when something happens; RSA, DSA, DH: key-pair methods; RSA and DSA
   sign and lock data with a public and a secret key, DH lets two sides agree a shared key over an open line; error
   report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the
   fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

extern int i2d_ASN1_OCTET_STRING(ASN1_STRING *a, unsigned char **pp);

/* Signs a fingerprint with an RSA private key, packed as a plain byte string. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BC65C0.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD56E8.c func_00BD56E8
int rsa_sign_ASN1_OCTET_STRING_cb(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret,
                                  unsigned int *siglen, RSA *rsa) {
    ASN1_STRING sig;
    int i;
    int j;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    /* Pack the fingerprint as a byte string (packed kind 4) and work out its length; it must fit in the key (RSA_size
       bytes). */
    sig.type = 4;
    sig.length = m_len;
    sig.data = m;
    i = i2d_ASN1_OCTET_STRING(&sig, 0);
    j = RSA_size(rsa);
    if ((i - 1) > j) {
        /* Error report 4/128/111 (RSA keys, filed under rsa_sign_asn1_octet_string): the fingerprint is too long for
           the key. */
        ERR_put_error(4, 128, 111, 0, 0);
        return 0;
    }
    /* Pack it into a work space, sign it with the private key (padding kind 1, the standard one), and give the length
       on success. */
    s = (unsigned char *)R_malloc(((unsigned int)j) + 1);
    if (s == 0) {
        /* Error report 4/128/33 (RSA keys, filed under rsa_sign_asn1_octet_string): out of memory. */
        ERR_put_error(4, 128, 1 | 32, 0, 0);
        return 0;
    }
    p = s;
    i2d_ASN1_OCTET_STRING(&sig, &p);
    i = RSA_private_encrypt(i, s, sigret, rsa, 1);
    if (i > 0) {
        *siglen = i;
        ret = 1;
    }
    /* Wipe the work space before freeing it. */
    memset(s, 0, ((unsigned int)j) + 1);
    R_free((char *)s);
    return ret;
}
