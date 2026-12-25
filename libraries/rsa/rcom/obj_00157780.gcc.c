// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_00157780.gcc.c */
/* NETHTTP.BIN: RCOM's time hooks: sets the clock function, and frees a time object.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_00157780.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int (*time_func)();

void R_free();

/* Stores the routine that gives the present time. R_mtime_set and SSL_enable_time call it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_001578F8
void R_time_set_func(int (*cb)()) {
    time_func = cb;
}

/* Frees a time record. SSL_SESSION_new, SSL_SESSION_free and X509_cmp_current_time call it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_00157780.gcc.c func_00157A18
void R_time_free() {
    R_free(); /* Code note: R_free gets the time record the caller passed, still in place; the C names none. */
}
