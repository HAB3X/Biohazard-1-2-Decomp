// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BE02C8.c */
/* netdnas: DER-encodes the to-be-signed part of an X.509 certificate; with pp null only the length is computed. SSL-C
   2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE02C8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - string record: a record holding a run of bytes, its length and its kind.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - serial number: the number the issuer gives each certificate it signs.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006CFCE0 func_006BF418
#define func_006CD698 func_006BCDD0
#define func_006CE6F8 func_006BDE30
#define func_006CFB38 func_006BF270
#define func_006D03D8 func_006BFB10
#define func_006D0AD8 func_006C0210
#define func_0070EE08 func_006FE540
#define func_00711010 func_00700748
#define func_00711A28 func_00701160
#define D_00710BD0 func_00700308
#endif

#include "ssl/netdnas_sslc.h"

typedef struct x509_cinf_st {
    ASN1_STRING *version;      /* 0x00 */
    ASN1_STRING *serialNumber; /* 0x04 */
    X509_ALGOR *signature;     /* 0x08 */
    X509_NAME *issuer;         /* 0x0C */
    X509_VAL *validity;        /* 0x10 */
    X509_NAME *subject;        /* 0x14 */
    X509_PUBKEY *key;          /* 0x18 */
    ASN1_STRING *issuerUID;    /* 0x1C */
    ASN1_STRING *subjectUID;   /* 0x20 */
    STACK *extensions;         /* 0x24 */
} X509_CINF;

extern int func_006CD698(ASN1_STRING *a, unsigned char **pp);  /* likely i2d_ASN1_BIT_STRING */
extern int func_00711010(X509_PUBKEY *a, unsigned char **pp);  /* likely i2d_X509_PUBKEY */
extern int func_00711A28(X509_VAL *a, unsigned char **pp);     /* likely i2d_X509_VAL */

/* Writes the main body of a certificate as a packed item: its version, serial number, signing method, issuer's name,
   dates it is good between, owner's name, public key, the two optional identity numbers and its extra fields. The
   version and the extra fields go inside extra numbered wrappers (kinds [0] and [3]), as the certificate rules ask.
   With no output given it only works out the length. Out: the length in bytes.
   Likely library name: i2d_X509_CINF (SSLeay's x_cinf.c function packs the same parts in this order).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE02C8.c func_00BE02C8
int func_0070F180(X509_CINF *a, unsigned char **pp) {
    int v1 = 0;
    int v2 = 0;
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == 0) {
        return 0;
    }
    if (a->version != 0) {
        v1 = func_006CE6F8(a->version, NULL);
        ret += func_006CFCE0(1, v1, 0);
    }
    ret += func_006CE6F8(a->serialNumber, NULL);
    ret += func_0070EE08(a->signature, NULL);
    ret += func_006D03D8(a->issuer, NULL);
    ret += func_00711A28(a->validity, NULL);
    ret += func_006D03D8(a->subject, NULL);
    ret += func_00711010(a->key, NULL);
    if (a->issuerUID != 0) {
        ret += func_006CD698(a->issuerUID, NULL);
    }
    if (a->subjectUID != 0) {
        ret += func_006CD698(a->subjectUID, NULL);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        v2 = func_006D0AD8(a->extensions, NULL, D_00710BD0, 16, 0x00);
        ret += func_006CFCE0(1, v2, 3);
    }
    r = func_006CFCE0(1, ret, 16);
    if (pp == 0) {
        return r;
    }
    p = *pp;
    func_006CFB38(&p, 1, ret, 16, 0x00);
    if (a->version != 0) {
        func_006CFB38(&p, 1, v1, 0, 0x80);
        func_006CE6F8(a->version, &p);
    }
    func_006CE6F8(a->serialNumber, &p);
    func_0070EE08(a->signature, &p);
    func_006D03D8(a->issuer, &p);
    func_00711A28(a->validity, &p);
    func_006D03D8(a->subject, &p);
    func_00711010(a->key, &p);
    if (a->issuerUID != 0) {
        unsigned char *q = p;
        func_006CD698(a->issuerUID, &p);
        *q = (0x80 | 1) | ((*q) & 0x20);
    }
    if (a->subjectUID != 0) {
        unsigned char *q = p;
        func_006CD698(a->subjectUID, &p);
        *q = (0x80 | 2) | ((*q) & 0x20);
    }
    if ((a->extensions != 0) && (a->extensions->num != 0)) {
        func_006CFB38(&p, 1, v2, 3, 0x80);
        func_006D0AD8(a->extensions, &p, D_00710BD0, 16, 0x00);
    }
    *pp = p;
    return r;
}
