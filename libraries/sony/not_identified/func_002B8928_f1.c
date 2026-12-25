// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8928_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8928.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00269180[];
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int, void *, int, int);
extern int delegate_libmc2_buffered_single_cluster_write(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Writes one entry of a folder on a memory card, by its place in the folder: the card library uses it to save a changed
   entry (a new size or date). A memory card's space is cut into "blocks" (clusters) of 1,024 bytes; a folder's entries
   sit two to a block (512 bytes each), and the card's chain table (its "FAT", file allocation table) says which block
   follows which.
   In: `idx`, the card; `ent`, the entry; `cl`, the folder's first block; `n`, which entry, counting from 0. Out: 0 when
   written, 0x8101006F on a card error or when the folder is shorter than that.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8928.c _SetEntryByPos
int _SetEntryByPos(int idx, MC2Ent *ent, int cl, int n) {
    int err = 0;
    for (;;) {
        /* The entry is in this block: read the block, put the entry in, and write the block back. */
        if (n < 2) {
            if (!delegate_libmc2_single_cluster_read_through_bulk_cache(idx, D_00269180, cl, 1)) return 0x8101006F;
            D_00269180[n] = *ent;
            return delegate_libmc2_buffered_single_cluster_write(idx, D_00269180, cl, 1) ? 0 : 0x8101006F;
        }
        /* Further on: follow the chain to the next block (-1 ends it; & 0x7FFFFFFF takes off the "in use" mark). */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x8101006F;
        cl &= 0x7FFFFFFF;
        n -= 2;
    }
}
