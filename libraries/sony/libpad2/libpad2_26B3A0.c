// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3A0.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
typedef struct { int f0; int f4; int f8; int fc; char pad[0x334 - 0x10]; } E26B3A0;
extern E26B3A0 pad2_info[];
extern int sceDbcDeleteSocket(int port);

/* Closes a controller connection. In: `port`, the connection's number. Out: 1 when closed, or the error from the layer
   below.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B3A0.c scePad2DeleteSocket
int scePad2DeleteSocket(int port) {
    int r = sceDbcDeleteSocket(port);
    /* Closed: clear the library's record of it. */
    if (r >= 0) {
        int off = port * sizeof(E26B3A0);
        ((E26B3A0*)(off + (int)pad2_info))->f0 = 0;
        pad2_info[port].f4 = 0;
        pad2_info[port].fc = 0;
        return 1;
    }
    return r;
}
