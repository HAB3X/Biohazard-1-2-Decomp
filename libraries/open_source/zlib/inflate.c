// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > zlib > inflate.c */
/* NETWK.BIN (the online program): zlib's unpacker ("inflate"), the free library that unpacks zip-style packed data.
   The game uses it to unpack the PNG pictures on the online lobby's web pages (png_and_bmp.c).
   How it works, in short: packed data is a row of bits. Common values get short codes and rare ones long codes
   ("Huffman codes"); a "copy" code says "repeat N bytes from D bytes back". The unpacker keeps the last stretch of
   output (the "window") so it can make those copies. Code tables turn codes back into values. The macros it uses
   (NEEDBITS, DUMPBITS, LOAD, LEAVE ...) come from include/capcom/zlib.h: NEEDBITS(n) waits until n bits of input are
   in hand, DUMPBITS(n) throws n used bits away, LOAD copies the stream's state into locals, LEAVE puts it back and
   returns.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/inflate.c. MH2's names stay in the code and the game's
   symbol lists give the same names; a #define below maps a name to the one the symbol lists use. The rest of MH2's
   file is only declared here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "capcom/common_9.h"
#define ZLIB_INTERNAL
#include "capcom/zlib.h"

#pragma optimization_level 4

/* The order in which a block's 19 "length codes" arrive (zlib's border[]): the codes most often used come first, so
   a block can leave the unused ones off the end. */
uInt D_005FAB70[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15
};
#define border D_005FAB70

/* Makes a block reader for unpacking zlib-compressed data: its record, room for its code tables, and its output
   window. In: `z`, the stream (for its memory functions); `c`, the checksum function (0 for none); `w`, the window's
   size in bytes. Out: the reader, or 0 when memory ran out (anything got is freed). Runs when an unpacking session
   starts (inflateInit2_).
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00753C10
inflate_blocks_statef *inflate_blocks_new(z_streamp z, check_func c, uInt w) {
    inflate_blocks_statef *s;

    if ((s = (inflate_blocks_statef *)ZALLOC(z, 1, sizeof(struct inflate_blocks_state))) == Z_NULL) {
        return s;
    }
    /* Room for the code tables: MANY (1440) table entries, zlib's worst case for one block. */
    if ((s->hufts = (inflate_huft *)ZALLOC(z, sizeof(inflate_huft), MANY)) == Z_NULL)
    {
        ZFREE(z, s);
        return Z_NULL;
    }
    /* The window: the last `w` bytes of output, kept for copies. If memory runs out, free what was got. */
    if ((s->window = (Bytef *)ZALLOC(z, 1, w)) == Z_NULL)
    {
        ZFREE(z, s->hufts);
        ZFREE(z, s);
        return Z_NULL;
    }
    /* Note the window's end and the checksum function, and start at a block header. */
    s->end = s->window + w;
    s->checkfn = c;
    s->mode = TYPE;
    inflate_blocks_reset(s, z, Z_NULL);
    return s;
}

