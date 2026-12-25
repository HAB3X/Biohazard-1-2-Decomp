// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > sha > sha1dgst.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (sha1dgst.c).
   SHA-1 set-up: choosing the block function, starting a context and hashing one block.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - block: the fixed-size piece of data a method works on at a time (8 bytes for DES and RC2, 64 for MD5 and SHA-1).
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - starting value (IV): extra bytes mixed into the first block, so the same message scrambles differently each time.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* crypto/sha/sha1dgst.c */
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

#include <stdio.h>
#include <string.h>
#undef SHA_0
#define SHA_1
#include "ssl/crypto/sha/sha.h"
#include "ssl/crypto/sha/sha_locl.h"

#define INIT_DATA_h0 (unsigned long)0x67452301L
#define INIT_DATA_h1 (unsigned long)0xefcdab89L
#define INIT_DATA_h2 (unsigned long)0x98badcfeL
#define INIT_DATA_h3 (unsigned long)0x10325476L
#define INIT_DATA_h4 (unsigned long)0xc3d2e1f0L

#define K_00_19 0x5a827999L
#define K_20_39 0x6ed9eba1L
#define K_40_59 0x8f1bbcdcL
#define K_60_79 0xca62c1d6L

#ifndef NOPROTO
#ifdef SHA1_ASM
void sha1_block_x86(SHA_CTX *c, register unsigned long *p, int num);
#define sha1_block sha1_block_x86
#else
void sha1_block(SHA_CTX *c, register unsigned long *p, int num);
#endif
#else
#ifdef SHA1_ASM
void sha1_block_x86();
#define sha1_block sha1_block_x86
#else
void sha1_block();
#endif
#endif

#if defined(L_ENDIAN) && defined(SHA1_ASM)
#define M_c2nl      c2l
#define M_p_c2nl    p_c2l
#define M_c2nl_p    c2l_p
#define M_p_c2nl_p  p_c2l_p
#define M_nl2c      l2c
#else
#define M_c2nl      c2nl
#define M_p_c2nl    p_c2nl
#define M_c2nl_p    c2nl_p
#define M_p_c2nl_p  p_c2nl_p
#define M_nl2c      nl2c
#endif

/* Sets the block step a SHA-1 sum uses (the function that stirs each 64-byte block in), so a faster one can be put in
   place of the standard sha1_block. Out: 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Setup
int SHA1_Setup(c, block)
SHA_CTX *c;
void (*block)();
{
    c->block = block;
    return (0);
}

/* Starts a SHA-1 fingerprint sum: sets the five running numbers to the fixed starting values the SHA-1 rules give,
   the count of bits fed in and the held part-block to empty, and the block step to the standard one (sha1_block).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Init
void SHA1_Init(c) SHA_CTX *c;
{
    c->h0 = INIT_DATA_h0;
    c->h1 = INIT_DATA_h1;
    c->h2 = INIT_DATA_h2;
    c->h3 = INIT_DATA_h3;
    c->h4 = INIT_DATA_h4;
    c->Nl = 0;
    c->Nh = 0;
    c->num = 0;
    c->block = sha1_block;
}

/* Feeds `len` more bytes into a SHA-1 sum. It adds the length to the count of bits fed in (two 32-bit halves, as in
   MD5_Update). Then it fills up the held part-block and works it through, works through each whole 64-byte block,
   and keeps what is left for next time. SHA-1 reads each 4-byte word highest byte first.
   Code: two locals nothing uses (`unused0`, `unused1`) are needed to rebuild the game's exact code, as in
   MD5_Transform; the original's two are not known.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Update (its plain C path only)
void SHA1_Update(c, data, len)
SHA_CTX *c;
register unsigned char *data;
unsigned long len;
{
    register ULONG *p;
    int ew, ec, sw, sc;
    ULONG l;
    /* match: see the Code note above. */
    int unused0;
    int unused1;

    if (len == 0) {
        return;
    }

    l = (c->Nl + (len << 3)) & 0xffffffffL;
    if (l < c->Nl) { /* the lower half ran past its top: carry 1 into the upper half */
        c->Nh++;
    }
    c->Nh += (len >> 29);
    c->Nl = l;

    if (c->num != 0) {
        p = c->data;
        sw = c->num >> 2;
        sc = c->num & 0x03;

        if ((c->num + len) >= SHA_CBLOCK) {
            l = p[sw];
            M_p_c2nl(data, l, sc);
            p[sw++] = l;
            for (; sw < SHA_LBLOCK; sw++) {
                M_c2nl(data, l);
                p[sw] = l;
            }
            len -= (SHA_CBLOCK - c->num);

            c->block(c, p, 64);
            c->num = 0;
            /* go on below to work through the rest */
        } else {
            c->num += (int)len;
            if ((sc + len) < 4) { /* the new bytes all fit in the word already started: add them to it */
                l = p[sw];
                M_p_c2nl_p(data, l, sc, len);
                p[sw] = l;
            } else {
                ew = (c->num >> 2);
                ec = (c->num & 0x03);
                l = p[sw];
                M_p_c2nl(data, l, sc);
                p[sw++] = l;
                for (; sw < ew; sw++) {
                    M_c2nl(data, l);
                    p[sw] = l;
                }
                if (ec) {
                    M_c2nl_p(data, l, ec);
                    p[sw] = l;
                }
            }
            return;
        }
    }
    /* we now can process the input data in blocks of SHA_CBLOCK
     * chars and save the leftovers to c->data. */
    p = c->data;
    while (len >= SHA_CBLOCK) {
        for (sw = (SHA_BLOCK / 4); sw; sw--) {
            M_c2nl(data, l);
            *(p++) = l;
            M_c2nl(data, l);
            *(p++) = l;
            M_c2nl(data, l);
            *(p++) = l;
            M_c2nl(data, l);
            *(p++) = l;
        }
        p = c->data;
        c->block(c, p, 64);
        len -= SHA_CBLOCK;
    }
    ec = (int)len;
    c->num = ec;
    ew = (ec >> 2);
    ec &= 0x03;

    for (sw = 0; sw < ew; sw++) {
        M_c2nl(data, l);
        p[sw] = l;
    }
    M_c2nl_p(data, l, ec);
    p[sw] = l;
}

