// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD6E38.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   rsa_sign_cb: SSLeay's RSA_sign: wraps the digest and its algorithm in a DER DigestInfo and signs it with the
   private key.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD6E38.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; callback: a
   function handed over to be run later, when something happens; digest: a fingerprint, a short number worked out from
   data (MD2, MD5 and SHA-1 are three ways); RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a
   public and a secret key, DH lets two sides agree a shared key over an open line; object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field; error report a/b/c: a note kept in a list
   for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more
   is one passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

extern void *memset(void *, int, size_t);

typedef struct rsa_st RSA;

extern int RSA_size(RSA *);

extern int RSA_private_encrypt(int flen, unsigned char *from, unsigned char *to, RSA *rsa, int padding);

typedef struct asn1_object_st {
    unsigned char reserved_00[12];
    int length;
    unsigned char reserved_10[8];
} ASN1_OBJECT;

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;

typedef struct asn1_type_st {
    int type;
    union {
        char *ptr;
        ASN1_STRING *asn1_string;
        ASN1_OBJECT *object;
        ASN1_STRING *integer;
        ASN1_STRING *bit_string;
        ASN1_STRING *octet_string;
        ASN1_STRING *printablestring;
        ASN1_STRING *t61string;
        ASN1_STRING *ia5string;
        ASN1_STRING *generalstring;
        ASN1_STRING *bmpstring;
        ASN1_STRING *universalstring;
        ASN1_STRING *utctime;
        ASN1_STRING *generalizedtime;
        ASN1_STRING *set;
        ASN1_STRING *sequence;
    } value;
} ASN1_TYPE;

extern ASN1_OBJECT *OBJ_nid2obj(int n);

typedef struct X509_algor_st {
    ASN1_OBJECT *algorithm;
    ASN1_TYPE *parameter;
} X509_ALGOR;

typedef struct X509_sig_st {
    X509_ALGOR *algor;
    ASN1_STRING *digest;
} X509_SIG;

extern int i2d_X509_SIG(X509_SIG *a, unsigned char **pp);

/* Signs a fingerprint with an RSA private key in the standard way: packs the fingerprint together with the name of
   its method, then signs that. Out: 1, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BC65C0.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD6E38.c func_00BD6E38
int rsa_sign_cb(int type, unsigned char *m, unsigned int m_len, unsigned char *sigret, unsigned int *siglen, RSA *rsa) {
    X509_SIG sig;
    ASN1_TYPE parameter;
    int i;
    int j;
    int ret = 1;
    unsigned char *p;
    unsigned char *s;
    X509_ALGOR algor;
    ASN1_STRING digest;
    /* Name the fingerprint method by its object number; a number with no name, or a name with no packed form, cannot be
       signed. */
    sig.algor = &algor;
    sig.algor->algorithm = OBJ_nid2obj(type);
    if (sig.algor->algorithm == ((void *)0)) {
        /* Error report 4/126/120 (RSA keys, filed under rsa_sign): the fingerprint method is not known. */
        ERR_put_error(4, 126, 120, (void *)0, 0);
        return 0;
    }
    if (sig.algor->algorithm->length == 0) {
        /* Error report 4/126/119 (RSA keys, filed under rsa_sign): the fingerprint method has no known name to pack. */
        ERR_put_error(4, 126, 119, (void *)0, 0);
        return 0;
    }
    /* Build the standard signature record: the method's name with an empty setting (packed kind 5, nothing) and the
       fingerprint. Work out its packed length; it must fit in the key. */
    parameter.type = 5;
    parameter.value.ptr = (void *)0;
    sig.algor->parameter = &parameter;
    sig.digest = &digest;
    sig.digest->data = m;
    sig.digest->length = m_len;
    i = i2d_X509_SIG(&sig, (void *)0);
    j = RSA_size(rsa);
    if ((i - 1) > j) {
        /* Error report 4/126/111 (RSA keys, filed under rsa_sign): the fingerprint is too long for the key. */
        ERR_put_error(4, 126, 111, (void *)0, 0);
        return 0;
    }
    /* Pack it into a work space and sign it with the private key (padding kind 1, the standard one); on success give
       the length. */
    s = (unsigned char *)R_malloc(((unsigned int)j) + 1);
    if (s == ((void *)0)) {
        /* Error report 4/126/33 (RSA keys, filed under rsa_sign): out of memory. */
        ERR_put_error(4, 126, 1 | 32, (void *)0, 0);
        return 0;
    }
    p = s;
    i2d_X509_SIG(&sig, &p);
    i = RSA_private_encrypt(i, s, sigret, rsa, 1);
    if (i <= 0) {
        ret = 0;
    } else {
        *siglen = i;
    }
    /* Wipe the work space before freeing it. */
    memset(s, 0, ((unsigned int)j) + 1);
    R_free((char *)s);
    return ret;
}
