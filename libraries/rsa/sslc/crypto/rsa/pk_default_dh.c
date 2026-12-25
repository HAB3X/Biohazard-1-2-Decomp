// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > pk_default_dh.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pk_default_dh.c).
   DH_new and DH_set_default_meth: new objects take the method the installed hook returns.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The code keeps the address names (func_...) of the decomp it came from; each line below turns one into the
   library's own name. */
#define dh_default_meth_hook D_00716780
#include <stdio.h>
#include "rcom/pk_int.h"
#include "ssl/crypto/dh/dh.h"

extern PK_METH *(*dh_default_meth_hook)(void);

/* Makes an empty Diffie-Hellman key record with the default function table, which it asks the installed supplier
   for (see DH_set_default_meth). Out: the record, or 0.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_new
DH *DH_new(void) {
    return DH_new_meth((*dh_default_meth_hook)());
}

/* Installs the supplier: the function DH_new calls to get the default Diffie-Hellman function table.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_set_default_meth
void DH_set_default_meth(PK_METH *(*fn)(void)) {
    dh_default_meth_hook = fn;
}
