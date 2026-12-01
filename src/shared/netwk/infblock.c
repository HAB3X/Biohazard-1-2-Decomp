/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/infblock.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */

#include "mh2/common.h"
#define ZLIB_INTERNAL
#include "mh2/zlib.h"


/* inflate_blocks_reset: frees what the current block holds and starts
 * over at TYPE; *c gets the check value so far. */
// src: MH2 0x00753B50
void inflate_blocks_reset(inflate_blocks_statef *s, z_streamp z, uLongf *c) {
    if (c != Z_NULL)
        *c = s->check;
    if (s->mode == BTREE || s->mode == DTREE)
        ZFREE(z, s->sub.trees.blens);
    if (s->mode == CODES)
        inflate_codes_free(s->sub.decode.codes, z);
    s->mode = TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    if (s->checkfn != Z_NULL)
        z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)Z_NULL, 0);
}
