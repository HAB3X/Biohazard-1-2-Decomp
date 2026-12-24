// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libpad2 > libpad2_26B3F8.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libdbc/libdbc_26B3F8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004FBB88 pad2_info
typedef struct { unsigned char b0, b1, b2, b3; int f4; char pad[0x14]; unsigned char name[0x20]; } R26B3F8;
typedef struct { int f0; int f4; char pad[0xC]; unsigned char f14[0x334 - 0x14]; } E26B3F8;
extern E26B3F8 D_004FBB88[];
extern void* memcpy(void* d, const void* s, unsigned int n);
extern int scePad2LinkDriver(int port);
extern R26B3F8* scePad2GetSide(int port);
extern void scePad2SetButtonOrder(unsigned char* p, unsigned char* q);

/* Copies the controller's newest button and stick readings to the game. The game calls it every frame for each
   controller; this is how every button press reaches the game.
   In: `port`, the connection; `dst`, where to put the readings. Out: how many bytes were copied, or -1 when no
   controller is answering.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libdbc/libdbc_26B3F8.c scePad2Read
int scePad2Read(int port, unsigned char* dst) {
    R26B3F8* r;
    /* Step 1. The connection must be open. On first use, find out which kind of controller it is. */
    if (D_004FBB88[port].f0 == 0) return -1;
    if (D_004FBB88[port].f4 == 0) {
        if (scePad2LinkDriver(port) < 0) return -1;
    }
    /* Step 2. Pick the newer of the two stored readings. */
    r = scePad2GetSide(port);
    /* Step 3. Copy it out, and work out from the list that follows it where each button sits in the data. */
    if (r->b2 && r->name) {
        memcpy(dst, r->name, r->b2);
        scePad2SetButtonOrder(r->name + r->b2, D_004FBB88[port].f14);
    }
    /* Step 4. A reading not marked good counts as "no controller". */
    if (r->f4 == 0) return -1;
    return r->b2;
}
