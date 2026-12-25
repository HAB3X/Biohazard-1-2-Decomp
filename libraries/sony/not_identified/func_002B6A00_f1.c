// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6A00_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/lookup_libmc2_allocation_word.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_00268048[];
extern MC2Super D_00211F98[];
extern int scale_libmc2_cluster_read_to_pages(int, void *, int, int);

/* Finds which block of the card holds a given entry of the "which block follows which" table. The table's own blocks
   are listed in a second, smaller list, read through a one-block store in memory. In: `idx`, the card; `n`, the entry;
   `err`, where to put an error code. Out: the block's number.
   Called by _sceMcFatReadFatData and _sceMcFatWriteFatData, when the card library follows a file from block to block.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/lookup_libmc2_allocation_word.c lookup_libmc2_allocation_word
int lookup_libmc2_allocation_word(int idx, int n, int *err) {
    MC2Super *sb = &D_00211F98[idx];
    /* Split the entry's number: divided by 65,536 it gives which block of the small list; the rest, divided by 256,
       gives which line in it (256 lines a block). */
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    /* Read that block of the small list from the card, unless it is the one already in memory. */
    if (D_00268048[idx].f804 != hi) {
        if (!scale_libmc2_cluster_read_to_pages(idx, D_00268048[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00268048[idx].f804 = hi;
    }
    /* Take the line. A negative value there is damage (error 0x81019001). */
    v = D_00268048[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}
