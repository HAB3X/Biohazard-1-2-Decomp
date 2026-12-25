// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD3050.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_send_client_certificate: answers a certificate request: asks the application callback if no certificate is
   set, then sends the chain, or an empty one (SSL 3.0 sends an alert).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD3050.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; SSL, TLS, handshake: the agreed way two
   computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL 3 and
   TLS 1 are its versions; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the
   library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus
   that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct x509_st X509;

typedef struct evp_pkey_st EVP_PKEY;

typedef struct {
    X509 *x509;
    EVP_PKEY *privatekey;
} CertKey;

typedef struct {
    int pad;
    CertKey *key;
} CERT;

typedef struct {
    unsigned char reserved00[0xdc];
    int (*client_cert_cb)(void *, X509 **, EVP_PKEY **);
} SSL_CTX;

typedef struct {
    unsigned char reserved00[0x16c];
    int cert_req;
} SSL3_STATE;

typedef struct {
    int version;
    unsigned char reserved04[0x14];
    int rwstate;
    unsigned char reserved1c[20];
    int state;
    unsigned char reserved34[8];
    void *init_buf;
    int init_num, init_off;
    unsigned char reserved48[12];
    SSL3_STATE *s3;
    unsigned char reserved58[0x2c];
    CERT *cert;
    unsigned char reserved88[0x54];
    SSL_CTX *ctx;
} SSL;

extern int SSL_use_certificate(SSL *, X509 *);

extern int SSL_use_PrivateKey(SSL *, EVP_PKEY *);

extern void SSLCERT_PKEY_free(EVP_PKEY *);

extern void SSLCERT_free(X509 *);

extern int ssl3_do_write(SSL *, int);

extern void ssl3_send_alert(SSL *, int, int);

extern unsigned long ssl3_output_cert_chain(SSL *, X509 *);

/* SSL 3: answers the server's request for a certificate. It asks the program's own function for one when none is
   set, and sends it; with none to give it sends a warning (SSL 3) or an empty list (TLS).
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD3050.c func_00BD3050
int ssl3_send_client_certificate(SSL *s) {
    X509 *x509 = (void *)0;
    EVP_PKEY *pkey = (void *)0;
    int i;
    unsigned long l;
    /* Step A (state 0x1170): with a certificate and private key already set, go to step C; otherwise step B. */
    if (s->state == (0x170 | 0x1000)) {
        if (((s->cert == ((void *)0)) || (s->cert->key->x509 == ((void *)0))) ||
            (s->cert->key->privatekey == ((void *)0))) {
            s->state = 0x171 | 0x1000;
        } else {
            s->state = 0x172 | 0x1000;
        }
    }
    /* Step B (0x1171): ask the program's certificate callback for a pair. Below 0 is "ask again later" (rwstate 4,
       waiting for a certificate look-up). */
    if (s->state == (0x171 | 0x1000)) {
        i = 0;
        if (s->ctx->client_cert_cb != ((void *)0)) {
            i = s->ctx->client_cert_cb(s, &x509, &pkey);
        }
        if (i < 0) {
            s->rwstate = 4;
            return -1;
        }
        s->rwstate = 1;
        /* A full pair given: use it. A 1 without both is bad data from the callback. */
        if (((i == 1) && (pkey != ((void *)0))) && (x509 != ((void *)0))) {
            s->state = 0x171 | 0x1000;
            if ((!SSL_use_certificate(s, x509)) || (!SSL_use_PrivateKey(s, pkey))) {
                i = 0;
            }
        } else if (i == 1) {
            i = 0;
            /* Error report 20/152/106 (SSL): the password callback gave bad data. */
            ERR_put_error(20, 152, 106, (void *)0, 0);
        }
        /* Let go of our hold on what the callback gave. */
        if (x509 != ((void *)0)) {
            SSLCERT_free(x509);
        }
        if (pkey != ((void *)0)) {
            SSLCERT_PKEY_free(pkey);
        }
        /* No certificate: SSL 3 (version 0x0300) sends a warning alert (level 1, 41: no certificate) instead and is
           done; TLS sends an empty certificate list (cert_req 2). */
        if (i == 0) {
            if (s->version == 0x0300) {
                s->s3->cert_req = 0;
                ssl3_send_alert(s, 1, 41);
                return 1;
            } else {
                s->s3->cert_req = 2;
            }
        }
        s->state = 0x172 | 0x1000;
    }
    /* Step C (0x1172): write the certificate chain (empty when none is sent) into the work area. */
    if (s->state == (0x172 | 0x1000)) {
        s->state = 0x173 | 0x1000;
        l = ssl3_output_cert_chain(s, (s->s3->cert_req == 2) ? ((void *)0) : (s->cert->key->x509));
        s->init_num = (int)l;
        s->init_off = 0;
    }
    /* Step D: send it as a handshake record (record type 22). */
    return ssl3_do_write(s, 22);
}
