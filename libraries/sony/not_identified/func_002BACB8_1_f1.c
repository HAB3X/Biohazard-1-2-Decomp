// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BACB8_1_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/scale_libmc2_cluster_read_to_pages.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#define scale_libmc2_cluster_read_to_pages scale_libmc2_cluster_write_to_pages
#define func_00187E68 _sceMcCoreWritePage

extern char D_00211FC2[];

extern int func_00187E68(int a, int b, int c, int d);

/* Reads a run of blocks (clusters) from a card. A block is several of the card's pages; this turns block numbers into
   page numbers. In: the card, where to put the data, the first block, how many. Out: the read's result.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/scale_libmc2_cluster_read_to_pages.c scale_libmc2_cluster_read_to_pages
int scale_libmc2_cluster_read_to_pages(int a, int b, int c, int d)  {
    int s = *(unsigned short*)(D_00211FC2 + a * 0x184); return func_00187E68(a, b, c * s, s * d);
}