/* Unpacks zlib-compressed data block by block. Each block starts with a 3-bit header saying whether it is the last and
   which of three kinds it is: stored as it is, packed with the standard code tables, or packed with tables of its own
   that come first.
   The work can stop at any point, when input runs out or the output is full, and carry on at the next call; `mode`
   remembers the place.
   In: `s`, the reader; `z`, the stream; `r`, the result so far. Out: 0 to carry on, 1 when the last block is done, a
   negative number on bad data or lack of memory. Called by inflate_blocks_statemachine each time the game asks for
   more unpacked data.
   Step map: TYPE (block header) -> LENS -> STORED for a stored block; TYPE -> CODES for standard tables; TYPE ->
   TABLE -> BTREE -> DTREE -> CODES for a block with its own tables; after the last block, DRY -> DONE.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 src/lobby/inflate.c inflate_blocks
int inflate_blocks(inflate_blocks_statef *s, z_streamp z, int r)
{
    uInt t;   /* a working value */
    uLong b;  /* input bits in hand, not used yet */
    uInt k;   /* how many bits are in hand */
    Bytef *p; /* where the next input byte is */
    uInt n;   /* input bytes left */
    Bytef *q; /* where the next output byte goes in the window */
    uInt m;   /* output room left before the window's end or unread output */

    /* Copy the stream's state into the locals above (the UPDATE macro puts it back). */
    LOAD

    /* Carry on from the step `mode` remembers. */
    while (1) switch (s->mode)
    {
    /* TYPE. Read the block's header and branch on its kind. An unknown kind is bad data. */
    case TYPE:
        NEEDBITS(3)
        t = (uInt)b & 7;
        s->last = t & 1;
        switch (t >> 1)
        {
        case 0: /* stored as it is */
            DUMPBITS(3)
            t = k & 7; /* the length starts at a whole byte: drop the bits left in the current byte */
            DUMPBITS(t)
            s->mode = LENS; /* next, read the stored block's length */
            break;
        case 1: /* packed with the standard tables */
            {
                uInt bl, bd;
                inflate_huft *tl, *td;

                inflate_trees_fixed(&bl, &bd, &tl, &td, z);
                s->sub.decode.codes = inflate_codes_new(bl, bd, tl, td, z);
                if (s->sub.decode.codes == Z_NULL)
                {
                    r = Z_MEM_ERROR;
                    LEAVE
                }
            }
            DUMPBITS(3)
            s->mode = CODES;
            break;
        case 2: /* packed with tables of its own */
            DUMPBITS(3)
            s->mode = TABLE;
            break;
        case 3: /* no such kind */
            DUMPBITS(3)
            s->mode = BAD;
            z->msg = (char *)"invalid block type";
            r = Z_DATA_ERROR;
            LEAVE
        }
        break;
    /* LENS. A stored block: read its length, which is written twice (once inverted) as a check. */
    case LENS:
        NEEDBITS(32)
        if ((((~b) >> 16) & 0xffff) != (b & 0xffff))
        {
            s->mode = BAD;
            z->msg = (char *)"invalid stored block lengths";
            r = Z_DATA_ERROR;
            LEAVE
        }
        s->sub.left = (uInt)b & 0xffff;
        b = k = 0; /* drop the bits in hand: the stored bytes come next, whole */
        s->mode = s->sub.left ? STORED : (s->last ? DRY : TYPE);
        break;
    /* STORED. Copy the stored bytes straight to the output, as many as input and room allow. */
    case STORED:
        if (n == 0)
            LEAVE
        NEEDOUT
        t = s->sub.left;
        if (t > n) t = n;
        if (t > m) t = m;
        zmemcpy(q, p, t);
        p += t;  n -= t;
        q += t;  m -= t;
        if ((s->sub.left -= t) != 0)
            break;
        s->mode = s->last ? DRY : TYPE;
        break;
    /* TABLE. A block with its own tables: a 14-bit field says how many codes of each sort it has: 5 bits for byte and
       length codes over 257, 5 bits for distance codes over 1, 4 bits for length codes over 4. Each 5-bit count may
       be at most 29. Then get room for all the code lengths (258 plus the two counts). */
    case TABLE:
        NEEDBITS(14)
        s->sub.trees.table = t = (uInt)b & 0x3fff;
        if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29)
        {
            s->mode = BAD;
            z->msg = (char *)"too many length or distance symbols";
            r = Z_DATA_ERROR;
            LEAVE
        }
        t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
        if ((s->sub.trees.blens = (uIntf *)ZALLOC(z, t, sizeof(uInt))) == Z_NULL)
        {
            r = Z_MEM_ERROR;
            LEAVE
        }
        DUMPBITS(14)
        s->sub.trees.index = 0;
        s->mode = BTREE;
        /* falls through: BTREE runs straight away */
    /* BTREE. Read the short table that the main tables are themselves packed with (3 bits per length code, in
       border's order; any left off are 0), and build it. */
    case BTREE:
        while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10))
        {
            NEEDBITS(3)
            s->sub.trees.blens[border[s->sub.trees.index++]] = (uInt)b & 7;
            DUMPBITS(3)
        }
        while (s->sub.trees.index < 19)
            s->sub.trees.blens[border[s->sub.trees.index++]] = 0;
        s->sub.trees.bb = 7;
        t = inflate_trees_bits(s->sub.trees.blens, &s->sub.trees.bb, &s->sub.trees.tb, s->hufts, z);
        if (t != Z_OK)
        {
            r = t;
            if (r == Z_DATA_ERROR)
            {
                ZFREE(z, s->sub.trees.blens);
                s->mode = BAD;
            }
            LEAVE
        }
        s->sub.trees.index = 0;
        s->mode = DTREE;
        /* falls through: DTREE runs straight away */
    /* DTREE. Read the lengths of the main codes with that short table. Lengths 0 to 15 are plain; three special codes
       make runs: 16 repeats the last length 3 to 6 times, 17 gives 3 to 10 zeros, 18 gives 11 to 138 zeros. */
    case DTREE:
        while (t = s->sub.trees.table,
               s->sub.trees.index < 258 + (t & 0x1f) + ((t >> 5) & 0x1f))
        {
            inflate_huft *h;
            uInt i, j, c;

            t = s->sub.trees.bb;
            NEEDBITS(t)
            h = s->sub.trees.tb + ((uInt)b & inflate_mask[t]);
            t = h->bits;
            c = h->base;
            if (c < 16)
            {
                DUMPBITS(t)
                s->sub.trees.blens[s->sub.trees.index++] = c;
            }
            else /* c is 16, 17 or 18: a run; read its extra bits for the run's length */
            {
                i = c == 18 ? 7 : c - 14;
                j = c == 18 ? 11 : 3;
                NEEDBITS(t + i)
                DUMPBITS(t)
                j += (uInt)b & inflate_mask[i];
                DUMPBITS(i)
                i = s->sub.trees.index;
                t = s->sub.trees.table;
                if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) ||
                    (c == 16 && i < 1))
                {
                    ZFREE(z, s->sub.trees.blens);
                    s->mode = BAD;
                    z->msg = (char *)"invalid bit length repeat";
                    r = Z_DATA_ERROR;
                    LEAVE
                }
                c = c == 16 ? s->sub.trees.blens[i - 1] : 0;
                do {
                    s->sub.trees.blens[i++] = c;
                } while (--j);
                s->sub.trees.index = i;
            }
        }
        /* Build the two main tables (bytes and lengths; distances) from the lengths, and make a code reader for
           them. */
        s->sub.trees.tb = Z_NULL;
        {
            uInt bl, bd;
            inflate_huft *tl, *td;
            inflate_codes_statef *c;

            bl = 9; /* first look-up reads 9 bits for bytes and lengths (zlib allows at most 9 here) */
            bd = 6; /* and 6 bits for distances */
            t = s->sub.trees.table;
            t = inflate_trees_dynamic(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f),
                              s->sub.trees.blens, &bl, &bd, &tl, &td,
                              s->hufts, z);
            if (t != Z_OK)
            {
                if (t == (uInt)Z_DATA_ERROR)
                {
                    ZFREE(z, s->sub.trees.blens);
                    s->mode = BAD;
                }
                r = t;
                LEAVE
            }
            if ((c = inflate_codes_new(bl, bd, tl, td, z)) == Z_NULL)
            {
                r = Z_MEM_ERROR;
                LEAVE
            }
            s->sub.decode.codes = c;
        }
        ZFREE(z, s->sub.trees.blens);
        s->mode = CODES;
        /* falls through: CODES runs straight away */
    /* CODES. Unpack the block's body. When it ends, go back for the next block, unless this was the last. */
    case CODES:
        UPDATE
        if ((r = inflate_codes(s, z, r)) != Z_STREAM_END)
            return inflate_flush(s, z, r);
        r = Z_OK;
        inflate_codes_free(s->sub.decode.codes, z);
        LOAD
        if (!s->last)
        {
            s->mode = TYPE;
            break;
        }
        s->mode = DRY;
        /* falls through: DRY runs straight away */
    /* DRY. Push out what is left in the window. */
    case DRY:
        FLUSH
        if (s->read != s->write)
            LEAVE
        s->mode = DONE;
        /* falls through */
    /* DONE, BAD and anything else: report the end, bad data, or a fault. */
    case DONE:
        r = Z_STREAM_END;
        LEAVE
    case BAD:
        r = Z_DATA_ERROR;
        LEAVE
    default:
        r = Z_STREAM_ERROR;
        LEAVE
    }
}

