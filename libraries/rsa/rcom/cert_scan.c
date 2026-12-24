// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > cert_scan.c */
/* From open-bn (MatteoTurri/open-bn, MIT; LICENSES/borrowed-openbn.txt): ref/rcom-1.1.0/cert.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert.c).
   No function: only what cert.c declares remains here; its functions are in the sibling files. */

#include <stdio.h>
#include <string.h>
#include "ssl/crypto/err/err_2.h"
#include "rcom/sslcert_2.h"
