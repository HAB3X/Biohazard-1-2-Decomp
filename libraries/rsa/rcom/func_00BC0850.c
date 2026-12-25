// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0850.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0850.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef int pid_t;

extern pid_t getpid(void);

extern unsigned long (*D_00718608)(void);

/* Gives a number for the job (thread) that is running: from the game's registered routine (see R_thread_id_set_cb), or
   the program's own number (getpid) when none is registered. The library uses it to tell jobs apart.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0850.c func_00BC0850
unsigned long R_thread_id(void) {
    unsigned long ret = 0;
    if (D_00718608 == 0) {
        ret = (unsigned long)getpid();
    } else {
        ret = D_00718608();
    }
    return ret;
}