/* Frees a block reader of the zlib unpacker: what the current block holds, the output window, the room for code tables
   and the record. Out: 0. Runs when an unpacking session ends (inflateEnd).
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00754C80
int inflate_blocks_free(inflate_blocks_statef *s, z_streamp z) {
    inflate_blocks_reset(s, z, Z_NULL);
    ZFREE(z, s->window);
    ZFREE(z, s->hufts);
    ZFREE(z, s);
    return Z_OK;
}

/* ---- infcodes.c ---- */

/* Makes a code reader for one block of zlib-compressed data, set to the block's two code tables. In: `bl`, `bd`, how
   many bits each table is looked up with; `tl`, `td`, the tables (bytes and lengths; distances); `z`, the stream. Out:
   the reader, or 0 when memory ran out. inflate_blocks calls it at the start of each packed block.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00754CF0
inflate_codes_statef *inflate_codes_new(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td,
                                    z_streamp z) {
    inflate_codes_statef *c;

    if ((c = (inflate_codes_statef *)ZALLOC(z, 1, sizeof(struct inflate_codes_state))) != Z_NULL)
    {
        c->mode = START;
        c->lbits = (Byte)bl;
        c->dbits = (Byte)bd;
        c->ltree = tl;
        c->dtree = td;
    }
    return c;
}

/* Frees a code reader of the zlib unpacker, at the end of each packed block.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x007557F0
void inflate_codes_free(inflate_codes_statef *c, z_streamp z) {
    ZFREE(z, c);
}

#pragma dont_reuse_strings on

/* GRABBITS(j): take input bytes until j bits are in hand (no check for running out: the fast path only runs when
   input is plentiful). UNGRAB: give back whole bytes taken but not used. */
#define GRABBITS(j) {while(k<(j)){b|=((uLong)NEXTBYTE)<<k;k+=8;}}
#define UNGRAB {c=z->avail_in-n;c=(k>>3)<c?k>>3:c;n+=c;p-=c;k-=c<<3;}

/* The two error messages inflate_fast can give. */
char D_005FACF0[] = "invalid distance code";
char D_005FAD10[] = "invalid literal/length code";

