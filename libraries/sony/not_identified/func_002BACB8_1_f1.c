// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BACB8_1_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/scale_libmc2_cluster_read_to_pages.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

extern char D_00211FC2[]; /* in each card's 0x184-byte record: the pages in one block (cluster) */

extern int _sceMcCoreWritePage(int a, int b, int c, int d);

/* Writes a run of blocks (clusters) to a memory card. A block is several of the card's pages; this turns the block
   numbers into page numbers and hands the write to _sceMcCoreWritePage. In: `a`, the card; `b`, the data to write;
   `c`, the first block; `d`, how many blocks. Out: the write's result.
   Called by _sceMcFatFlushFatCache, _sceMcFatReadFatData and flush_libmc2_cluster_cache, when the card library
   writes a save to a memory card.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/scale_libmc2_cluster_read_to_pages.c scale_libmc2_cluster_read_to_pages (the same bytes as this function, under the donor's name)
int scale_libmc2_cluster_write_to_pages(int a, int b, int c, int d)  {
    int s = *(unsigned short*)(D_00211FC2 + a * 0x184); return _sceMcCoreWritePage(a, b, c * s, s * d);
}
