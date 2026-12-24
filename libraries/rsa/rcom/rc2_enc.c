// cc: ee-gcc2.9-991111+as210 -O0 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > rc2_enc.c */
/* From open-bn (MatteoTurri/open-bn, MIT; LICENSES/borrowed-openbn.txt): ref/rcom-1.1.0/rc2_enc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (rc2_enc.c).
   No function: only what rc2_enc.c declares remains here; its functions are in the sibling files. */

/*
 * RC2 in CBC mode and its two block functions.
 */
#include "nethttp/sslc-2.1.0/crypto/rc2/rc2.h"
#include "ssl/crypto/rc2/rc2_locl.h"
