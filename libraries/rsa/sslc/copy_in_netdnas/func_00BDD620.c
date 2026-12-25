// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BDD620.c */
/* netdnas: takes another reference to a store object's certificate.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern void func_00712118(X509 *x); /* likely X509_up_ref */

/* Counts one more user of what a certificate store's entry holds, when the entry holds a certificate (kind 1); other
   kinds of entry are left alone. Its twin in the next file frees the same way; the two are separate copies of the
   same code shape.
   Likely library name: X509_OBJECT_up_ref_count. The secure web program has the same code under that name; this copy
   keeps its address as its name, because that name is already taken.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD620.c func_00BDD620
void func_0070CD30(X509_OBJECT *object) {
    if (object->type == 1) {
        func_00712118(object->data.x509);
    }
}
