// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCA140.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA140.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

/* match: the calls go through labels so that gcc cannot use its built-in functions */
s32 memset_call(s32 *, s32, s32) __asm__("memset");

extern s32 memset_call(s32 *, s32, s32);

M2C_UNK R_free(s32 *);

/* Frees a connection's SSL 2 state: its read and write areas and the state record.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_extra_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCA140.c func_00BCA140
void ssl2_free(void *ssl) {
    s32 *buffer30;
    s32 *buffer34;
    s32 *state;

    /* Free the SSL 2 state's read area (at byte 0x30, SSLeay's rbuf) and write area (0x34, wbuf). */
    state = (s32 *)((SslcConn *)ssl)->s2;
    buffer30 = ((SslcSsl2State *)state)->unk_30;
    if (buffer30 != NULL) {
        R_free(buffer30);
    }
    buffer34 = ((SslcSsl2State *)state)->unk_34;
    if (buffer34 != NULL) {
        R_free(buffer34);
    }
    /* Wipe the whole 0x130-byte (304-byte) state, free it and clear the connection's pointer to it. */
    memset_call(state, 0, 0x130);
    R_free(state);
    ((SslcConn *)ssl)->s2 = NULL;
}
