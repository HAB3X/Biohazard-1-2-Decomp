// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > R_time_import.c */
/* NETHTTP.BIN: two of RCOM's time functions that call an installed hook, 0 without one.
   The C's shape is from Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/mpvhook.c, whose mpvhook functions, unrelated CRI code, have the same bytes (a call through a stored
   function, 0 without one). The names are RCOM's own (r_time.c and r_time_func.c of RCOM 1.1.0).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* R_time_import's hook, under the CRI name the symbol list gives it */
extern int (*mpvhook_fn_IsDecodable)(void *data, unsigned int len, int format, void *timeObj);
extern int (*time_func)(void);

/* Reads a time in from data in a given format through the registered function; 0 when none is registered.
   Certificates carry dates, and this is how they are read, while the game connects online.
   Name: RCOM's own name (r_time.c of RCOM 1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_time.c R_time_import
int R_time_import(void *data, unsigned int len, int format, void *timeObj) {
    if (mpvhook_fn_IsDecodable != 0) {
        return mpvhook_fn_IsDecodable(data, len, format, timeObj);
    }
    return 0;
}

/* Gives the present time through the registered function; 0 when none is registered. It is needed to check whether a
   certificate is still valid, while the game connects online.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name (r_time_func.c of RCOM
   1.1.0).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/r_time_func.c R_time
int R_time(void) {
    if (time_func != 0) {
        return time_func();
    }
    return 0;
}
