// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0778.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A lock lets only one job at a time
   use something shared.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0778.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int (*D_00718604)(int *pointer, int amount, int type, char *file, int line);

extern int R_lock_ctrl(int mode, int type, char *file, int line);

/* Adds an amount to a shared count without another job getting in between: through the game's registered routine when
   there is one (see R_locked_add_set_cb), or else by taking the given lock, adding, and giving the lock back. Out: the
   new count, or -1 when taking or giving back the lock failed.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0778.c func_00BC0778
int R_locked_add(int *pointer, int amount, int type, char *file, int line) {
    int ret;
    if (D_00718604 != ((void *)0)) {
        ret = D_00718604(pointer, amount, type, file, line);
    } else {
        if (!R_lock_ctrl(1 | 8, type, file, line)) {
            ret = -1;
        } else {
            ret = (*pointer) + amount;
            *pointer = ret;
            if (!R_lock_ctrl(2 | 8, type, file, line)) {
                ret = -1;
            }
        }
    }
    return ret;
}
