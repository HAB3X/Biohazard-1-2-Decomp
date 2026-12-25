// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB21B8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   DSA_verify: verifies through the verify method in RCOM's common data; -1 when there is none.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB21B8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); RSA, DSA, DH:
   key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides agree a shared key
   over an open line; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library
   part, b the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that
   part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BAD1A0 get_common_global
#define func_00BB3380 ERR_put_error
#include "http/signature_methods.h"

/* Checks a DSA signature against a fingerprint. DSA's functions are installed in the library's shared settings so
   that a build can leave DSA out; this one calls the installed function. Out: its answer, or -1 with an error noted
   when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing calls it by name; it sits in a table
   of functions (in obj_001530E0.gcc_6.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB21B8.c func_00BB21B8
s32 DSA_verify(s32 type, const u8 *digest, u32 length, const u8 *signature, u32 size, void *key) {
    PalVerifyMethod method = get_common_global()->verify;
    if (!method) {
        /* Error report 10/108/14 (DSA keys): not supported in this build. */
        ERR_put_error(10, 108, 14, 0, 0);
        return -1;
    }
    return method(type, digest, length, signature, size, key);
}
