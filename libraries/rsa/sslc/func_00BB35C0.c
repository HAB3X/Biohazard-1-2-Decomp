// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB35C0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   err_get_error_values: the oldest recorded error with its file, line and attached text; consume removes it from the
   ring. Derived from SSLeay / OpenSSL (notice below).
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Adapted from SSLeay 0.9.0b, crypto/err/err.c (get_error_values).
 * licence: ssleay (see THIRD_PARTY.md) */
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

/* the shared headers below still use these donor placeholders */
#define func_00BB37E8 ERR_get_state
#include "http/error_state.h"

extern char D_0071C1A0[];

extern char D_0071C1A8[];

/* Reads the oldest error on the list with its source place and extra text, and takes it off the list when asked.
   Out: its packed number, or 0 when the list is empty.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when part of the game's HTTPS link fails, to keep a note for a developer. Called by ERR_get_error and
   ERR_peek_error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB35C0.c func_00BB35C0
unsigned long err_get_error_values(int consume, char **file, int *line, char **data, int *flags) {
    ERR_STATE *state = ERR_get_state();
    unsigned long error;
    int index;
    /* An empty list: 0. */
    if (state->bottom == state->top) {
        return 0;
    }
    /* The oldest error sits one place past the bottom of the ring. When asked to take it off, move the bottom up to it
       and clear it. */
    index = (state->bottom + 1) % ERR_NUM_ERRORS;
    error = state->err_buffer[index];
    if (consume) {
        state->bottom = index;
        state->err_buffer[index] = 0;
    }
    /* Give its file and line when asked; "NA" and 0 when it has none. */
    if (file && line) {
        if (!state->err_file[index]) {
            *file = D_0071C1A0 /* "NA" */;
            *line = 0;
        } else {
            *file = state->err_file[index];
            *line = state->err_line[index];
        }
    }
    /* Give its extra text and that text's flags when asked; an empty text and 0 when it has none. */
    if (data) {
        if (!state->err_data[index]) {
            *data = D_0071C1A8 /* "" */;
            if (flags) {
                *flags = 0;
            }
        } else {
            *data = state->err_data[index];
            if (flags) {
                *flags = state->err_data_flags[index];
            }
        }
    }
    return error;
}
