// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > time_mi_import_scan.c */
/* From open-bn (MatteoTurri/open-bn, MIT; LICENSES/borrowed-openbn.txt): ref/rcom-1.1.0/time_mi_import.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (time_mi_import.c).
   No function: only what time_mi_import.c declares remains here; its functions are in the sibling files. */

#include <ctype.h>
#include <stdio.h>
#include "nethttp/sslc-2.1.0/crypto/bn/bn.h"
#include "nethttp/rcom-1.1.0/time_mi.h"
