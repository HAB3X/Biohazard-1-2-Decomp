/* FILE 1 JP/US + FILE 2 ONLY | libraries > open source > zlib > infutil.c */
/* NETWK.BIN: zlib 1.1.4's copy out of the inflate window, and its checksum.
 *
 * zlib 1.1.4, infutil.c and adler32.c. Copyright (C) 1995-2002 Mark Adler. For conditions of distribution and use, see
 * the zlib licence in zlib.h (https://zlib.net/zlib_license.html). Altered: ANSI parameter lists and the types of
 * include/capcom/zlib.h. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/infutil.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#define ZLIB_INTERNAL
#include "capcom/zlib.h"

/* Moves unpacked bytes from the unpacker's window to the caller's output area, as many as fit, and adds them to the
   running checksum. The window is a ring, so the bytes may lie in two stretches: up to the window's end, then from its
   start.
   In: `s`, the unpacker's state (its window, and its read and write points in it); `z`, the stream record (the caller's
   output area and counts); `r`, the result so far. Out: `r`, with "no progress" (-5) turned to 0 when something was
   moved.
   Name: from Monster Hunter 2's decomp (zlib's own name). It runs while the game unpacks a PNG picture of an
   online lobby web page (png_and_bmp.c).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x00757010
int inflate_flush(inflate_blocks_statef *s, z_streamp z, int r) {
    uInt n;
    Bytef *p;
    Bytef *q;

    /* Step 1. The first stretch: from the read point to the write point, or to the window's end when the data wraps. */
    p = z->next_out;
    q = s->read;

    /* How many: up to that point, but no more than the output area has room for. Moving any bytes clears "no
       progress". */
    n = (uInt)((q <= s->write ? s->write : s->end) - q);
    if (n > z->avail_out) {
        n = z->avail_out;
    }
    if (n && r == Z_BUF_ERROR) {
        r = Z_OK;
    }

    /* Count the bytes as given out. */
    z->avail_out -= n;
    z->total_out += n;

    /* Add them to the running checksum, when the stream keeps one. */
    if (s->checkfn != Z_NULL) {
        z->adler = s->check = (*s->checkfn)(s->check, q, n);
    }

    /* Copy them. */
    zmemcpy(p, q, n);
    p += n;
    q += n;

    /* Step 2. At the window's end, wrap to its start and move the second stretch in the same way. */
    if (q == s->end) {
        /* Back to the window's start; the write point too, when it sat at the end. */
        q = s->window;
        if (s->write == s->end) {
            s->write = s->window;
        }

        /* How many: up to the write point, but no more than the output area has room for. */
        n = (uInt)(s->write - q);
        if (n > z->avail_out) {
            n = z->avail_out;
        }
        if (n && r == Z_BUF_ERROR) {
            r = Z_OK;
        }

        /* Count the bytes as given out. */
        z->avail_out -= n;
        z->total_out += n;

        /* Add them to the running checksum, when the stream keeps one. */
        if (s->checkfn != Z_NULL) {
            z->adler = s->check = (*s->checkfn)(s->check, q, n);
        }

        /* Copy them. */
        zmemcpy(p, q, n);
        p += n;
        q += n;
    }

    /* Step 3. Note how far the output and the read point have got. */
    z->next_out = p;
    s->read = q;

    return r;
}

#define BASE 65521L
#define NMAX 5552
#define DO1(buf,i)  {s1 += buf[i]; s2 += s1;}
#define DO2(buf,i)  DO1(buf,i); DO1(buf,i+1);
#define DO4(buf,i)  DO2(buf,i); DO2(buf,i+2);
#define DO8(buf,i)  DO4(buf,i); DO4(buf,i+4);
#define DO16(buf)   DO8(buf,0); DO8(buf,8);

/* Works out zlib's checksum (called Adler-32) of a block of data, or adds a block to a checksum in progress. The
   checksum is two running sums kept under 65,521: one of the bytes, and one of that first sum after every byte. The
   unpacker compares it with the one stored in the stream to be sure the data came out right.
   In: `adler`, the checksum so far (1 to start); `buf`, `len`, the data. Out: the new checksum; 1 when no data is
   given. It runs while the game unpacks a PNG picture of an online lobby web page.
   Name: zlib's own name (first given here by the PAL server project's labels); Monster Hunter 2's decomp has the
   same code.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: MH2 0x007539B0 (the code of adler32)
uLong adler32(uLong adler, const Bytef *buf, uInt len) {
    MWCC_ULONG s1 = adler & 0xffff;
    MWCC_ULONG s2 = (adler >> 16) & 0xffff;
    int k;

    if (buf == Z_NULL) {
        return 1L;
    }

    /* Add the bytes in runs of at most 5,552 bytes (NMAX), short enough that the sums cannot grow past the largest
       number 4 bytes can hold; 16 bytes at a time for speed; then bring both sums back under 65,521. */
    while (len > 0) {
        k = len < NMAX ? len : NMAX;
        len -= k;
        while (k >= 16) {
            DO16(buf);
            buf += 16;
            k -= 16;
        }
        if (k != 0) {
            do {
                s1 += *buf++;
                s2 += s1;
            } while (--k);
        }
        s1 %= BASE;
        s2 %= BASE;
    }
    /* Join the two sums into one number. */
    return (s2 << 16) | s1;
}
