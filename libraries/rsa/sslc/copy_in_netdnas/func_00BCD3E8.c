// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BCD3E8.c */
/* netdnas: drops one reference to an SSL certificate holder and frees its temporary keys, its five certificate and key
   pairs and its chain when none is left. The source path is ./ssl/ssl_cert.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD3E8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - public key, private key: the two halves of a key pair: anyone can scramble or check with the public one; only the
     private one's holder can unscramble or sign.
   - lock: a mark that stops two jobs changing the same record at once.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_006DC358 func_006CBA90
#define func_006DD330 func_006CCA68
#define func_006F0730 func_006DFE68
#define func_00709C28 func_006F9360
#define D_00777DA8 f2_D_0074E0A8
#endif

#include "ssl/netdnas_sslc.h"

typedef struct cert_pkey_st {
    X509 *x509;           /* 0x00 */
    EVP_PKEY *privatekey; /* 0x04 */
} CERT_PKEY;              /* 0x08 */

typedef struct Cert {
    unsigned char unk00[0x20]; /* 0x00 */
    SslcRsa *rsa_tmp;          /* 0x20 */
    SslcRsa *rsa_tmp2;         /* 0x24 */
    SslcRsa *rsa_tmp3;         /* 0x28 */
    SslcDh *dh_tmp;            /* 0x2C */
    SslcDh *dh_tmp2;           /* 0x30 */
    unsigned char unk34[0xC];  /* 0x34 */
    CERT_PKEY pkeys[5];        /* 0x40 */
    STACK *cert_chain;         /* 0x68 */
    int references;            /* 0x6C */
} CERT;

/* reaches the library's installed key routine and reports "not implemented" when there is none, as D_006DC358 does */
extern void func_006DD330(EVP_PKEY *pkey);   /* likely EVP_PKEY_free */
extern char D_00777DA8[];                    /* "./ssl/../ssl/ssl_cert.c" */

/* Lets go of a certificate record (the certificates and keys one side of a connection shows). The record counts its
   users: this takes one away, holding the certificate records' lock. When no user is left it frees the three spare
   RSA keys, the two spare Diffie-Hellman keys, the five certificate and private-key pairs, the chain of certificates
   that vouch for them (each through the certificate release, D_006DC358), and the record.
   Likely library name: ssl_cert_free (the library's published source in open-bn frees the same parts in this order).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD3E8.c func_00BCD3E8
void func_006FD3A0(CERT *c) {
    int i;
    i = func_006F0730(&c->references, -1, 13, D_00777DA8, 79);
    if (i > 0) {
        return;
    }
    if (c->rsa_tmp) {
        func_006F66E8(c->rsa_tmp);
    }
    if (c->rsa_tmp2) {
        func_006F66E8(c->rsa_tmp2);
    }
    if (c->rsa_tmp3) {
        func_006F66E8(c->rsa_tmp3);
    }
    if (c->dh_tmp) {
        func_006E1EF0(c->dh_tmp);
    }
    if (c->dh_tmp2) {
        func_006E1EF0(c->dh_tmp2);
    }
    for (i = 0; i < 5; i++) {
        if (c->pkeys[i].x509 != NULL) {
            D_006DC358(c->pkeys[i].x509);
        }
        if (c->pkeys[i].privatekey != NULL) {
            func_006DD330(c->pkeys[i].privatekey);
        }
    }

    if (c->cert_chain != NULL) {
        func_00709C28(c->cert_chain, D_006DC358);
    }
    func_006F0A40(c);
}
