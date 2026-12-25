// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAC678.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLCERT_NAME_ENTRY_get_info: reads one name entry through provider slot 26 and hands back the type, bytes and
   length of its object and value; each output may be null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission):
   src/overlays/https/func_00BAC678.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function,
   c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number); provider
   (slot N): the table of certificate functions SSLCERT_normal_setup installs, one numbered slot per job. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/certificate_entry.h"

extern RcomApiFunction D_0072049C[];

/* Gives the kind, bytes and length of both halves of one part of a certificate name (which part it is, and its
   text). The secure-connection layer does all its certificate work through a table of installed functions, so the
   certificate code can be swapped; this one calls the table's entry for the job. Out: the entry's answer, or 0 when
   none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAC678.c func_00BAC678
s32 SSLCERT_NAME_ENTRY_get_info(X509_NAME_ENTRY *entry, s32 *objectType, const u8 **objectData, s64 *objectLength,
                                s32 *valueType, const u8 **valueData, s64 *valueLength) {
    typedef s32 (*ReadEntry)(X509_NAME_ENTRY *, RcomEntryField *, RcomEntryField *);
    ReadEntry readEntry = (ReadEntry)D_0072049C[0];
    RcomEntryField object, value;
    s32 status;

    /* No function installed for the job: report it and give 0. */
    if (!readEntry) {
        /* No function installed: error report 26/123/14 (the certificate table, this function, not supported). */
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x7b);
        return 0;
    }
    /* Ask the installed function for both halves. When it answers 1, copy out each piece the caller asked for (a caller
       passes 0 for a piece it does not want). */
    status = readEntry(entry, &object, &value);
    if (status == 1) {
        if (objectType) {
            *objectType = object.type;
        }
        if (objectData) {
            *objectData = object.data;
        }
        if (objectLength) {
            *objectLength = object.length;
        }
        if (valueType) {
            *valueType = value.type;
        }
        if (valueData) {
            *valueData = value.data;
        }
        if (valueLength) {
            *valueLength = value.length;
        }
    }
    return status;
}
