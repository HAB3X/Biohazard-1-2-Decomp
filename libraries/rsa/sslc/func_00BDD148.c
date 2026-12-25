// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD148.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   X509_NAME_ENTRY_get_oid_buf: prints the identifier of a name entry into a buffer; null when it cannot.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

typedef struct {
    u8 reserved00[4];
    void *object;
} NameEntry;

extern s32 i2t_ASN1_OBJECT_ex(char *dest, s32 size, void *object);

/* Writes which part of a name an entry is, as dotted numbers, into the caller's memory. Out: that memory, or 0 on
   failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by print_name_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD148.c func_00BDD148
char *X509_NAME_ENTRY_get_oid_buf(NameEntry *entry, char *dest, s32 size) {
    dest[0] = 0;
    return i2t_ASN1_OBJECT_ex(dest, size, entry->object) > 0 ? dest : 0;
}
