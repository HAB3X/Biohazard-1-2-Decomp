// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00190CA0.gcc.c */
/* NETHTTP.BIN: SSL-C's coding operations: a step with nothing to do, and the table of all of them.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_007184A8[];

/* The script step "label": a place a jump can go to; it does nothing when run. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA0
int op_label(void) {
    return 0;
}

/* Gives the full table of script steps.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
void *OP_all_funcs(void) {
    return D_007184A8;
}
