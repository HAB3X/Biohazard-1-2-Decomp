// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_rand.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_rand.c). The random generator objects of RCOM
   (R_rand_*): a 20-byte object of three methods (bytes, seed, ctrl), a state and flags. ctrl commands: 1 init, 2
   cleanup, 3 entropy count, 16 add entropy.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_rand.h"
#include "rcom/r_com.h"
#include <string.h>

/* Replaces the library's usual source of random bytes with a given one. (A source of random bytes is a small record of
   three routines: make bytes, stir in seed bytes, and control.) SSL_library_init calls it when secure connections are
   first set up. Out: 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_set_default
int R_rand_set_default(RRandMeth *meth) {
    RRandMeth *old = R_rand_get_default();
    R_rand_free(old);
    memcpy(old, meth, 20);
    return 0;
}

/* Stirs seed bytes (bytes that start the random series off) into a source of random bytes. Out: its answer, or -1 when
   there is no source.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_seed
int R_rand_seed(RRandMeth *rand, void *data, unsigned int len) {
    if (rand == 0 || rand->seedFn == 0) {
        return -1;
    } else {
        return rand->seedFn(rand, data, len);
    }
}

/* Fills memory with bytes from a source of random bytes. The RSA filling routines use it. Out: its answer, or -1 when
   there is no source.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_bytes
int R_rand_bytes(RRandMeth *rand, void *buf, unsigned int len) {
    if (rand == 0 || rand->bytesFn == 0) {
        return -1;
    } else {
        return rand->bytesFn(rand, buf, len);
    }
}

/* Shuts a source of random bytes down through its own control routine.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_free
#line 72

void R_rand_free(RRandMeth *rand) {
    if (rand == 0) {
        return;
    }
    if (rand->ctrlFn != 0) {
        rand->ctrlFn(rand, 2, rand);
    }
    if (rand->flags & 1) {
        R_free(rand);
    }
}

/* Tells a source of random bytes how much real unpredictability was just stirred in. Out: the source's answer, or 0
   when there is no source or it has no control routine.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_rand.c R_rand_add_entropy
int R_rand_add_entropy(RRandMeth *rand, int source) {
    if (rand == 0 || rand->ctrlFn == 0) {
        return 0;
    }
    return rand->ctrlFn(rand, 16, &source);
}
