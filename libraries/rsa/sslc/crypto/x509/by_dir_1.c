// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > x509 > by_dir_1.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (by_dir.c).
   X509_LOOKUP_file: the file lookup method.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* crypto/x509/by_dir.c */
/* Copyright (C) 1995-1998 Eric Young (eay@cryptsoft.com)
 * All rights reserved.
 * See crypto/README for full SSLeay licensing terms.
 */

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#include <stdio.h>
#include <time.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/lhash/lhash_2.h"
#include "ssl/crypto/x509/x509_2.h"

extern X509_LOOKUP_METHOD D_00715478;

/* Gives the function table of the file look-up: the way a store of trusted certificates loads them from one file.
   SSL-C put it where SSLeay's by_dir.c has X509_LOOKUP_hash_dir, so the src tag below names that place. Out: the
   table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/x509/by_dir.c X509_LOOKUP_hash_dir
X509_LOOKUP_METHOD *X509_LOOKUP_file() {
    return (&D_00715478);
}
