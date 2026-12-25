// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC268.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC268.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "http/ssl_lifetime.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK EVP_MD_CTX_free(s32);

M2C_UNK R_free(s32 *);

/* Frees a connection's SSL 3 state: its read and write areas, temporary keys, fingerprints and the state record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by tlsv1_base_method.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC268.c func_00BCC268
void ssl3_free(SSL *ssl) {
    s32 *bufferC8;
    s32 *buffer94;
    s32 *bufferAC;
    s32 digest1;
    s32 digest2;

    /* Free the two fingerprint records of the exchange (finish_dgst1 and finish_dgst2). */
    digest1 = ((SslcConn *)ssl)->s3->finish_dgst1;
    if (digest1 != 0) {
        EVP_MD_CTX_free(digest1);
    }
    digest2 = ((SslcConn *)ssl)->s3->finish_dgst2;
    if (digest2 != 0) {
        EVP_MD_CTX_free(digest2);
    }
    /* Free three memory blocks of the state: at byte 0x94 the read area and at 0xAC the write area (each block's
       pointer sits 16 bytes into SSLeay's 24-byte buffer records rbuf and wbuf, which start at 0x84 and 0x9C), and at
       0xC8 the space for unpacked incoming records (rrec.comp in SSLeay's layout). */
    buffer94 = ((SslcConn *)ssl)->s3->unk_94;
    if (buffer94 != NULL) {
        R_free(buffer94);
    }
    bufferAC = ((SslcConn *)ssl)->s3->unk_AC;
    if (bufferAC != NULL) {
        R_free(bufferAC);
    }
    bufferC8 = ((SslcConn *)ssl)->s3->unk_C8;
    if (bufferC8 != NULL) {
        R_free(bufferC8);
    }
    /* Free the temporary keys, then wipe the whole 0x198-byte (408-byte) state and free it. */
    ssl3_tmp_free(ssl);
    memset_call((s32 *)((SslcConn *)ssl)->s3, 0, 0x198);
    R_free((s32 *)((SslcConn *)ssl)->s3);
    ((SslcConn *)ssl)->s3 = NULL;
}
