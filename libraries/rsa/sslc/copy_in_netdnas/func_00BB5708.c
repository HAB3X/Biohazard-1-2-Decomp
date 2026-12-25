// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB5708.c */
/* netdnas: frees an HMAC context and its digest contexts.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - keyed fingerprint (HMAC): a fingerprint mixed with a secret key, so only key holders can make it.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Address names (func_...) of the functions this file calls, as the shared headers spell them; each line ties one
   to this copy's address, and its comment gives the library's likely name. */
#define func_001C48E8 memset
#define func_00BB48D0 func_006E4D98 /* EVP_MD_CTX_free */
#define func_00BC0A88 func_006F0A40 /* R_free */

#include "http/hmac_state.h"

/* Likely library name: HMAC_free. The secure web program has the same code under that name; this copy keeps its address
   as its name, because that name is already taken. */
/* Frees a keyed-fingerprint (HMAC) record: frees its three fingerprint working records (the running one, the inner and
   the outer), wipes the record to zeros so no key is left in memory, then frees it.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5708.c func_00BB5708
void func_006E56F8(HmacContext *ctx) {
    if (ctx->working) {
        func_006E4D98(ctx->working);
    }
    if (ctx->inner) {
        func_006E4D98(ctx->inner);
    }
    if (ctx->outer) {
        func_006E4D98(ctx->outer);
    }
    memset(ctx, 0, sizeof(*ctx));
    func_006F0A40(ctx);
}
