// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa.c */
/* From open-bn (MatteoTurri/open-bn, MIT; LICENSES/borrowed-openbn.txt): ref/rcom-1.1.0/pk_rsa.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa.c).
   No function: only what pk_rsa.c declares remains here; its functions are in the sibling files. */

#include "rcom/bn_me.h"
#include "rcom/pk_rsa_impl.h"
