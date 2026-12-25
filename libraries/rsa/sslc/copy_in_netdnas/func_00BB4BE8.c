// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BB4BE8.c */
/* netdnas: looks up a digest by its numeric object identifier, through its short name.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Address names (func_...) of the functions this file calls, as the shared headers spell them; each line ties one
   to this copy's address, and its comment gives the library's likely name. */
#define func_00BB4AD0 func_006E4FB8 /* EVP_OBJ_get_digestbyname */
#define func_00BB8220 func_006E8210 /* OBJ_nid2sn */

#include "http/algorithm_lookup.h"

/* Likely library name: EVP_OBJ_get_digestbynid. The secure web program has the same code under that name; this copy
   keeps its address as its name, because that name is already taken. */
/* Finds a fingerprint method (such as MD5 or SHA-1) by its number: turns the number into the method's short name
   (func_006E8210, OBJ_nid2sn), then looks that name up in the table of fingerprint methods (func_006E4FB8, this copy's
   EVP_OBJ_get_digestbyname). Out: the method, or nothing when the number is unknown.
   Code: the return type says scrambling method (EVP_CIPHER) because the shared header declares it so; the record found
   is a fingerprint method.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB4BE8.c func_00BB4BE8
const EVP_CIPHER *func_006E5088(int nid) {
    return func_006E4FB8(func_006E8210(nid));
}
