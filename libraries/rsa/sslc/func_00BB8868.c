// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB8868.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_create: registers a new object from its dotted identifier and names, under a new numeric identifier.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8868.c.
   Words: object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate field;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other
   words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 a2d_ASN1_OBJECT(s32, s32, s32, s32);

extern void ERR_put_error(s32, s32, s32, s32, s32);

extern s32 OBJ_new_nid(s32);

M2C_UNK ASN1_OBJECT_free(s32);

s32 ASN1_OBJECT_create(s32, s32, s32, s32, s32);

s32 OBJ_add_object(s32);

s32 R_malloc(s32);

M2C_UNK R_free(s32);

/* Adds a method name from its dotted numbers, short name and long name. Out: 1 when added, or 0 with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by OBJ_create_objects.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB8868.c func_00BB8868
s32 OBJ_create(s32 oid, s32 shortName, s32 longName) {
    s32 written;
    s32 length;
    s32 buffer;
    s32 object;
    s32 result;

    /* Work out how many bytes the dotted numbers pack into, and get that much memory. */
    length = a2d_ASN1_OBJECT(0, 0, oid, -1);
    result = 0;
    if (length <= 0) {
        return 0;
    }
    buffer = R_malloc(length);
    if (buffer == 0) {
        /* Error report 8/100/100 (object names): out of memory. */
        ERR_put_error(8, 0x64, 0x64, 0, 0);
        return 0;
    }
    /* Pack the numbers, make a name record with the next free number, add it to the table, then free our copies (the
       table keeps its own). */
    written = a2d_ASN1_OBJECT(buffer, length, oid, -1);
    object = ASN1_OBJECT_create(OBJ_new_nid(1), buffer, written, shortName, longName);
    if (object != 0) {
        result = OBJ_add_object(object);
    }
    ASN1_OBJECT_free(object);
    R_free(buffer);
    return result;
}
