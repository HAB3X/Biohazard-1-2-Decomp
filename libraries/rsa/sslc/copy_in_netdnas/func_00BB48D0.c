// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB48D0.c */
/* netdnas: clears and frees a digest context.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Address names (func_...) of the functions this file calls, as the shared headers spell them; each line ties one
   to this copy's address, and its comment gives the library's likely name. */
#define func_001C48E8 memset
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* Likely library name: EVP_MD_CTX_free. The secure web program has the same code under that name; this copy keeps its
   address as its name, because that name is already taken. */
/* Frees a fingerprint working record: first wipes its running sum to zeros (so no secret is left in memory) and frees
   it, then frees the record itself.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB48D0.c func_00BB48D0
void func_006E4D98(RcomEvpDigest *ctx) {
    if (ctx->state) {
        memset(ctx->state, 0, ctx->stateSize);
        func_006F0A40(ctx->state);
    }
    func_006F0A40(ctx);
}
