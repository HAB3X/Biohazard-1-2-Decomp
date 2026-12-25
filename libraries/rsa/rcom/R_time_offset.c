// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_time_offset.c */
/* NETHTTP.BIN: RCOM's R_time_offset: calls the installed hook, 0 without one.
   The C's shape is from Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/mpvhook.c, whose mpvhook functions, unrelated CRI code, have the same bytes (a call through a stored
   function, 0 without one). The names are RCOM's own (r_time.c and r_time_func.c of RCOM 1.1.0).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int (*D_007186B8)(void);

/* Moves a time by an offset through the registered function; 0 when none is registered. The time, the base and the
   offset go straight through to that function: our C leaves them out because this code never touches them. The
   security code uses it to work out when a saved secure session runs out (ssl_sess_timeout.c).
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name (r_time.c of RCOM 1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_offset
int R_time_offset(void) {
    if (D_007186B8 != 0) {
        return D_007186B8();
    }
    return 0;
}
