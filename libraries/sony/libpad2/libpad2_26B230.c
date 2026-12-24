// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B230.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B230.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004FBB88 pad2_info
typedef struct { int used; char pad[0x330]; } E26B230;
extern int D_00211F60;
extern E26B230 D_004FBB88[16];
extern int scePad2DeleteSocket(int i);

/* Shuts the controller library down, closing every controller connection still open. Out: 1 when done, or the error
   from a connection that would not close.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B230.c scePad2End
int scePad2End(void) {
    int i;
    D_00211F60 = 0;
    for (i = 0; i < 16; i++) {
        if (D_004FBB88[i].used) {
            int r = scePad2DeleteSocket(i);
            if (r < 0) return r;
        }
    }
    return 1;
}
