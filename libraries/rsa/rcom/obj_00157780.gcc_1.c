// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00157780.gcc_1.c */
/* NETHTTP.BIN: RCOM's R_time_set_offset_func.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Where that routine is kept; the address name is all the tree has. */
extern int (*D_007186B8)();

/* Stores the routine that moves a time forward or back by a number of seconds (an offset). R_mtime_set_all and
   SSL_enable_time call it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void R_time_set_offset_func(int (*cb)()) {
    D_007186B8 = cb;
}
