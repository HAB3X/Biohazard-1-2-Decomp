// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > md5 > md5_dgst.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (md5_dgst.c): MD5 init, update, the small table driven
   block function, final and transform, in the game's order. MD5_Init and MD5_Transform follow the reference
   source; the others are written from the game's code. All are compiled with a 64-bit long.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - starting value (IV): extra bytes mixed into the first block, so the same message scrambles differently each time.
   - exclusive-or: joins two numbers bit by bit: each result bit is 1 where the two bits differ.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/md5/md5_dgst.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 *
 * This package is an SSL implementation written
 * by Eric Young (eay@cryptsoft.com).
 * The implementation was written so as to conform with Netscapes SSL.
 *
 * This library is free for commercial and non-commercial use as long as
 * the following conditions are aheared to.  The following conditions
 * apply to all code found in this distribution, be it the RC4, RSA,
 * lhash, DES, etc., code; not just the SSL code.  The SSL documentation
 * included with this distribution is covered by the same copyright terms
 * except that the holder is Tim Hudson (tjh@cryptsoft.com).
 *
 * Copyright remains Eric Young's, and as such any Copyright notices in
 * the code are not to be removed.
 * If this package is used in a product, Eric Young should be given attribution
 * as the author of the parts of the library used.
 * This can be in the form of a textual message at program startup or
 * in documentation (online or textual) provided with the package.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    "This product includes cryptographic software written by
 *     Eric Young (eay@cryptsoft.com)"
 *    The word 'cryptographic' can be left out if the rouines from the library
 *    being used are not cryptographic related :-).
 * 4. If you include any Windows specific code (or a derivative thereof) from
 *    the apps directory (application code) you must include an acknowledgement:
 *    "This product includes software written by Tim Hudson (tjh@cryptsoft.com)"
 *
 * THIS SOFTWARE IS PROVIDED BY ERIC YOUNG ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * The licence and distribution terms for any publically available version or
 * derivative of this code cannot be changed.  i.e. this code cannot simply be
 * copied and put under another distribution licence
 * [including the GNU Public Licence.]
 */
#include <string.h>

typedef struct {
    unsigned int state[4];          /* 0x00: the words A, B, C and D */
    unsigned int bitsLow;           /* 0x10: the message length in bits */
    unsigned int bitsHigh;          /* 0x14 */
    unsigned char data[64];         /* 0x18: the bytes not yet hashed */
    int num;                        /* 0x58: how many */
} Md5Ctx;

extern unsigned int D_0071C278[];   /* the 64 round constants */
extern unsigned char D_0071C368[];  /* which message word each step takes */
extern int D_0071C3A8[];            /* 1: its first byte tells the byte order */

void md5_block_small(Md5Ctx *c, unsigned int *block);

