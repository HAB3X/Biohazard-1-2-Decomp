// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCE3E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_SESSION_hash: hashes a session by the first four bytes of its identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE3E0.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_records.h"

/* Works out the look-up number of a session from the first four bytes of its identity.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   ssl_lib_ctx_ctx_new.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCE3E0.c func_00BCE3E0
unsigned long SSL_SESSION_hash(SSL_SESSION *a) {
    unsigned long l;
    l = ((((unsigned long)((unsigned int)a->session_id[0])) | (((unsigned int)a->session_id[1]) << 8L)) |
         (((unsigned long)a->session_id[2]) << 16L)) |
        (((unsigned long)a->session_id[3]) << 24L);
    return l;
}
