// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > bio_set.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library: BIO set-up, whose registry of extra data is in the libraries'
   global data.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "nethttp/sslc/common_global.h"

char *R_malloc(unsigned int num);

/* Sets a data-channel record up for a given kind of channel: clears it, counts one user, and calls the kind's "make"
   routine. (A "BIO" is the library's general data channel: a file, a network line or memory, all used the same way.)
   BIO_new uses it. Out: 1, or 0 on failure.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_lib.c BIO_set
int BIO_set(BIO *bio, BIO_METHOD *method) {
    STACK *ex_meth = get_common_global()->bio_ex_meth;

    bio->method = method;
    bio->callback = NULL;
    bio->cb_arg = NULL;
    bio->init = 0;
    bio->shutdown = 1;
    bio->flags = 0;
    bio->retry_reason = 0;
    bio->num = 0;
    bio->ptr = NULL;
    bio->prev_bio = NULL;
    bio->next_bio = NULL;
    bio->references = 1;
    bio->num_read = 0L;
    bio->num_write = 0L;
    if ((bio->ex_data = (CRYPTO_EX_DATA *)R_malloc(sizeof(CRYPTO_EX_DATA))) == NULL) {
        return 0;
    }
    CRYPTO_new_ex_data(ex_meth, (char *)bio, bio->ex_data);
    if (method->create != NULL) {
        if (!method->create(bio)) {
            return 0;
        }
    }
    return 1;
}
