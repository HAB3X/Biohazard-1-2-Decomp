// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > bio > bio_acc.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (bio_acc.c).
   BIO accessors, which are macros in SSLeay and functions in SSL-C: the retry flags, the callback and the method's
   name and type.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - data channel (BIO): the library's way of reading and writing: a file, a memory area or a network connection all
     look the same through it. Channels can be chained, each passing data on to the next.
   - watcher function (callback): a function handed in by the caller for the library to call at certain steps.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* crypto/bio/bio_acc.c */

/* SSL-C: the BIO accessors, macros of bio.h in SSLeay, are functions here. */
#include <stdio.h>
#include <errno.h>
#include "ssl/crypto/crypto.h"
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bio/bio.h"
#include "ssl/crypto/stack/stack_2.h"

/* Sets marks on a data channel (`f` holds the marks to add). A data channel carries marks (single bits of one
   number) that tell its user why a read or write did not finish and whether to try again.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_flags
void BIO_set_flags(b, f) BIO *b;
int f;
{
    b->flags |= (f);
}

/* Gives a data channel's marks (see BIO_set_flags just above), all of them as one number.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_flags
int BIO_get_flags(b)
BIO *b;
{
    return (b->flags);
}

/* Marks a data channel: stopped for a special reason (neither a read nor a write, such as a connection still being
   made), try again.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_special
void BIO_set_retry_special(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_IO_SPECIAL | BIO_FLAGS_SHOULD_RETRY);
}

/* Marks a data channel: a read did not finish, try again.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_read
void BIO_set_retry_read(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_READ | BIO_FLAGS_SHOULD_RETRY);
}

/* Marks a data channel: a write did not finish, try again.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_retry_write
void BIO_set_retry_write(b) BIO *b;
{
    b->flags |= (BIO_FLAGS_WRITE | BIO_FLAGS_SHOULD_RETRY);
}

/* Clears the marks `f` holds on a data channel.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_flags
void BIO_clear_flags(b, f) BIO *b;
int f;
{
    b->flags &= ~(f);
}

/* Clears a data channel's "try again" mark and the three reason marks with it (read, write, special).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_clear_retry_flags
void BIO_clear_retry_flags(b) BIO *b;
{
    b->flags &= ~(BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY);
}

/* Gives a data channel's "try again" mark and its three reason marks (read, write, special); 0 when none is set.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_get_retry_flags
int BIO_get_retry_flags(b)
BIO *b;
{
    return (b->flags & (BIO_FLAGS_RWS | BIO_FLAGS_SHOULD_RETRY));
}

/* Says whether a data channel is waiting to read before it can go on.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_read
int BIO_should_read(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_READ);
}

/* Says whether a data channel is waiting to write before it can go on.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_write
int BIO_should_write(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_WRITE);
}

/* Says whether a data channel stopped for a special reason (such as a connection still being made).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_io_special
int BIO_should_io_special(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_IO_SPECIAL);
}

/* Gives which of the three reasons (read, write, special) a data channel stopped for.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_retry_type
int BIO_retry_type(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_RWS);
}

/* Says whether the last read or write on a data channel should be tried again.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_should_retry
int BIO_should_retry(a)
BIO *a;
{
    return (a->flags & BIO_FLAGS_SHOULD_RETRY);
}

/* Gives a data channel a watcher function (`cb`) and a value to hand it each time (`arg`); the channel calls the
   watcher before and after each read, write and request.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_set_bio_cb
void BIO_set_bio_cb(b, cb, arg) BIO *b;
long (*cb)();
char *arg;
{
    b->callback = cb;
    b->cb_arg = arg;
}

/* Gives the name of a data channel's kind, from its function table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_name
char *BIO_method_name(b)
BIO *b;
{
    return (b->method->name);
}

/* Gives the number of a data channel's kind, from its function table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/bio/bio_acc.c BIO_method_type
int BIO_method_type(b)
BIO *b;
{
    return (b->method->type);
}
