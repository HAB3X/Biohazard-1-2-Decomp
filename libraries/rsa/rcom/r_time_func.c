// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_time_func.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time_func.c).
   R_time_size: a time object's size in bytes.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

#include "rcom/r_com.h"

// src: OPENBN ref/rcom-1.1.0/r_time_func.c R_time_size
int R_time_size(void) {
    return 12;
}
