// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAC8E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   SSLCERT_STORE_set_verify_cb: the provider's function in slot 39; returns 0 without one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC8E0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204B4[];

/* Sets the function a store calls at each step of checking a chain. The secure-connection layer does all its
   certificate work through a table of installed functions, so the certificate code can be swapped; this one calls
   the table's entry for the job. Out: the entry's answer, or 0 when none is installed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAC8E0.c func_00BAC8E0
s32 SSLCERT_STORE_set_verify_cb(void *context, s32 value) {
    typedef s32 (*SetValue)(void *, s32);
    SetValue operation = (SetValue)D_007204B4[0];
    if (!operation) {
        return 0;
    }
    return operation(context, value);
}
