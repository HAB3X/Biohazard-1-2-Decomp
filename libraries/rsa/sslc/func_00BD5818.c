// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD5818.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   rsa_verify_ASN1_OCTET_STRING_cb: checks a signature over a DER OCTET STRING with the public key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD5818.c.
   Words: DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it;
   callback: a function handed over to be run later, when something happens; RSA, DSA, DH: key-pair methods; RSA and DSA
   sign and lock data with a public and a secret key, DH lets two sides agree a shared key over an open line; error
   report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the
   fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_public_decrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern void ASN1_STRING_free(ASN1_STRING *a);

extern ASN1_STRING *d2i_ASN1_OCTET_STRING(ASN1_STRING **a, unsigned char **pp, long length);

/* Checks an RSA signature made over a plain byte string: undoes it with the public key, unpacks the byte string and
   compares it with the fingerprint. Out: 1 when it fits, 0 when not.
   @bug: when the allocation fails the error path wipes and frees the null buffer. SSLeay does the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BC65C0.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD5818.c func_00BD5818
int rsa_verify_ASN1_OCTET_STRING_cb(int dtype, unsigned char *m, unsigned int m_len, unsigned char *sigbuf,
                                    unsigned int siglen, RSA *rsa) {
    int i;
    int ret = 0;
    unsigned char *p;
    unsigned char *s;
    ASN1_STRING *sig = (void *)0;
    /* A signature is always exactly as long as the key. */
    if (siglen != ((unsigned int)RSA_size(rsa))) {
        /* Error report 4/129/117 (RSA keys, filed under rsa_verify_asn1_octet_string): the signature has the wrong
           length. */
        ERR_put_error(4, 129, 117, (void *)0, 0);
        return 0;
    }
    s = (unsigned char *)R_malloc((unsigned int)siglen);
    if (s == ((void *)0)) {
        /* Error report 4/129/33 (RSA keys, filed under rsa_verify_asn1_octet_string): out of memory. */
        ERR_put_error(4, 129, 1 | 32, (void *)0, 0);
        goto err;
    }
    /* Undo the signature with the public key (padding kind 1), then unpack the byte string inside. */
    i = RSA_public_decrypt((int)siglen, sigbuf, s, rsa, 1);
    if (i <= 0) {
        goto err;
    }
    p = s;
    sig = d2i_ASN1_OCTET_STRING((void *)0, &p, (long)i);
    if (sig == ((void *)0)) {
        goto err;
    }
    /* It fits when the byte string is the fingerprint, byte for byte. */
    if ((((unsigned int)sig->length) != m_len) || (memcmp_call(m, sig->data, m_len) != 0)) {
        /* Error report 4/129/103 (RSA keys, filed under rsa_verify_asn1_octet_string): the signature does not check
           out. */
        ERR_put_error(4, 129, 103, (void *)0, 0);
    } else {
        ret = 1;
    }
/* Free the unpacked string; wipe and free the work space (a null work space is wiped too: the same fault as
   rsa_verify_cb's bug). */
err:
    if (sig != ((void *)0)) {
        ASN1_STRING_free((ASN1_STRING *)sig);
    }

    memset(s, 0, (unsigned int)siglen);
    R_free((char *)s);
    return ret;
}
