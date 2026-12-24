// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > r_diag.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (r_diag.c). The stack diagnostics of RCOM (R_DIAG_*):
   the lowest stack address seen, and where it was seen.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_low_water_mark D_007186B0
#define g_stack_datum D_007186B4
#include <stdio.h>
#include "ssl/crypto/bio/bio.h"
#include "rcom/r_com.h"

extern unsigned int g_low_water_mark;

extern unsigned int g_stack_datum;

/* Sets the reference point for the developers' stack-depth check. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_diag.c R_DIAG_set_stack_datum
int R_DIAG_set_stack_datum(unsigned int datum) {
    g_stack_datum = datum;
    g_low_water_mark = datum;
    return 0;
}

/* Gives the reference point of the developers' stack-depth check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_diag.c R_DIAG_get_stack_datum
int R_DIAG_get_stack_datum(void) {
    return g_stack_datum;
}

extern char D_0071D5F8[];

/* Prints the deepest stack use recorded, and where it happened, for developers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_diag.c R_DIAG_print_stack_depth
int R_DIAG_print_stack_depth(void *bio) {
    int ret = 0;
    char *file;
    int line;
    int hit;
    int depth;

    ret = R_DIAG_get_stack_low_water_mark(&depth, &file, &line, &hit);
    if (ret != 0) {
        return ret;
    }

    BIO_printf(bio, D_0071D5F8 /* "Peek stack usage = %d bytes [%s:%d, Hit#%d]\n" */, depth, file, line, hit);
    return ret;
}
