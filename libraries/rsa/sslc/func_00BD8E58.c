// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8E58.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8E58.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/session.h"

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

s32 ssl_ctx_remove_session_nolock(s32, void *);

extern char D_0071F558[];

/* Takes a session out of the store of saved sessions, with the library's lock held, and lets go of it. Out: 1 when
   it was there.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8E58.c func_00BD8E58
s32 SSL_CTX_remove_session(s32 ctx, void *session) {
    s32 removed;

    if ((session != NULL) && (((SslcSession *)session)->session_id_length != 0)) {
        R_lock_ctrl(9, 0xC, ((void *)D_0071F558), 0x14B);
        removed = ssl_ctx_remove_session_nolock(ctx, session);
        R_lock_ctrl(0xA, 0xC, ((void *)D_0071F558), 0x14D);
    } else {
        removed = 0;
    }
    return removed;
}
