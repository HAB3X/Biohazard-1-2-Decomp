// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: EVP_read_pw_string.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB43C0.c. */

/* the donor headers' and sources' names for these */
#define func_00BAF0D0 passwd_read_pw_string
#include "pes6/https/evp_prompt.h"

// src: PES6 src/overlays/https/func_00BB43C0.c func_00BB43C0
int EVP_read_pw_string(char *buffer, int size, char *prompt, int verify) {
    if (!prompt && D_007206A8[0]) {
        prompt = D_007206A8;
    }
    return func_00BAF0D0(buffer, size, prompt, verify);
}
