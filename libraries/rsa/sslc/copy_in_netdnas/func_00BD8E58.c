// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BD8E58.c */
/* netdnas: removes a session from the context's cache under the context lock; sessions with no identifier are left
   alone. The source path is ./ssl/ssl_sess.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8E58.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - lock: a mark that stops two jobs changing the same record at once.
   - session: one secure connection's agreed keys, kept so a later connection can reuse them.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_00708B00 func_006F8238
#define func_006F0700 func_006DFE38
#define D_007793C8 f2_D_0074F6C8
#endif

#include "ssl/netdnas_sslc.h"

/* only the member this file reads */
struct ssl_session_st {
    unsigned char unk00[0x44]; /* 0x00 */
    s32 unk44;                 /* 0x44: likely session_id_length, as in SSLeay's SSL_SESSION */
};

extern char D_007793C8[]; /* "./ssl/../ssl/ssl_sess.c" */

/* Takes a session out of the store of saved sessions, holding the settings records' lock while it does. Only a session
   with an identity (its identity length, unk44, is not 0) is looked for. Out: 1 when it was there and was taken out.
   Likely library name: SSL_CTX_remove_session (the library's published source in open-bn wraps the same removal,
   func_00708B00, in the lock; the add function, func_00708928, calls the removal directly because it already holds
   the lock).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8E58.c func_00BD8E58
s32 func_00708A70(struct ssl_ctx_st *ctx, struct ssl_session_st *session) {
    s32 removed;

    if ((session != NULL) && (session->unk44 != 0)) {
        func_006F0700(9, 0xC, D_007793C8, 0x14B);
        removed = func_00708B00(ctx, session);
        func_006F0700(0xA, 0xC, D_007793C8, 0x14D);
    } else {
        removed = 0;
    }
    return removed;
}
