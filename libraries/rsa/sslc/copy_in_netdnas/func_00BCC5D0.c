// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BCC5D0.c */
/* netdnas: installs a copy of the temporary Diffie-Hellman parameters, with a new key, in the given slot.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - Diffie-Hellman (DH): a way for two sides to agree a shared secret number over an open line.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "ssl/netdnas_sslc.h"

extern SslcDh *func_006E2280(SslcDh *dh); /* DH_params_dup */
extern s32 func_006E2160(SslcDh *dh);     /* DH_generate_key */

/* Gives a connection's Diffie-Hellman key place (`slot`) its own copy of a key, with a new secret number made for it;
   any key the place held before is freed. Out: 1, or 0 with an error noted (the library's numbers for "secure
   connection part, set_dh, Diffie-Hellman failed": 20, 214, 0x805) when the copy or the secret cannot be made.
   Likely library name: set_dh. The secure web program has the same code under that name; this copy keeps its address as
   its name, because that name is already taken.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC5D0.c func_00BCC5D0
s32 func_006FC588(SslcDh **slot, SslcDh *key) {
    SslcDh *copy = func_006E2280(key);

    if (!copy || !func_006E2160(copy)) {
        func_006E3848(20, 214, 0x805, 0, 0);
        return 0;
    }
    if (*slot) {
        func_006E1EF0(*slot);
    }
    *slot = copy;
    return 1;
}
