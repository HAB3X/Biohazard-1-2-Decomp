// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > create_mc2_socket.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC868.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
typedef struct { int state; int x4; int x8; int pad[5]; int x20; int x24; } CtxC868;
extern CtxC868 D_006B9640;
extern char D_006B9680[];
extern int sceMc2SearchSocket(int, int);
extern int sceMc2CreateSocket(CtxC868 *, void *);

/* Gets a memory card connection for the network settings library, which keeps the player's connection settings on a
   card. In: `a`, the card port. Out: 0, or -1 when no connection could be opened.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: SYPHON src/lib/func_002BC868.c create_mc2_socket
int create_mc2_socket(int a) {
    int r, k;
    /* Step 1. If a connection to that port is already open (the game's own), use it. */
    r = sceMc2SearchSocket(a, 0);
    if (r >= 0) {
        D_006B9640.x20 = r;
    /* Step 2. Otherwise, if the library has none of its own, open one. */
    } else if (D_006B9640.x4 == -1) {
        D_006B9640.state = 2;
        D_006B9640.x4 = a;
        D_006B9640.x8 = 0;
        k = sceMc2CreateSocket(&D_006B9640, D_006B9680); if (k < 0) return -1; D_006B9640.x20 = k;
    }
    /* Step 3. Count one more user of the connection. */
    D_006B9640.x24++;
    return 0;
}
