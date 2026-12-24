// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > bio > bio_acc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bio_acc.c).
   BIO accessors, which are macros in SSLeay and functions in SSL-C: the retry flags, the callback and the method's
   name and type.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* crypto/bio/bio_acc.c */

/* SSL-C: the BIO accessors, macros of bio.h in SSLeay, are functions here. */
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/crypto.h"
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/stack/stack_2.h"

/* Sets marks on a data channel. A data channel carries marks that tell its user why a read or write did not finish
   and whether to try again.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_flags
void BIO_set_flags(b, f) BIO *b;
int f;
{
    b->flags |= (f);
}

/* Gives a data channel's marks.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_flags
int BIO_get_flags(b)
BIO *b;
{
    return (b->flags);
}

/* Marks a data channel: stopped for a special reason, try again.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_special
void BIO_set_retry_special(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_IO_SPECIAL | BIO_FLAGS_SHOULD_RETRY);
}

/* Marks a data channel: a read did not finish, try again.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_read
void BIO_set_retry_read(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_READ | BIO_FLAGS_SHOULD_RETRY);
}

/* Marks a data channel: a write did not finish, try again.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_write
void BIO_set_retry_write(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_WRITE | BIO_FLAGS_SHOULD_RETRY);
}

/* Clears marks on a data channel.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_flags
void BIO_clear_flags(b, f) BIO *b;
int f;
{
    b->flags &= ~(f);
}

/* Clears a data channel's "try again" marks.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_retry_flags
void BIO_clear_retry_flags(b) BIO *b;
{
    b->flags &= ~(BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY);
}

/* Gives a data channel's "try again" marks.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_retry_flags
int BIO_get_retry_flags(b)
BIO *b;
{
    return (b->flags & (BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY));
}

/* Says whether a data channel is waiting to read before it can go on.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_read
int BIO_should_read(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_READ);
}

/* Says whether a data channel is waiting to write before it can go on.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_write
int BIO_should_write(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_WRITE);
}

/* Says whether a data channel stopped for a special reason (such as a connection still being made).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_io_special
int BIO_should_io_special(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_IO_SPECIAL);
}

/* Gives which of the three reasons (read, write, special) a data channel stopped for.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_retry_type
int BIO_retry_type(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_RWS);
}

/* Says whether the last read or write on a data channel should be tried again.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_retry
int BIO_should_retry(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_SHOULD_RETRY);
}

// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_bio_cb
void BIO_set_bio_cb(b, cb, arg) BIO *b;
long (*cb)();
char *arg;
{
    b->callback = cb;
    b->cb_arg = arg;
}

/* Gives the name of a data channel's kind.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_name
char *BIO_method_name(b)
BIO *b;
{
    return (b->method->name);
}

/* Gives the number of a data channel's kind.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_type
int BIO_method_type(b)
BIO *b;
{
    return (b->method->type);
}