/* The fast path of zlib's unpacking, used while plenty of input and output room remain: the same decoding as
   inflate_codes, but without checking for room at every step and without being able to stop half way.
   In: `bl`, `bd`, `tl`, `td`, the two code tables and their look-up widths; `s`, the block reader; `z`, the stream.
   Out: 0 when input or room ran low (inflate_codes carries on); 1 at the end of the block; -3 on bad data. It runs
   while at least 258 bytes of output room (the longest copy) and 10 bytes of input remain.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00755810
int inflate_fast(uInt bl, uInt bd, inflate_huft *tl, inflate_huft *td, inflate_blocks_statef *s,
                  z_streamp z) {
    inflate_huft *t; /* the table entry for the code being read */
    uInt e;          /* the entry's kind, or how many extra bits follow */
    uLong b;         /* input bits in hand, not used yet */
    uInt k;          /* how many bits are in hand */
    Bytef *p;        /* where the next input byte is */
    uInt n;          /* input bytes left */
    Bytef *q;        /* where the next output byte goes in the window */
    uInt m;          /* output room left */
    uInt ml;         /* keeps the low `bl` bits: the first look-up in the byte and length table */
    uInt md;         /* keeps the low `bd` bits: the same for the distance table */
    uInt c;          /* bytes to copy */
    uInt d;          /* how far back to copy from */
    Bytef *r;        /* where the copy reads from */

    /* Copy the stream's state into the locals above. */
    LOAD

    /* The bit masks for looking codes up in the two tables. */
    ml = inflate_mask[bl];
    md = inflate_mask[bd];

    /* For each code, while at least 258 bytes of room and 10 bytes of input remain: a plain byte is put straight
       out. */
    do {
        /* Read a byte or length code (at most 20 bits with its extra bits). */
        GRABBITS(20)
        if ((e = (t = tl + ((uInt)b & ml))->exop) == 0)
        {
            DUMPBITS(t->bits)
            *q++ = (Byte)t->base;
            m--;
            continue;
        }
        /* Otherwise it is a copy. Read the length and its extra bits, then the distance and its extra bits, and copy
           that many bytes from that far back, wrapping round at the window's edge. A code that points to a further
           table is followed there. The end-of-block code and bad codes return. */
        do {
            DUMPBITS(t->bits)
            if (e & 16)
            {
                /* A length: add its extra bits. */
                e &= 15;
                c = t->base + ((uInt)b & inflate_mask[e]);
                DUMPBITS(e)

                /* Then read the distance code (at most 15 bits). */
                GRABBITS(15);
                e = (t = td + ((uInt)b & md))->exop;
                do {
                    DUMPBITS(t->bits)
                    if (e & 16)
                    {
                        /* A distance: add its extra bits (up to 13). */
                        e &= 15;
                        GRABBITS(e)
                        d = t->base + ((uInt)b & inflate_mask[e]);
                        DUMPBITS(e)

                        /* Copy `c` bytes from `d` back. */
                        m -= c;
                        r = q - d;
                        if (r < s->window) /* the start is before the window's start: wrap round to its end */
                        {
                            do {
                                r += s->end - s->window;
                            } while (r < s->window); /* repeated, so even a bad distance lands inside the window */
                            e = s->end - r;
                            if (c > e)
                            {
                                c -= e; /* the copy crosses the window's end: copy up to it, then from the start */
                                do {
                                    *q++ = *r++;
                                } while (--e);
                                r = s->window;
                                do {
                                    *q++ = *r++;
                                } while (--c);
                            }
                            else /* the copy fits before the window's end; copies are always at least 3 bytes */
                            {
                                *q++ = *r++;  c--;
                                *q++ = *r++;  c--;
                                do {
                                    *q++ = *r++;
                                } while (--c);
                            }
                        }
                        else /* no wrap: a plain copy */
                        {
                            *q++ = *r++;  c--;
                            *q++ = *r++;  c--;
                            do {
                                *q++ = *r++;
                            } while (--c);
                        }
                        break;
                    }
                    else if ((e & 64) == 0) /* a longer code: follow the entry to a second table */
                    {
                        t += t->base;
                        e = (t += ((uInt)b & inflate_mask[e]))->exop;
                    }
                    else /* a distance code that does not exist */
                    {
                        z->msg = (char *)D_005FACF0 /* "invalid distance code" */;
                        UNGRAB
                        UPDATE
                        return Z_DATA_ERROR;
                    }
                } while (1);
                break;
            }
            if ((e & 64) == 0) /* a longer code: follow the entry to a second table; it may be a plain byte */
            {
                t += t->base;
                if ((e = (t += ((uInt)b & inflate_mask[e]))->exop) == 0)
                {
                    DUMPBITS(t->bits)
                    *q++ = (Byte)t->base;
                    m--;
                    break;
                }
            }
            else if (e & 32) /* the end-of-block code */
            {
                UNGRAB
                UPDATE
                return Z_STREAM_END;
            }
            else /* a byte or length code that does not exist */
            {
                z->msg = (char *)D_005FAD10 /* "invalid literal/length code" */;
                UNGRAB
                UPDATE
                return Z_DATA_ERROR;
            }
        } while (1);
    } while (m >= 258 && n >= 10);

    /* Input or room ran low: give back unused bytes, put the state back, and let inflate_codes carry on. */
    UNGRAB
    UPDATE
    return Z_OK;
}

#undef GRABBITS
#undef UNGRAB

#pragma dont_reuse_strings reset

/* ---- inflate.c ---- */

/* Puts a zlib unpacking session back to the start, keeping its memory, so another stream can be unpacked. In: `z`, the
   stream. Out: 0, or -2 when there is no session. inflateInit2_ calls it last, to start the session clean.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00755DD0
int inflateReset(z_streamp z) {
    if (z == Z_NULL || z->state == Z_NULL) {
        return Z_STREAM_ERROR;
    }
    /* Zero the byte counts and message; start at the 2-byte header, or straight at the blocks for bare data. */
    z->total_in = z->total_out = 0;
    z->msg = Z_NULL;
    z->state->mode = z->state->nowrap ? BLOCKS : METHOD;
    inflate_blocks_reset(z->state->blocks, z, Z_NULL);
    return Z_OK;
}

/* Ends a zlib unpacking session and frees its memory. In: `z`, the stream. Out: 0, or -2 when there is no session.
   The picture code calls it when a picture is unpacked, and inflateInit2_ when setting up fails.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00755E40
int inflateEnd(z_streamp z) {
    if (z == Z_NULL || z->state == Z_NULL || z->zfree == Z_NULL) {
        return Z_STREAM_ERROR;
    }
    if (z->state->blocks != Z_NULL) {
        inflate_blocks_free(z->state->blocks, z);
    }
    ZFREE(z, z->state);
    z->state = Z_NULL;
    return Z_OK;
}

/* Starts a zlib unpacking session. In: `z`, the stream record; `w`, the window size as a power of two, 8 to 15 (how
   far back copies may reach; negative for data with no zlib header or checksum); `version`, `stream_size`, the
   caller's idea of the library, checked first. Out: 0; -6 for a different library version; -2 for a bad window size or
   no record; -4 when memory ran out. Called through inflateInit_ before a picture is unpacked.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00755EC0 (the code of inflateInit2_)
int inflateInit2_(z_streamp z, int w, const char *version, int stream_size)
{
    /* Step 1. The caller must have been built for this version of the library. */
    if (version == Z_NULL || version[0] != ZLIB_VERSION[0] ||
        stream_size != sizeof(z_stream)) {
        return Z_VERSION_ERROR;
    }

    /* Step 2. Fill in the default memory functions if the caller gave none, and get the session's record. */
    if (z == Z_NULL) {
        return Z_STREAM_ERROR;
    }
    z->msg = Z_NULL;
    if (z->zalloc == Z_NULL)
    {
        z->zalloc = zcalloc;
        z->opaque = (voidpf)0;
    }
    if (z->zfree == Z_NULL) {
        z->zfree = zcfree;
    }
    if ((z->state = (struct internal_state *)ZALLOC(z, 1, sizeof(struct internal_state))) == Z_NULL) {
        return Z_MEM_ERROR;
    }
    z->state->blocks = Z_NULL;

    /* Step 3. A negative window size selects bare data, with no header or checksum. */
    z->state->nowrap = 0;
    if (w < 0)
    {
        w = -w;
        z->state->nowrap = 1;
    }

    /* Step 4. Check and keep the window size (a power of two: 8 is 256 bytes, 15 is 32 KB). */
    if (w < 8 || w > 15)
    {
        inflateEnd(z);
        return Z_STREAM_ERROR;
    }
    z->state->wbits = (uInt)w;

    /* Step 5. Make the block reader with a window of that size (checking with adler32, zlib's checksum, unless the
       data is bare), and reset the session. */
    if ((z->state->blocks =
         inflate_blocks_new(z, z->state->nowrap ? Z_NULL : adler32, (uInt)1 << w))
        == Z_NULL)
    {
        inflateEnd(z);
        return Z_MEM_ERROR;
    }

    inflateReset(z);
    return Z_OK;
}

