// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0418.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). It comes from SSLeay 0.9.0b, the
   free library SSL-C grew out of (notice below). A lock lets only one job at a time use something shared; each lock has
   a number, the 27 the library has built in first.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Adapted from SSLeay 0.9.0b, crypto/cryptlib.c (CRYPTO_get_new_lockid).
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
#define D_00C3F1BC app_locks
#define D_00C4C108 D_0071D598
#define func_00BC03B0 r_lock_get_name_unsafe
#define func_00BC05D8 R_lock_num
#define func_00BC0748 R_lock_ctrl
#define func_00BC0A88 R_free
#define func_00BD9A70 sk_new
#define func_00BD9E98 sk_push
#include "http/lock_names.h"

extern int strcmp(const char *left, const char *right);

extern char *BUF_strdup(const char *name);

/* Gives the lock number for a named purpose. A name already on the list of extra locks gives back its number again; a
   new name is added to the list (made on first use), and its number follows the 27 built-in ones. The list is changed
   with the library's own lock held. Out: the lock number, or 0 when memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0418.c func_00BC0418
int R_lockid_new(char *name) {
    int count = R_lock_num();
    char *entry;
    int i;
    R_lock_ctrl(CRYPTO_LOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598, 116);
    if (name) {
        for (i = 0; i < count; i++) {
            entry = r_lock_get_name_unsafe(i);
            if (entry && strcmp(entry, name) == 0) {
                goto done;
            }
        }
    }
    if (!app_locks && !(app_locks = sk_new(0))) {
        i = 0;
        goto done;
    }
    entry = BUF_strdup(name);
    if (!entry) {
        i = 0;
        goto done;
    }
    i = sk_push(app_locks, entry);
    if (!i) {
        R_free(entry);
    } else {
        i += PAL_BUILTIN_LOCKS - 1;
    }
done:
    R_lock_ctrl(CRYPTO_UNLOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598, 165);
    return i;
}