/* Stirs one 64-byte block, given as bytes, into a SHA-1 sum: reads it as 16 words, highest byte first (on the PS2,
   which keeps words lowest byte first, that turns each word's bytes around), then calls the block step.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c SHA1_Transform
void SHA1_Transform(c, b) SHA_CTX *c;
unsigned char *b;
{
    ULONG p[16];
#ifndef B_ENDIAN
    ULONG *q;
    int i;
#endif

#if defined(B_ENDIAN) || defined(L_ENDIAN)
    memcpy(p, b, 64);
#ifdef L_ENDIAN
    q = p;
    for (i = (SHA_LBLOCK / 4); i; i--) {
        Endian_Reverse32(q[0]);
        Endian_Reverse32(q[1]);
        Endian_Reverse32(q[2]);
        Endian_Reverse32(q[3]);
        q += 4;
    }
#endif
#else
    q = p;
    for (i = (SHA_LBLOCK / 4); i; i--) {
        ULONG l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
        c2nl(b, l);
        *(q++) = l;
    }
#endif
    c->block(c, p, 64);
}

#ifndef SHA1_ASM

void sha1_block();
#endif

/* The heart of SHA-1: stirs whole 64-byte blocks into the five running numbers, 80 steps a block, in four groups of
   20 that each mix in their own way. Steps 0-15 use the block's 16 words; each later step works out a new word from
   four earlier ones and keeps it in the 16-word area X. `xa`, `xb` and `xc` say where three of those earlier words are
   read from: the block (W) at first, then X once the words they reach have moved there (steps 19, 24, 30 and 32).
   Our C writes SSLeay's long run of steps as loops, as the game's code has them.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/sha/sha1dgst.c sha1_block, rolled into loops (the game's code; SSLeay's macros)
void sha1_block(c, W, num)
SHA_CTX *c;
ULONG *W;
int num;
{
    register ULONG A, B, C, D, E, T;
    ULONG X[16];
    ULONG *xa, *xb, *xc, *xd;
    int i;

    A = c->h0;
    B = c->h1;
    C = c->h2;
    D = c->h3;
    E = c->h4;

    for (;;) {
        for (i = 0; i < 16; i++) {
            BODY_00_15(i, A, B, C, D, E, T, W);
            E = D;
            D = C;
            C = B;
            B = A;
            A = T;
        }
        xa = W;
        for (i = 16; i < 20; i++) {
            if (i == 19) {
                xa = X;
            }
            BODY_16_19(i, A, B, C, D, E, T, W, W, W, xa);
            E = D;
            D = C;
            C = B;
            B = A;
            A = T;
        }
        xa = W; xb = W; xc = W;
        for (i = 20; i < 40; i++) {
            if (i == 24) {
                xc = X;
            }
            if (i == 30) {
                xb = X;
            }
            if (i == 32) {
                xa = X;
            }
            BODY_20_31(i, A, B, C, D, E, T, xa, xb, xc, X);
            E = D;
            D = C;
            C = B;
            B = A;
            A = T;
        }
        for (i = 40; i < 60; i++) {
            BODY_40_59(i, A, B, C, D, E, T, X);
            E = D;
            D = C;
            C = B;
            B = A;
            A = T;
        }
        for (i = 60; i < 80; i++) {
            BODY_60_79(i, A, B, C, D, E, T, X);
            E = D;
            D = C;
            C = B;
            B = A;
            A = T;
        }

        c->h0 = (c->h0 + A) & 0xffffffffL;
        c->h1 = (c->h1 + B) & 0xffffffffL;
        c->h2 = (c->h2 + C) & 0xffffffffL;
        c->h3 = (c->h3 + D) & 0xffffffffL;
        c->h4 = (c->h4 + E) & 0xffffffffL;

        num -= 64;
        if (num <= 0) {
            break;
        }

        A = c->h0;
        B = c->h1;
        C = c->h2;
        D = c->h3;
        E = c->h4;

        W += 16;
    }
}
