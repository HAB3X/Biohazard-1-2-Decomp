// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC080.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC080.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

s32 EVP_DigestInit(s32, s32);

/* Starts the two running fingerprints (MD5 and SHA-1) of the opening exchange. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC080.c func_00BCC080
s32 ssl3_init_finished_mac(void *ssl) {
    if (EVP_DigestInit(((SslcConn *)ssl)->s3->finish_dgst1, ((SslcConn *)ssl)->ctx->md5) == 0) {
        return 0;
    }
    return EVP_DigestInit(((SslcConn *)ssl)->s3->finish_dgst2, ((SslcConn *)ssl)->ctx->sha1) != 0;
}
