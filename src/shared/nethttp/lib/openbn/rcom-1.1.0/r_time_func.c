// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_time_func.c). */
/*
 * R_time_size, R_time, R_time_get_func and R_time_set_func.
 */

#include "openbn/rcom-1.1.0/r_com.h"

// src: OPENBN ref/rcom-1.1.0/r_time_func.c R_time_size
int R_time_size(void) {
    return 12;
}
