// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BACB8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/scale_libmc2_cluster_read_to_pages.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern char D_00211FC2[];

extern int func_00187E68(int a, int b, int c, int d);

/* Reads a run of blocks (clusters) from a card. A block is several of the card's pages; this turns block numbers into
   page numbers. In: the card, where to put the data, the first block, how many. Out: the read's result.
   Called by lookup_libmc2_allocation_word, _sceMcFatReadFatData and _sceMcFatWriteFatData, when the card library
   reads a memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/scale_libmc2_cluster_read_to_pages.c scale_libmc2_cluster_read_to_pages
int scale_libmc2_cluster_read_to_pages(int a, int b, int c, int d)  {
    int s = *(unsigned short*)(D_00211FC2 + a * 0x184); return func_00187E68(a, b, c * s, s * d);
}