/* Starts a zlib unpacking session with the standard window size. In: `z`, the stream record; `version`, `stream_size`,
   checked as in inflateInit2_. Out: as inflateInit2_. The standard size is DEF_WBITS (15: a 32 KB window). The
   picture code (png_and_bmp.c) calls it before it unpacks a picture.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00756040
// src: MH1 0x005EC3C0
int inflateInit_(z_streamp z, const char *version, int stream_size) {
    return inflateInit2_(z, DEF_WBITS, version, stream_size);
}

#undef NEEDBYTE
#undef NEXTBYTE
/* Byte-at-a-time input for the header and checksum steps below: NEEDBYTE returns when no input is left; NEXTBYTE
   takes the next byte. */
#define NEEDBYTE {if(z->avail_in==0)return r;r=f;}
#define NEXTBYTE (z->avail_in--,z->total_in++,*z->next_in++)

/* Licence note for the code below, which is zlib 1.1.4's inflate() (inflate.c), named inflate_blocks_statemachine
 * in our symbol lists (a label first given by the PAL server project).
 * Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see the zlib licence in zlib.h
 * (https://zlib.net/zlib_license.html). Altered: ANSI parameter list, the messages named by their data symbols,
 * and the types and mode names (I_DONE, I_BAD) of include/capcom/zlib.h. */
/* Its five error messages. */
char D_005FAD40[] = "unknown compression method";
char D_005FAD60[] = "invalid window size";
char D_005FAD80[] = "incorrect header check";
char D_005FADA0[] = "need dictionary";
char D_005FADB0[] = "incorrect data check";

