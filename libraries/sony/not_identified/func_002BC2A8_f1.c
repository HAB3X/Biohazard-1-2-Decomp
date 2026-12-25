// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BC2A8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00187E68.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int v; int pad[6]; } EC2A8;
extern EC2A8 D_0026DDDC[]; /* one word in each card connection's record (0x1C bytes each): the read option */
extern void _sceMcCoreReadPage2(int i, int a, int b, int c, int v);

/* Reads pages (a card's smallest pieces) from a memory card, passing along the read option kept in the card
   connection's record; what the option switches is not known yet. Its own name is still its place in memory (Sony's
   name is not known). In: `i`, the card connection; `a`, where to put the data; `b`, the first page; `c`, how many.
   Called by scale_libmc2_cluster_read_to_pages.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00187E68.c func_00187E68
void func_00187E68(int i, int a, int b, int c) {
    _sceMcCoreReadPage2(i, a, b, c, D_0026DDDC[i].v);
}
