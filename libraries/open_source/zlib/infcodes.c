/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > zlib > infcodes.c */
/* NETWK.BIN: zlib 1.1.4's inflate_codes, which decodes the literal/length and distance codes of a block.
 *
 * zlib 1.1.4, infcodes.c. Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see the zlib
 * licence in zlib.h (https://zlib.net/zlib_license.html). Altered: ANSI parameter list, the messages named by their
 * data symbols, and the types of include/capcom/zlib.h.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "capcom/common_9.h"
#define ZLIB_INTERNAL
#include "capcom/zlib.h"
#ifndef Tracevv
#define Tracevv(x)
#endif
#ifndef Assert
#define Assert(c, m)
#endif

/* Unpacks the main body of a block of zlib-compressed data. The body is a run of codes; each one is either a single
   byte to put out, or "copy this many bytes from this far back in what has already been put out". Repeats are what the
   squeezing takes out, and this puts them back.
   The work can stop at any point, when input runs out or the output is full, and carry on from the same place at the
   next call; `mode` remembers the place.
   In: `s`, the block reader; `z`, the stream; `r`, the result so far. Out: 0 to carry on, 1 at the end of the block, a
   negative number on bad data.
   Name: zlib's own name (first given here by the PAL server project's labels). inflate_blocks calls it for each
   block while the game unpacks a PNG picture of an online lobby web page (png_and_bmp.c).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: zlib-1.1.4 infcodes.c
int inflate_codes(inflate_blocks_statef *s, z_streamp z, int r) {
  /* Words: a bit is one binary digit. The packed data is read as a stream of bits; NEEDBITS(j) waits until `j` bits
     are in hand, DUMPBITS(j) throws away `j` that were used, and `b & inflate_mask[j]` reads the lowest `j` of them.
     A table entry (inflate_huft) gives a code's value (`base`), its width in bits, and what kind it is (`exop`):
     0 a plain byte; with 16 added, a length or distance (the low 4 bits: how many extra bits follow); without 64, a
     link to a further table; with 32, the end of the block. */
  uInt j;               /* how many bits the next code needs */
  inflate_huft *t;      /* the table entry just read */
  uInt e;               /* that entry's kind */
  uLong b;              /* the bits in hand */
  uInt k;               /* how many bits are in hand */
  Bytef *p;             /* where the next input byte is */
  uInt n;               /* how many input bytes are left */
  Bytef *q;             /* where the next unpacked byte goes in the output window */
  uInt m;               /* how many bytes of room are left in the window */
  Bytef *f;             /* where a copy reads from */
  inflate_codes_statef *c = s->sub.decode.codes;  /* this reader's place and working values */

  /* Copy the input and output places into the working values above (UPDATE puts them back). */
  LOAD

  /* One step per pass, chosen by the place `mode` remembers. */
  while (1) switch (c->mode)
  {
    /* START. With plenty of input and output room, hand over to the fast routine. Otherwise get ready to read one
       code. */
    case START:
#ifndef SLOW
      /* 258 bytes is the longest copy; 10 input bytes cover the most bits one code and its extras can need. */
      if (m >= 258 && n >= 10)
      {
        UPDATE
        r = inflate_fast(c->lbits, c->dbits, c->ltree, c->dtree, s, z);
        LOAD
        if (r != Z_OK)
        {
          c->mode = r == Z_STREAM_END ? WASH : BADCODE;
          break;
        }
      }
#endif /* !SLOW */
      c->sub.code.need = c->lbits;
      c->sub.code.tree = c->ltree;
      c->mode = LEN;
    /* LEN. Read a code from the first table. It is a plain byte, a copy length, a pointer to a further table, or the
       end-of-block mark. */
    case LEN:
      j = c->sub.code.need;
      NEEDBITS(j)
      t = c->sub.code.tree + ((uInt)b & inflate_mask[j]);
      DUMPBITS(t->bits)
      e = (uInt)(t->exop);
      if (e == 0)
      {
        c->sub.lit = t->base;
        Tracevv((stderr, t->base >= 0x20 && t->base < 0x7f ?
                 "inflate:         literal '%c'\n" :
                 "inflate:         literal 0x%02x\n", t->base));
        c->mode = LIT;
        break;
      }
      if (e & 16)
      {
        c->sub.copy.get = e & 15;
        c->len = t->base;
        c->mode = LENEXT;
        break;
      }
      if ((e & 64) == 0)
      {
        c->sub.code.need = e;
        c->sub.code.tree = t + t->base;
        break;
      }
      if (e & 32)
      {
        Tracevv((stderr, "inflate:         end of block\n"));
        c->mode = WASH;
        break;
      }
      c->mode = BADCODE;
      z->msg = "invalid literal/length code";
      r = Z_DATA_ERROR;
      LEAVE
    case LENEXT:
      /* LENEXT. Some lengths carry extra bits: add them. Next comes the distance. */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->len += (uInt)b & inflate_mask[j];
      DUMPBITS(j)
      c->sub.code.need = c->dbits;
      c->sub.code.tree = c->dtree;
      Tracevv((stderr, "inflate:         length %u\n", c->len));
      c->mode = DIST;
    /* DIST. Read a code from the second table: how far back the copy starts. */
    case DIST:
      j = c->sub.code.need;
      NEEDBITS(j)
      t = c->sub.code.tree + ((uInt)b & inflate_mask[j]);
      DUMPBITS(t->bits)
      e = (uInt)(t->exop);
      if (e & 16)
      {
        c->sub.copy.get = e & 15;
        c->sub.copy.dist = t->base;
        c->mode = DISTEXT;
        break;
      }
      if ((e & 64) == 0)
      {
        c->sub.code.need = e;
        c->sub.code.tree = t + t->base;
        break;
      }
      c->mode = BADCODE;
      z->msg = "invalid distance code";
      r = Z_DATA_ERROR;
      LEAVE
    case DISTEXT:
      /* DISTEXT. Some distances carry extra bits: add them. */
      j = c->sub.copy.get;
      NEEDBITS(j)
      c->sub.copy.dist += (uInt)b & inflate_mask[j];
      DUMPBITS(j)
      Tracevv((stderr, "inflate:         distance %u\n", c->sub.copy.dist));
      c->mode = COPY;
    /* COPY. Copy the bytes from that far back in the output window to its end, wrapping round when the window's edge
       is reached. */
    case COPY:
      f = q - c->sub.copy.dist;
      while (f < s->window)
        f += s->end - s->window;
      while (c->len)
      {
        NEEDOUT
        OUTBYTE(*f++)
        if (f == s->end)
          f = s->window;
        c->len--;
      }
      c->mode = START;
      break;
    /* LIT. Put out the one plain byte. */
    case LIT:
      NEEDOUT
      OUTBYTE(c->sub.lit)
      c->mode = START;
      break;
    /* WASH. End of block: give back a whole byte that was read but not used, and push out what is in the window. */
    case WASH:
      if (k > 7)
      {
        Assert(k < 16, "inflate_codes grabbed too many bytes")
        k -= 8;
        n++;
        p--;
      }
      FLUSH
      if (s->read != s->write)
        LEAVE
      c->mode = END;
    /* END, BADCODE and anything else: report the end, bad data, or a fault. */
    case END:
      r = Z_STREAM_END;
      LEAVE
    case BADCODE:
      r = Z_DATA_ERROR;
      LEAVE
    default:
      r = Z_STREAM_ERROR;
      LEAVE
  }
#ifdef NEED_DUMMY_RETURN
  return Z_STREAM_ERROR;
#endif
}
