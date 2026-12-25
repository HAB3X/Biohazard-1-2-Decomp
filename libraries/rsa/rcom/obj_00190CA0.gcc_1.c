// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00190CA0.gcc_1.c */
/* NETHTTP.BIN: SSL-C's coding operations: the table of the reading ones.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The table of the reading steps, in read-only data; the address name is all the tree has. */
extern char D_007184E8[];

/* Gives the table of script steps needed for reading only. OP_CTX_init_read uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
void *OP_read_funcs(void) {
    return D_007184E8;
}
