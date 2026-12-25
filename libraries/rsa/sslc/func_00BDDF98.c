// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDDF98.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDDF98.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

/* an ASN.1 string, as far as this reaches it */
typedef struct {
    /* 0x00 */ s32 length;
    /* 0x04 */ s32 type;
    /* 0x08 */ s32 data;
} Asn1Str;

M2C_UNK R_time(s32);

extern s32 R_time_new(void);

M2C_UNK R_time_free(s32);

s32 R_time_cmp(s32, s32);

M2C_UNK R_time_import(s32, s32, M2C_UNK, s32);

/* Compares a certificate date with the clock. Out: less than 0 when the date has passed, more than 0 when it is
   still to come, 0 when the date cannot be read.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by internal_verify.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDDF98.c func_00BDDF98
s32 X509_cmp_current_time(void *asn1Time) {
    s32 result;
    s32 when;
    s32 now;

    now = R_time_new();
    when = R_time_new();
    R_time(now);
    if (((Asn1Str *)asn1Time)->type == 0x17) {
        R_time_import(((Asn1Str *)asn1Time)->data, ((Asn1Str *)asn1Time)->length, 1, when);
    }
    result = R_time_cmp(when, now);
    R_time_free(when);
    R_time_free(now);
    return result;
}
