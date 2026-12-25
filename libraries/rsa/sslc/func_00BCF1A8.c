// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCF1A8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF1A8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void BIO_free(s32);

s32 BIO_pop(s32);

/* Takes the holding channel away from a connection's write channel and frees it.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCF1A8.c func_00BCF1A8
void ssl_free_wbio_buffer(void *ssl) {
    s32 bbio;
    s32 next;

    bbio = ((SslcConn *)ssl)->bbio;
    if (bbio != 0) {
        if (bbio == ((SslcConn *)ssl)->wbio) {
            next = BIO_pop(bbio);
            if (next != 0) {
                ((SslcConn *)ssl)->wbio = next;
            }
        }
        BIO_free(((SslcConn *)ssl)->bbio);
        ((SslcConn *)ssl)->bbio = 0;
    }
}
