// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_rand_def.c). */
#define g_rrandDefault D_00718698
#define g_rrandDefaultNeedsInit D_007186AC
/*
 * R_rand_get_default and the default generator object.
 */

#include "openbn/rcom-1.1.0/r_rand.h"

#include <string.h>

extern RRandMeth g_rrandDefault;
extern int g_rrandDefaultNeedsInit;

/* The flag means "to initialize": the first call builds the default generator from
 * R_rand_meth_sha1 and clears the flag. */
// src: OPENBN ref/rcom-1.1.0/r_rand_def.c R_rand_get_default
RRandMeth *R_rand_get_default(void) {
    if (g_rrandDefaultNeedsInit != 0) {
        memcpy(&g_rrandDefault, R_rand_meth_sha1(0), 20);
        g_rrandDefaultNeedsInit = 0;
    }
    return &g_rrandDefault;
}
