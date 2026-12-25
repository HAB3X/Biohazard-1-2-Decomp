// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_obj_new.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj_new.c).
   RSA_new_meth: allocates an RSA object for a method, with its value list.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - #line lines: they set the source line number the error notes carry; the game's code holds those numbers, so they
     must stay.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "nethttp/sslc-2.1.0/crypto/rsa/rsa.h"
#include "rcom/rsa_int.h"
#include "rcom/r_rand.h"

/* Makes an empty RSA key record (28 bytes) that works through a given function table (`meth`), with one user. Its
   list of named values starts with two entries: the library's default random-number source (part 2) and an empty
   part 3. Out: the record, or 0 with an error noted (no table given, or no memory).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj_new.c RSA_new_meth
#line 15

RSA *RSA_new_meth(PK_METH *meth) {
    RSA *ret;
    RSA *result;
    void *eitems;
    void *rnd;

    ret = 0;
    result = 0;

    if (meth == 0) {
#line 175 /* the line number is part of the binary */
        ERR_PUT_error(4, 107, 14, __FILE__, __LINE__);
        return 0;
    } else if ((ret = (RSA *)R_malloc(28)) == 0) {
#line 182 /* the line number is part of the binary */
        ERR_PUT_error(4, 107, 33, __FILE__, __LINE__);
        return 0;
    }

    memset(ret, 0, 28);
    ret->references = 1;
    ret->meth = meth;
    ret->pk_ctx = 0;
    ret->extra_buf = 0;

    if ((ret->eitems = R_EITEMS_new()) == 0) {
        goto err;
    }

    ret->references = 1;
    R_EITEMS_add(ret->eitems, 1, 2, 0, (int)R_rand_get_default(), 0, 0);
    R_EITEMS_add(ret->eitems, 1, 3, 0, 0, 0, 0);
    result = ret;
    ret = 0;
err:
    if (ret != 0) {
        if (ret->eitems != 0) {
            R_EITEMS_free(ret->eitems);
        }
        R_free(ret);
    }
    return result;
}
