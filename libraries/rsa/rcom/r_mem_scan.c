// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_mem_scan.c */
/* From open-bn (MatteoTurri/open-bn, MIT; LICENSES/borrowed-openbn.txt): ref/rcom-1.1.0/r_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_mem.c).
   No function: only what r_mem.c declares remains here; its functions are in the sibling files. */

#include "rcom/r_com.h"
#include <stdlib.h>
