// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BB358_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186F18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct {
    int pad[10];
    unsigned short pad2;
    unsigned short num;
    unsigned short den;
    unsigned short pad3;
    int rest[(0x184 - 0x30) / 4];
} Rec2BB358;

extern Rec2BB358 D_00211F98[];
extern int func_00186EC0(int, int);

/* Says whether a block (cluster: a 1,024-byte piece of a file) lies inside a bad erase block of the card. A card's
   memory is wiped in "erase blocks", groups of pages (its smallest pieces) cleared together; a worn-out one is "bad"
   and is not used. Its own name is still its place in memory (Sony's name is not known). The card's header gives two
   sizes (num and den); the block's number times num, divided by den, is the number of the erase block it lies in, which
   func_00186EC0 (func_002BB300_f1.c) looks up in the bad block list. In: `i`, the card; `x`, the block. Out: 1 when it
   does.
   Called by _sceMcFatGetInfo.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00186F18.c func_00186F18
int func_00186F18(int i, int x) {
    Rec2BB358* r = &D_00211F98[i];
    return func_00186EC0(i, x * r->num / r->den);
}
