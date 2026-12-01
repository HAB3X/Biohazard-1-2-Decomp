// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA1B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCA1B0 ssl2_clear

#include "pes6/https/ssl_lifetime.h"
extern void *memset(void *, int, u32);

// src: PES6 src/overlays/https/func_00BCA1B0.c func_00BCA1B0
void func_00BCA1B0(SSL *ssl) {
    SSL2_CTX *state = ssl->s2;
    u8 *readBuffer = state->rbuf, *writeBuffer = state->wbuf;
    memset(state, 0, sizeof(*state));
    state->wbuf = writeBuffer;
    state->rbuf = readBuffer;
    state->clear_text = 1;
    ssl->packet = readBuffer;
    ssl->version = 2;
    ssl->packetLength = 0;
    ssl->s2->wlength = 0;
}
