// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > bio > bss_file.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bss_file.c).
   SSL-C's BIO_open_file, the file BIO's constructor and the getter listed as BN_get_default_exp_table.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* 03-Dec-1997 rdenny@dc3.com Fix bug preventing use of stdin/stdout with binary data (e.g. asn1parse -inform DER <
   xxx) under Windows */

/* crypto/bio/bss_file.c */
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
#ifndef HEADER_BSS_FILE_C
#define HEADER_BSS_FILE_C

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/err/err_2.h"
#if !defined(NO_STDIO)
#ifndef NOPROTO

int MS_CALLBACK file_new(BIO *h);

#else

int MS_CALLBACK file_new();

#endif

extern BIO_METHOD D_0071B500;

/* Opens a named file on a file channel, in the given mode ("r" to read, "w" to write and so on), by sending the
   channel command 136 (open this file) with the name and mode. Out: 1, or -1 on failure.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c BIO_open_file
int BIO_open_file(bio, filename, mode)
BIO *bio;
char *filename;
char *mode;
{
    struct {
        char *filename;
        char *mode;
    } args;
    int ret = -1;

    args.filename = filename;
    args.mode = mode;
    if (BIO_ctrl(bio, 136, 1, (char *)&args)) {
        ret = 1;
    }
    return (ret);
}

/* Gives where the big-number code's default table is: four words, empty at the start, which BN_default_init hands to
   the big-number set-up. SSL-C put this function where SSLeay's file has BIO_s_file, so the src tag below names that
   place, not this function.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c BIO_s_file
BIO_METHOD *BN_get_default_exp_table() {
    return (&D_0071B500);
}

/* Sets a new file channel (a data channel that reads and writes a file) up as not yet open, with no file. Out: 1.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bss_file.c file_new
int MS_CALLBACK file_new(bi)
BIO *bi;
{
    bi->init = 0;
    bi->num = 0;
    bi->ptr = NULL;
    return (1);
}

#endif /* NO_STDIO */
#endif /* HEADER_BSS_FILE_C */