/* Unpacks as much zlib-compressed data as the input and output room allow. zlib's own name for it is inflate. A zlib
   stream is a 2-byte header, the packed blocks, and a 4-byte checksum of the unpacked data; this walks through those
   parts and can stop and carry on at any byte.
   In: `z`, the stream, with its input and output areas; `f`, 4 when the caller will supply no more input. Out: 0 while
   there is more to do; 1 when the stream is complete and its checksum is right; 2 when the data needs a preset
   dictionary; -3 on bad data; -5 when no progress was possible; -2 for a missing stream. The picture code calls it
   to unpack a PNG picture's data.
   Step map: METHOD -> FLAG (the 2-byte header) -> BLOCKS (the packed data, through inflate_blocks) -> CHECK4 to
   CHECK1 (the checksum) -> I_DONE. A header asking for a preset dictionary goes FLAG -> DICT4 to DICT0 instead.
   `sub.marker` is left for zlib's inflateSync (a search for the next good block, which this game does not have): 0
   after an error inside the data, 5 after a bad header or checksum.
   Name: worked out from what it does (first given by the PAL server project's labels); zlib's own name for it is
   inflate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: zlib-1.1.4 inflate.c
int inflate_blocks_statemachine(z_streamp z, int f) {
  int r;
  uInt b;

  if (z == Z_NULL || z->state == Z_NULL || z->next_in == Z_NULL)
    return Z_STREAM_ERROR;
  f = f == Z_FINISH ? Z_BUF_ERROR : Z_OK;
  r = Z_BUF_ERROR;
  while (1) switch (z->state->mode)
  {
    /* METHOD. The first header byte: its low 4 bits must say "deflate" (Z_DEFLATED, 8, zlib's only packing method);
       its high 4 bits, the window size, must be no bigger than the session's. */
    case METHOD:
      NEEDBYTE
      if (((z->state->sub.method = NEXTBYTE) & 0xf) != Z_DEFLATED)
      {
        z->state->mode = I_BAD;
        z->msg = (char *)D_005FAD40 /* "unknown compression method" */;
        z->state->sub.marker = 5;       /* 5: bad header or checksum */
        break;
      }
      if ((z->state->sub.method >> 4) + 8 > z->state->wbits)
      {
        z->state->mode = I_BAD;
        z->msg = (char *)D_005FAD60 /* "invalid window size" */;
        z->state->sub.marker = 5;       /* 5: bad header or checksum */
        break;
      }
      z->state->mode = FLAG;
      /* falls through */
    /* FLAG. The second header byte: the two bytes together must divide by 31. One bit says a preset dictionary is
       needed (PRESET_DICT, 0x20). */
    case FLAG:
      NEEDBYTE
      b = NEXTBYTE;
      if (((z->state->sub.method << 8) + b) % 31)
      {
        z->state->mode = I_BAD;
        z->msg = (char *)D_005FAD80 /* "incorrect header check" */;
        z->state->sub.marker = 5;       /* 5: bad header or checksum */
        break;
      }
      if (!(b & PRESET_DICT))
      {
        z->state->mode = BLOCKS;
        break;
      }
      z->state->mode = DICT4;
      /* falls through */
    /* DICT4 to DICT0. Read the dictionary's 4-byte checksum and ask the caller for the dictionary. This build has no
       way to supply one, so carrying on is an error. Each DICT step falls through to the next. */
    case DICT4:
      NEEDBYTE
      z->state->sub.check.need = (uLong)NEXTBYTE << 24;
      z->state->mode = DICT3;
    case DICT3:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 16;
      z->state->mode = DICT2;
    case DICT2:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 8;
      z->state->mode = DICT1;
    case DICT1:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE;
      z->adler = z->state->sub.check.need;
      z->state->mode = DICT0;
      return Z_NEED_DICT;
    case DICT0:
      z->state->mode = I_BAD;
      z->msg = (char *)D_005FADA0 /* "need dictionary" */;
      z->state->sub.marker = 0;       /* 0: error inside the data */
      return Z_STREAM_ERROR;
    /* BLOCKS. Unpack the blocks. When the last is done, take the checksum of what came out. */
    case BLOCKS:
      r = inflate_blocks(z->state->blocks, z, r);
      if (r == Z_DATA_ERROR)
      {
        z->state->mode = I_BAD;
        z->state->sub.marker = 0;       /* 0: error inside the data */
        break;
      }
      if (r == Z_OK)
        r = f;
      if (r != Z_STREAM_END)
        return r;
      r = f;
      inflate_blocks_reset(z->state->blocks, z, &z->state->sub.check.was);
      if (z->state->nowrap)
      {
        z->state->mode = I_DONE;
        break;
      }
      z->state->mode = CHECK4;
      /* falls through */
    /* CHECK4 to CHECK1. Read the stream's 4-byte checksum and compare it with the one worked out. Each step falls
       through to the next. */
    case CHECK4:
      NEEDBYTE
      z->state->sub.check.need = (uLong)NEXTBYTE << 24;
      z->state->mode = CHECK3;
    case CHECK3:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 16;
      z->state->mode = CHECK2;
    case CHECK2:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 8;
      z->state->mode = CHECK1;
    case CHECK1:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE;

      if (z->state->sub.check.was != z->state->sub.check.need)
      {
        z->state->mode = I_BAD;
        z->msg = (char *)D_005FADB0 /* "incorrect data check" */;
        z->state->sub.marker = 5;       /* 5: bad header or checksum */
        break;
      }
      z->state->mode = I_DONE;
      /* falls through */
    /* I_DONE, I_BAD and anything else: report the end, bad data, or a fault. */
    case I_DONE:
      return Z_STREAM_END;
    case I_BAD:
      return Z_DATA_ERROR;
    default:
      return Z_STREAM_ERROR;
  }
}

#undef NEEDBYTE
#undef NEXTBYTE

#define BMAX 15 /* the longest code allowed, in bits */

/* Builds the look-up tables the zlib unpacker reads codes with. Packed data uses short codes for common values and
   long codes for rare ones (a "Huffman" code); the stream gives only each value's code length, and this works out the
   codes and lays them out so that a code is found by using its bits as a table position. Long codes go through a first
   table to a second.
   In: `b`, `n`, the code length of each value; `s`, how many values are plain (the rest are looked up in `d` and `e`
   for a base and extra bits); `t`, where to put the first table; `m`, the widest table wanted, replaced by the width
   used; `hp`, `hn`, the table memory and how much is used; `v`, working room. Out: 0; -3 when the lengths cannot form
   a code or the memory is too small; -5 when the code is incomplete.
   Step map: 1 count the values of each length; 2 shortest and longest; 3 check the lengths can form a code; 4 sort the
   values by length; 5 make each code and fill the table entries.
   Code note: it is kept private to this file and placed above its callers, as in zlib; only then does it build to
   the game's exact bytes.
   Called by the two table builders below (inflate_trees_bits, inflate_trees_dynamic) while a block's tables are read.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 src/lobby/inflate.c huft_build (mh2-decomp, CC0); zlib 1.1.4 inftrees.c
local int huft_build(uIntf *b, uInt n, uInt s, const uIntf *d, const uIntf *e,
                        inflate_huft **t, uIntf *m, inflate_huft *hp, uInt *hn, uIntf *v)
{
    uInt a;                 /* how many codes of length k are left */
    uInt c[BMAX + 1];       /* how many values have each code length */
    uInt f;                 /* the entry for code i repeats every f entries */
    int g;                  /* the longest code length */
    int h;                  /* how deep in the tables: 0 is the first table */
    register uInt i;        /* a counter; then the code being placed */
    register uInt j;        /* a counter */
    register int k;         /* the length of the code being placed */
    int l;                  /* the width of each table in bits (given back in m) */
    uInt mask;              /* keeps the low w bits of a code */
    register uIntf *p;      /* walks through c[], b[] or v[] */
    inflate_huft *q;        /* the table being filled */
    struct inflate_huft_s r; /* the entry being made */
    inflate_huft *u[BMAX];  /* the table at each depth */
    register int w;         /* the code bits used up before this table */
    uInt x[BMAX + 1];       /* where each length's values start; later the code at each depth */
    uIntf *xp;              /* walks through x[] */
    int y;                  /* how many codes are left over (unused) */
    uInt z;                 /* how many entries the current table has */

    /* Step 1. Count how many values have each code length. All zero: there is no code at all. */
    p = c;
