// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD378.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD378.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   reference count: how many parts of the program still use a record; it is freed when that reaches 0; error report
   a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the fault,
   and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a connection's certificates, as far as this reaches them */
typedef struct {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *key; /* starts at the first of the key slots, at 0x40 */
    /* 0x08 */ char unk_08[0x64];
    /* 0x6C */ s32 references;
} SslcCert;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
M2C_UNK memset_call(void *, M2C_UNK, M2C_UNK) __asm__("memset");

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

void *R_malloc(M2C_UNK);

/* Makes an empty record of a side's own certificates and keys. Out: the record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by SSL_use_certificate, SSL_use_PrivateKey and 2 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD378.c func_00BCD378
void *ssl_cert_new(void) {
    void *cert;

    /* The record is 0x70 (112) bytes, cleared. */
    cert = R_malloc(0x70);
    if (cert == NULL) {
        /* Error report 20/163/33 (SSL): out of memory. */
        ERR_put_error(0x14, 0xA3, 0x21, 0, 0);
        return NULL;
    }
    memset_call(cert, 0, 0x70);
    /* The current key place starts at the first of the key places (byte 0x40), and the record has one user. */
    ((SslcCert *)cert)->key = (void *)(cert + 0x40);
    ((SslcCert *)cert)->references = 1;
    return cert;
}