/* Starts an MD5 fingerprint sum: sets the four running numbers to the fixed starting values the MD5 rules give,
   the count of bits fed in to 0, and the held part-block to empty (64 zero bytes).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/md5/md5_dgst.c MD5_Init
void MD5_Init(Md5Ctx *c) {
    c->state[0] = 0x67452301;
    c->state[1] = 0xefcdab89;
    c->state[2] = 0x98badcfe;
    c->state[3] = 0x10325476;
    c->bitsLow = 0;
    c->bitsHigh = 0;
    c->num = 0;
    memset(c->data, 0, 64);
}

/* Feeds `len` more bytes into an MD5 sum. It adds the length to the count of bits fed in (kept as two 32-bit halves:
   `len << 3` is the length in bits, `len >> 29` the part that spills into the upper half). Then it fills up the
   held part-block (the bytes waiting from the last call) and works it through, works through each whole 64-byte block,
   and keeps what is left for next time.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void MD5_Update(Md5Ctx *c, const unsigned char *data, unsigned long len) {
    unsigned long bits;
    unsigned char *held;
    int n;

    held = c->data;
    if (len == 0) {
        return;
    }
    bits = (c->bitsLow + (len << 3)) & 0xFFFFFFFFUL;
    if (bits < c->bitsLow) {
        c->bitsHigh++;
    }
    c->bitsHigh += (unsigned int)(len >> 29);
    c->bitsLow = (unsigned int)bits;
    if (c->num != 0) {
        if (c->num + len < 64) {
            memcpy(held + c->num, data, (int)len);
            c->num += (int)len;
            return;
        }
        n = 64 - c->num;
        memcpy(held + c->num, data, n);
        len -= n;
        data += n;
        md5_block_small(c, (unsigned int *)held);
        c->num = 0;
    }
    while (len >= 64) {
        memcpy(held, data, 64);
        md5_block_small(c, (unsigned int *)held);
        data += 64;
        len -= 64;
    }
    c->num = (int)len;
    if (len != 0) {
        memcpy(held, data, c->num);
    }
}

#define ROTATE(a, n) (((a) << (n)) | (((a) & 0xffffffff) >> (32 - (n))))

/* The heart of MD5: stirs one 64-byte block (16 words of 4 bytes) into the four running numbers, in four rounds of 16
   steps; each round mixes the words in its own way, with its own table of added numbers and its own rotations. This
   function is not in the library's published source; our C was written from the game's own code.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: BEHAVIOUR body: SSL-C's small MD5 block function is not in the reference sources; written from the game's code
void md5_block_small(Md5Ctx *ctx, unsigned int *block) {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    unsigned long t;
    unsigned int aa;
    unsigned int bb;
    unsigned int cc;
    unsigned int dd;
    unsigned long word;
    int shift = 0;
    int step = 0;
    int i;

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];
    /* On a machine that stores a word's bytes the other way round (not the PS2), first turn each word's bytes
       around, as MD5 reads them lowest byte first. */
    if (D_0071C3A8[0] != *(unsigned char *)D_0071C3A8) {
        for (i = 0; i < 16; i++) {
            word = block[i];
            word = ((word & 0xFF00FF00) >> 8) | ((word & 0x00FF00FF) << 8);
            block[i] = ROTATE(word, 16);
        }
    }
    aa = ctx->state[0];
    bb = ctx->state[1];
    cc = ctx->state[2];
    dd = ctx->state[3];
    /* Round 1: words in order, mixed by "b picks c or d"; rotations 7, 12, 17, 22. */
    for (i = 0; i < 16; i++) {
        if ((i & 3) == 0) {
            shift = 7;
        } else {
            shift += 5;
        }
        a += block[i] + ((((c ^ d) & b) ^ d) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    /* Round 2: words in the order the table D_0071C368 gives (rounds 3 and 4 too), mixed by "d picks b or c";
       rotations 5, 9, 14, 20. */
    for (i = 16; i < 32; i++) {
        if ((i & 3) == 0) {
            shift = 5;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        a += block[D_0071C368[i]] + ((((b ^ c) & d) ^ c) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    /* Round 3: b, c and d mixed by exclusive-or; rotations 4, 11, 16, 23. */
    for (i = 32; i < 48; i++) {
        if ((i & 3) == 0) {
            shift = 4;
        } else {
            shift += 7;
            if ((i & 1) == 0) {
                shift -= 2;
            }
        }
        a += block[D_0071C368[i]] + ((b ^ c ^ d) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    /* Round 4: c mixed with b or not-d; rotations 6, 10, 15, 21. Then the block's result is added to the sum. */
    for (i = 48; i < 64; i++) {
        if ((i & 3) == 0) {
            shift = 6;
            step = 4;
        } else {
            shift += step;
            step++;
        }
        a += block[D_0071C368[i]] + (((~d | b) ^ c) + D_0071C278[i]);
        a = ROTATE(a, shift);
        a += b;
        t = a;
        a = d;
        d = c;
        c = b;
        b = t;
    }
    a += aa;
    b += bb;
    c += cc;
    d += dd;
    ctx->state[0] = a;
    ctx->state[1] = b;
    ctx->state[2] = c;
    ctx->state[3] = d;
}

#define PUT_WORD(word, out)                                     \
    (*((out)++) = (unsigned char)(((word)) & 0xff),             \
     *((out)++) = (unsigned char)(((word) >> 8) & 0xff),        \
     *((out)++) = (unsigned char)(((word) >> 16) & 0xff),       \
     *((out)++) = (unsigned char)(((word) >> 24) & 0xff))

/* Finishes an MD5 sum: adds the closing filling the MD5 rules ask for (one 0x80 byte, then zeros up to 8 bytes short
   of a whole block, using an extra block when there is no room), then the count of bits fed in, works the last block
   through and writes the 16-byte fingerprint into `md`. It sets the held count back to 0 but does not wipe the rest of
   the record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void MD5_Final(unsigned char *md, Md5Ctx *c) {
    unsigned char *p;
    unsigned int word;
    int i;

    p = c->data;
    i = c->num;
    p[i] = 0x80;
    i++;
    if (c->num >= 56) {
        for (; i < 64; i++) {
            p[i] = 0;
        }
        md5_block_small(c, (unsigned int *)p);
        i = 0;
    }
    memset(p + i, 0, 56 - i);
    word = c->bitsLow;
    p[56] = word;
    p[57] = word >> 8;
    p[58] = word >> 16;
    p[59] = word >> 24;
    word = c->bitsHigh;
    p[60] = word;
    p[61] = word >> 8;
    p[62] = word >> 16;
    p[63] = word >> 24;
    md5_block_small(c, (unsigned int *)p);
    p = md;
    word = c->state[0];
    PUT_WORD(word, p);
    word = c->state[1];
    PUT_WORD(word, p);
    word = c->state[2];
    PUT_WORD(word, p);
    word = c->state[3];
    PUT_WORD(word, p);
    c->num = 0;
}

#define c2l(c, l)                                   \
    (l = ((unsigned int)(*((c)++))),                \
     l |= (((unsigned int)(*((c)++))) << 8),        \
     l |= (((unsigned int)(*((c)++))) << 16),       \
     l |= (((unsigned int)(*((c)++))) << 24))

/* Stirs one 64-byte block, given as bytes, into an MD5 sum: reads it as 16 words, lowest byte first, then calls the
   block step.
   Code: two locals nothing uses (`unused0`, `unused1`) are needed to rebuild the game's exact code; the original's two
   are not known.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/md5/md5_dgst.c MD5_Transform
void MD5_Transform(Md5Ctx *c, const unsigned char *b) {
    unsigned int p[16];
    unsigned int *q;
    int i;
    /* match: see the Code note above. */
    int unused0;
    int unused1;

    q = p;
    for (i = 4; i; i--) {
        unsigned int l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
        c2l(b, l);
        *(q++) = l;
    }
    md5_block_small(c, p);
}
