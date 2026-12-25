// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE778_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   X509_NAME_get_index_by_NID: the next name entry of a type after lastpos; -2 for an unknown identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE778.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field. Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

s32 OBJ_nid2obj(s32);

s32 X509_NAME_get_index_by_OBJ(s32, s32, s32);

/* Finds the part of a certificate name with a given number (such as the common name), searching after a given place.
   Out: its place; -1 when there is none; -2 for an unknown number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE778.c func_00BDE778
s32 X509_NAME_get_index_by_NID(s32 name, s32 nid, s32 lastPosition) {
    s32 object;

    object = OBJ_nid2obj(nid);
    if (object == 0) {
        return -2;
    }
    return X509_NAME_get_index_by_OBJ(name, object, lastPosition);
}
