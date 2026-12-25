// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00190CA0.gcc.c */
/* NETHTTP.BIN: SSL-C's coding operations: a step with nothing to do, and the table of all of them.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The table of every script step, in read-only data; the address name is all the tree has. */
extern char D_007184A8[];

/* The script step "label": a place a jump can go to; it does nothing when run. (A script is a list of steps the
   library's packer runs to write or read a key.) Out: 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA0
int op_label(void) {
    return 0;
}

/* Gives the full table of script steps. OP_CTX_init uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
void *OP_all_funcs(void) {
    return D_007184A8;
}
