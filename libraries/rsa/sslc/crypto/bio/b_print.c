// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > bio > b_print.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (b_print.c).
   BIO_printf: formats into a static 1024 byte buffer and writes it to a BIO.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - holding area (buffer): memory that gathers data before it is passed on; a holding channel is a channel that keeps
     one.
   - list (stack): a growing list of entries.
   - @bug: a mistake in the original code, kept because the game has it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* Stolen from tjh's ssl/ssl_trc.c stuff. */

/* crypto/bio/b_print.c */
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

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#define R_DIAG_count D_00715370
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"

extern int R_DIAG_count;

extern char D_0071B3A8[];

/* match: the lock call passes the source file's name (__FILE__), for error notes; the game's own copy of that text
   is used, so the bytes match. */
#undef __FILE__
#define __FILE__ D_0071B3A8

/* Writes text to a data channel, filling in values the way C's printf does (a pattern such as "%d items" with the
   numbers to put in). The text is first built in a shared holding area of 1024 bytes. Out: the number of bytes
   written.
   @bug: the text is built with no check against the area's size, so text longer than 1024 bytes would spill over
   the memory after it. SSLeay does the same.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/b_print.c BIO_printf
int BIO_printf(BIO *bio, ...) {
    VAR_BDEFN(args, BIO *, bio);
    char *format;
    int ret;
    MS_STATIC char hugebuf[1024]; /* the holding area: 1024 bytes (SSLeay's note here said 10k, from a larger copy) */
    char diagbuf[16];

    /* SSL-C adds a check here of how deep the calls go (RSA's debug tools read it); it changes nothing else. */
    diagbuf[0] = '\0';
    R_DIAG_check_stack((unsigned int)diagbuf, __FILE__, 26, ++R_DIAG_count);

    VAR_INIT(args, BIO *, bio);
    VAR_ARG(args, char *, format);

    hugebuf[0] = '\0';

/* no-one uses _doprnt anymore and it appears to be broken under SunOS 4.1.4 */
#if 0 && defined(sun) && !defined(VAR_ANSI) /**/
    _doprnt(hugebuf,format,args);
#else /* !sun */
    vsprintf(hugebuf, format, args);
#endif /* sun */

    ret = BIO_write(bio, hugebuf, strlen(hugebuf));

    VAR_END(args);
    return (ret);
}