#define C0 *p++ = 0;
#define C2 C0 C0 C0 C0
#define C4 C2 C2 C2 C2
    C4 /* sixteen `*p++ = 0;` in a row: clears c[0] to c[15] (zlib writes it out, without a loop) */
#undef C0
#undef C2
#undef C4
    p = b;  i = n;
    do {
        c[*p++]++; /* count this value's length */
    } while (--i);
    if (c[0] == n) /* every length is 0: no codes at all */
    {
        *t = (inflate_huft *)Z_NULL;
        *m = 0;
        return Z_OK;
    }

    /* Step 2. Find the shortest and longest code, and keep the table width between them. */
    l = *m;
    for (j = 1; j <= BMAX; j++)
        if (c[j])
            break;
    k = j; /* the shortest code length */
    if ((uInt)l < j)
        l = j;
    for (i = BMAX; i; i--)
        if (c[i])
            break;
    g = i; /* the longest code length */
    if ((uInt)l > i)
        l = i;
    *m = l;

    /* Step 3. Each extra bit doubles the codes available; using more than there are is an error. */
    for (y = 1 << j; j < i; j++, y <<= 1)
        if ((y -= c[j]) < 0)
            return Z_DATA_ERROR;
    if ((y -= c[i]) < 0)
        return Z_DATA_ERROR;
    c[i] += y;

    /* Step 4. Work out where each length's values start, then list the values in order of code length. */
    x[1] = j = 0;
    p = c + 1;  xp = x + 2;
    while (--i) { /* i starts at the longest length, g */
        *xp++ = (j += *p++);
    }

    p = b;  i = 0;
    do {
        if ((j = *p++) != 0)
            v[x[j]++] = i;
    } while (++i < n);
    n = x[g]; /* n is now how many values have a code */

    /* Step 5. Hand out the codes in order, shortest first. For each: start a new sub-table when the code is longer
       than the tables so far cover; fill every position that begins with this code; step to the next code; and drop
       back to an earlier table when a sub-table is finished. */
    x[0] = i = 0;                  /* the first code is 0 */
    p = v;                         /* take the values in order of code length */
    h = -1;                        /* no table yet */
    w = -l;                        /* no code bits used up yet */
    u[0] = (inflate_huft *)Z_NULL; /* start empty */
    q = (inflate_huft *)Z_NULL;    /* start empty */
    z = 0;                         /* start empty */

    /* for each code length, shortest first */
    for (; k <= g; k++)
    {
        a = c[k];
        while (a--)
        {
            /* i is now the k-bit code for value *p */
            /* open deeper tables until this code fits */
            while (k > w + l)
            {
                h++;
                w += l; /* each earlier table is l bits wide */

                /* choose the smallest width, at most l bits, that the codes left fill */
                z = g - w;
                z = z > (uInt)l ? l : z; /* at most l bits wide */
                if ((f = 1 << (j = k - w)) > a + 1) /* try a table just wide enough for this code */
                {                   /* too few codes of this length to fill it */
                    f -= a + 1;     /* count the entries this length leaves empty */
                    xp = c + k;
                    if (j < z)
                        while (++j < z) /* try wider tables, up to z bits, while longer codes fill them */
                        {
                            if ((f <<= 1) <= *++xp)
                                break; /* this width is filled */
                            f -= *xp;  /* else count the entries still empty */
                        }
                }
                z = 1 << j; /* a j-bit table has 2 to the power j entries */

                /* take room for the new table from the reader's table memory */
                if (*hn + z > MANY)    /* more than the 1440 entries set aside */
                    return Z_DATA_ERROR; /* bad data: the tables would not fit */
                u[h] = q = hp + *hn;
                *hn += z;

                /* link the new table from the table above it, if there is one */
                if (h)
                {
                    x[h] = i;         /* remember the code that led here */
                    r.bits = (Byte)l; /* bits the table above uses up */
                    r.exop = (Byte)j; /* this table's width */
                    j = i >> (w - l);
                    r.base = (uInt)(q - u[h - 1] - j); /* how far on in memory this table starts */
                    u[h - 1][j] = r;  /* store the link in the table above */
                }
                else
                    *t = q; /* the first table is the one handed back */
            }

            /* make the entry for this code */
            r.bits = (Byte)(k - w);
            if (p >= v + n)
                r.exop = 128 + 64; /* no value left: a code that does not exist */
            else if (*p < s)
            {
                r.exop = (Byte)(*p < 256 ? 0 : 32 + 64); /* a plain byte (0 to 255), or 256, the end-of-block code */
                r.base = *p++; /* the entry holds the value itself */
            }
            else
            {
                r.exop = (Byte)(e[*p - s] + 16 + 64); /* a length or distance: base and extra bits from the lists d and e */
                r.base = d[*p++ - s];
            }

            /* put the entry everywhere the code repeats in the table */
            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f)
                q[j] = r;

            /* the next k-bit code (counted with its bits reversed, as packed data stores them) */
            for (j = 1 << (k - 1); i & j; j >>= 1)
                i ^= j;
            i ^= j;

            /* close any deeper tables that are now full */
            mask = (1 << w) - 1; /* keeps the low w bits */
            while ((i & mask) != x[h])
            {
                h--; /* back up one depth */
                w -= l;
                mask = (1 << w) - 1;
            }
        }
    }

    /* A code with gaps is reported, unless it has just one length. */
    return y != 0 && g != 1 ? Z_BUF_ERROR : Z_OK;
}


/* inflate_trees_bits's two error messages. */
char D_005FB010[] = "oversubscribed dynamic bit lengths tree";
char D_005FB040[] = "incomplete dynamic bit lengths tree";

