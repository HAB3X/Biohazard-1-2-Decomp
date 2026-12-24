// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00147B40.gcc_1.c */
/* NETHTTP.BIN: returns the locked-add callback.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147B40.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int (*D_00718604)();

/* Gives the registered safe-add function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/adx/obj_00147B40.gcc.c func_00147F78
void *R_locked_add_get_cb(void) {
    return D_00718604;
}
