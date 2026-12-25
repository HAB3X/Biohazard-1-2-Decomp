// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > dh > dh_meth_new.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dh_meth_new.c).
   DH_new_meth: a Diffie-Hellman object with its PK context, value list and random generator.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/dh/dh.h"
#include "rcom/r_rand.h"

/* Makes an empty Diffie-Hellman key record (24 bytes) that works through a given function table (`meth`). It gives the
   record a key work area (where the sums are done) and a list of named values, puts the library's default
   random-number source in that list, and counts one user. Out: the record, or 0 with an error noted (no table given,
   or no memory).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_meth_new.c DH_new_meth
#line 16

DH *DH_new_meth(PK_METH *meth) {
    DH *ret;
    DH *result;

    ret = 0;
    result = 0;

    if (meth == 0) {
        ERR_PUT_error(5, 105, 14, __FILE__, __LINE__);
        return 0;
    } else if ((ret = (DH *)R_malloc(24)) == 0) {
        ERR_PUT_error(5, 105, 33, __FILE__, __LINE__);
        return 0;
    }

    memset(ret, 0, 24);
    ret->meth = meth;

    if ((ret->pk_ctx = PK_CTX_new()) == 0) {
        goto cleanup;
    }
    if ((ret->eitems = R_EITEMS_new()) == 0) {
        goto cleanup;
    }
    ret->references = 1;
    R_EITEMS_add(ret->eitems, 1, 2, 0, (int)R_rand_get_default(), 0, 0);
    result = ret;
    ret = 0;

cleanup:
    if (ret != 0) {
        if (ret->pk_ctx != 0) {
            PK_CTX_free(ret->pk_ctx);
        }
        if (ret->eitems != 0) {
            R_EITEMS_free(ret->eitems);
        }
        R_free(ret);
    }
    return result;
}