/* Builds the small look-up table for the code lengths at the start of a block that brings its own codes. In: `c`, the
   19 lengths; `bb`, the width wanted, replaced by the width used; `tb`, where to put the table; `hp`, table memory;
   `z`, the stream. Out: 0; -3 with a message when the lengths cannot form a code; -4 when memory ran out.
   inflate_blocks calls it in its BTREE step. All 19 values are plain (no base or extra bits), so 19 is passed as both
   the count and the number of plain values.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00756C90
int inflate_trees_bits(uIntf *c, uIntf *bb, inflate_huft **tb, inflate_huft *hp, z_streamp z) {
    int r;
    uInt hn = 0; /* table entries used so far */
    uIntf *v;    /* working room for huft_build: one word per value */

    if ((v = (uIntf *)ZALLOC(z, 19, sizeof(uInt))) == Z_NULL) {
        return Z_MEM_ERROR;
    }
    r = huft_build(c, 19, 19, (uIntf *)Z_NULL, (uIntf *)Z_NULL, tb, bb, hp, &hn, v);
    /* Too many short codes, or gaps (or an empty table): bad data, with a message. Then free the working room. */
    if (r == Z_DATA_ERROR) {
        z->msg = (char *)D_005FB010 /* "oversubscribed dynamic bit lengths tree" */;
    } else if (r == Z_BUF_ERROR || *bb == 0)
    {
        z->msg = (char *)D_005FB040 /* "incomplete dynamic bit lengths tree" */;
        r = Z_DATA_ERROR;
    }
    ZFREE(z, v);
    return r;
}

/* The copy tables of the packed-data standard (RFC 1951; zlib's cplens, cplext, cpdist, cpdext): for each length
   code, its shortest copy length in bytes (D_005FAE10) and how many extra bits follow (D_005FAE90; 112 marks the two
   codes that do not exist); for each distance code, its shortest distance back in bytes (D_005FAF10) and its extra
   bits (D_005FAF90). */
uInt D_005FAE10[31] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15,
    17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83,
    99, 115, 131, 163, 195, 227, 258, 0, 0,
};
uInt D_005FAE90[31] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
    1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4,
    4, 4, 5, 5, 5, 5, 0, 112, 112,
};
uInt D_005FAF10[30] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33,
    49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537,
    2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577,
};
uInt D_005FAF90[30] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4,
    4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9,
    10, 10, 11, 11, 12, 12, 13, 13,
};
/* inflate_trees_dynamic's five error messages. */
char D_005FB070[] = "oversubscribed literal/length tree";
char D_005FB0A0[] = "incomplete literal/length tree";
char D_005FB0C0[] = "oversubscribed distance tree";
char D_005FB0E0[] = "incomplete distance tree";
char D_005FB100[] = "empty distance tree with lengths";

/* Builds the two main look-up tables of a block that brings its own codes: one for plain bytes and copy lengths, one
   for copy distances. In: `nl`, `nd`, how many codes of each sort; `c`, their lengths; `bl`, `bd`, the widths wanted,
   replaced by the widths used; `tl`, `td`, where to put the tables; `hp`, table memory; `z`, the stream. Out: 0; -3
   with a message when a set of lengths cannot form a code; -4 when memory ran out. inflate_blocks calls it at the
   end of its DTREE step.
   Name: from Monster Hunter 2's decomp (zlib's own name).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00756DA0 (zlib inftrees.c)
int inflate_trees_dynamic(uInt nl, uInt nd, uIntf *c, uIntf *bl, uIntf *bd, inflate_huft **tl,
                  inflate_huft **td, inflate_huft *hp, z_streamp z)
{
    int r;
    uInt hn = 0; /* table entries used so far */
    uIntf *v;    /* working room for huft_build */

    /* Working room: one word for each of the most codes a block can have (288 byte and length codes). */
    if ((v = (uIntf *)ZALLOC(z, 288, sizeof(uInt))) == Z_NULL)
        return Z_MEM_ERROR;

    /* The byte and length table: values 0 to 256 are plain (bytes and the end-of-block code); the rest are lengths,
       looked up in the copy tables. Bad lengths give a message. */
    r = huft_build(c, nl, 257, D_005FAE10, D_005FAE90, tl, bl, hp, &hn, v);
    if (r != Z_OK || *bl == 0)
    {
        if (r == Z_DATA_ERROR)
            z->msg = (char *)D_005FB070 /* "oversubscribed literal/length tree" */;
        else if (r != Z_MEM_ERROR)
        {
            z->msg = (char *)D_005FB0A0 /* "incomplete literal/length tree" */;
            r = Z_DATA_ERROR;
        }
        ZFREE(z, v);
        return r;
    }

    /* The distance table: every value is a distance from the copy tables. A table with gaps, or no distances when the
       block has length codes, is bad data. */
    r = huft_build(c + nl, nd, 0, D_005FAF10, D_005FAF90, td, bd, hp, &hn, v);
    if (r != Z_OK || (*bd == 0 && nl > 257))
    {
        if (r == Z_DATA_ERROR)
            z->msg = (char *)D_005FB0C0 /* "oversubscribed distance tree" */;
        else if (r == Z_BUF_ERROR) {
            z->msg = (char *)D_005FB0E0 /* "incomplete distance tree" */;
            r = Z_DATA_ERROR;
        }
        else if (r != Z_MEM_ERROR)
        {
            z->msg = (char *)D_005FB100 /* "empty distance tree with lengths" */;
            r = Z_DATA_ERROR;
        }
        ZFREE(z, v);
        return r;
    }

    ZFREE(z, v);
    return Z_OK;
}
