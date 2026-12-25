// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD600.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   crypto_sslc_ecdh_key_exch_phase_1: ECDH is a stub here; fills 128 bytes of output with zeros.
   Words: RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two
   sides agree a shared key over an open line. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *memset(void *dst, s32 value, u32 length);

/* Stand-in first half for a key-agreement method this build leaves out: writes 128 zero bytes. Out: 0, or 10001
   when the clearing hands back no address (only when out is 0).
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD600.c func_00BAD600
s32 crypto_sslc_ecdh_key_exch_phase_1(void *context, void *out, u32 *outSize) {
    if (!memset(out, 0, 128)) {
        return 10001;
    }
    *outSize = 128;
    return 0;
}
