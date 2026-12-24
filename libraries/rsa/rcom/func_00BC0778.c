// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0778.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_locked_add: adds to a shared counter under a lock, or through the application's add callback; -1 when locking
   fails.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0778.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int (*D_00718604)(int *pointer, int amount, int type, char *file, int line);

extern int R_lock_ctrl(int mode, int type, char *file, int line);

/* Adds to a counter in a way that is safe with other jobs running: through the registered function, or else by
   taking the lock, adding, and giving it back. Out: the new value.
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
