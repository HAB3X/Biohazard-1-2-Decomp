// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_pk_scan.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_pk.c).
   RSA_dup: a copy of an RSA object's values and extra record.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

/* Makes a full copy of an RSA key record: a new record with the same function table, a copy of its named values and,
   when it has one, a copy of its 12-byte extra area (three words, not yet named). Out: the copy, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_dup
#line 18

RSA *RSA_dup(RSA *r) {
    RSA *ret = 0;

    ret = RSA_new_meth(r->meth);
    if (ret == 0) {
        goto err;
    }

    if (!R_EITEMS_dup(ret->eitems, r->eitems, 18)) {
        goto err;
    }

    if (r->extra_buf != 0) {
        ret->extra_buf = (RSA_EXTRA *)R_malloc(12);
        if (ret->extra_buf == 0) {
            goto err;
        }
        ret->extra_buf->unk_00 = r->extra_buf->unk_00;
        ret->extra_buf->unk_04 = r->extra_buf->unk_04;
        ret->extra_buf->unk_08 = r->extra_buf->unk_08;
    }
    return ret;

err:
    if (ret != 0) {
        RSA_free(ret);
    }
    return 0;
}
