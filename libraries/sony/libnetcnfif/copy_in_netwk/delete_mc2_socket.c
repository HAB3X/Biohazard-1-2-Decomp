// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > delete_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC910.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { int state; int x4; int x8; int pad[5]; int x20; int x24; } CtxC910;
extern CtxC910 D_006B9640;
extern int sceMc2DeleteSocket(int);
extern void initialize_mc2_socket(void);

/* Drops one user of the settings library's memory card connection, and closes it when nobody is left. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BC910.c delete_mc2_socket
int delete_mc2_socket(void) {
    D_006B9640.x24--;
    /* Last user gone: close the connection if the library opened it, and clear the record. */
    if (D_006B9640.x24 <= 0) {
        if (D_006B9640.x4 != -1) {
            sceMc2DeleteSocket(D_006B9640.x20);
        }
        initialize_mc2_socket();
    }
    return 0;
}
