// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > rsa_pk.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_pk.c).
   RSA_flags and rsa_get_pk_ctx, which creates the object's PK context on first use under a lock.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - working record (CTX): the record that holds one job in progress, such as a fingerprint sum or a scrambling, between
     calls.
   - lock: a mark that stops two jobs changing the same record at once.
   - RSA, DSA: the two kinds of key pair the library signs and scrambles with.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define RSA_PK_FILE "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c"
#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "rcom/r_eitems.h"
#include "rcom/pk_int.h"
#include "ssl/crypto/rsa/rsa_2.h"
#include "rcom/rsa_int.h"

/* In SSL-C an RSA key record keeps its numbers in a list of named values and its functions in a function table; the
   key work area (where the sums are done) is made on first use, while holding the lock. */
/* Gives an RSA key record's option marks (single bits that switch its options), all as one number; 0 for no record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_flags
int RSA_flags(RSA *r) {
    return (r != 0) ? r->flags : 0;
}

/* Gives the key work area an RSA key does its sums through, making it on first use. Making it holds the RSA records'
   lock and looks a second time inside it, because another job may have made it while this one waited. Out: the work
   area, or 0 when it cannot be made.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c rsa_get_pk_ctx
void *rsa_get_pk_ctx(RSA *rsa) {
    void *ctx = 0;

    if (rsa->pk_ctx == 0) {
        R_lock_ctrl(9, 9, RSA_PK_FILE, 850);

        if (rsa->pk_ctx != 0) {
            ctx = rsa->pk_ctx;
        } else {
            ctx = PK_CTX_new();
            if (ctx == 0)
                ;
            else if (PK_CTX_set(ctx, rsa->meth, rsa->eitems, 0, 0) != 0) {
                PK_CTX_free(ctx);
                ctx = 0;
            } else {
                rsa->pk_ctx = ctx;
            }
        }

        R_lock_ctrl(10, 9, RSA_PK_FILE, 871);
    } else {
        ctx = rsa->pk_ctx;
    }
    return ctx;
}
