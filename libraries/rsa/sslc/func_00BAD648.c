// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD648.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   crypto_sslc_ecdh_key_exch_phase_2: ECDH is a stub here; fills 256 bytes of output with zeros.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *memset(void *dst, s32 value, u32 length);

/* Stand-in second half for a key-agreement method this build leaves out: writes 256 zero bytes. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD648.c func_00BAD648
s32 crypto_sslc_ecdh_key_exch_phase_2(void *context, const void *input, u32 length, void *out, u32 *outSize) {
    if (!memset(out, 0, 256)) {
        return 10001;
    }
    *outSize = 256;
    return 0;
}
