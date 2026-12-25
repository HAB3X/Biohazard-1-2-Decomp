// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAB640.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAB640.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* a name entry and what its object and value hold, and the two descriptions this fills */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 length;
    /* 0x08 */ s32 data;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
} EntryPart;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ EntryPart *object;
    /* 0x08 */ EntryPart *value;
} Entry;

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s64 length;
    /* 0x10 */ s32 data;
} EntryInfo;

/* Gives the two halves of one part of a certificate name: which part it is, and its text. It never checks that the part
   is there. Out: 1 when either description was asked for, 0 when both were left out.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in func_00BAB748.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAB640.c func_00BAB640
s32 sslcert_name_entry_get_info(void *entry, void *objectInfo, void *valueInfo) {
    s32 found;

    found = 0;
    if (objectInfo != NULL) {
        found = 1;
        ((EntryInfo *)objectInfo)->type = 6;
        ((EntryInfo *)objectInfo)->data = (s32)((Entry *)entry)->object->unk_10;
        ((EntryInfo *)objectInfo)->length = (s64)((Entry *)entry)->object->unk_0C;
    }
    if (valueInfo != NULL) {
        found = 1;
        ((EntryInfo *)valueInfo)->type = (s32)((Entry *)entry)->value->length;
        ((EntryInfo *)valueInfo)->data = (s32)((Entry *)entry)->value->data;
        ((EntryInfo *)valueInfo)->length = (s64)(u32)((Entry *)entry)->value->unk_00;
    }
    return found;
}
