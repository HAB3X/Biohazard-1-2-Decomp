/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > zlib > infblock.c */
/* NETWK.BIN: zlib 1.1.4's inflate_blocks_reset, which starts the decoding of a block over.
 *
 * zlib 1.1.4, infblock.c. Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see the zlib
 * licence in zlib.h (https://zlib.net/zlib_license.html). Altered: ANSI parameter lists and the types of
 * include/capcom/zlib.h. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/infblock.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define ZLIB_INTERNAL
#include "capcom/zlib.h"

/* Puts the unpacker's block reader back to the start, ready for a new stream of zlib-compressed data. (zlib is a
   common way of squeezing data smaller.) In: `s`, the reader; `z`, the stream; `c`, where to put the checksum of the
   data unpacked so far (0 to skip).
   Name: from Monster Hunter 2's decomp (zlib's own name). The network program (NETWK.BIN) runs it each time the game
   starts or restarts unpacking a PNG picture of an online lobby web page (inflateReset, png_and_bmp.c).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00753B50
void inflate_blocks_reset(inflate_blocks_statef *s, z_streamp z, uLongf *c) {
    if (c != Z_NULL)
        *c = s->check;
    /* Free whatever the block being read had built: the table of code lengths, or the code reader. */
    if (s->mode == BTREE || s->mode == DTREE)
        ZFREE(z, s->sub.trees.blens);
    if (s->mode == CODES)
        inflate_codes_free(s->sub.decode.codes, z);
    /* Back to "expect a block header", with no bits in hand and an empty output window. */
    s->mode = TYPE;
    s->bitk = 0;
    s->bitb = 0;
    s->read = s->write = s->window;
    /* Start the checksum afresh. */
    if (s->checkfn != Z_NULL)
        z->adler = s->check = (*s->checkfn)(0L, (const Bytef *)Z_NULL, 0);
}
