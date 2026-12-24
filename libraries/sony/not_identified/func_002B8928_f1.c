// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B8928_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B8928.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#define func_002BB2D0 delegate_libmc2_single_cluster_read_through_bulk_cache
#define func_002BB2E8 delegate_libmc2_buffered_single_cluster_write
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00269180[];
extern int func_002BB2D0(int, void *, int, int);
extern int func_002BB2E8(int, void *, int, int);
extern int _sceMcFatGetNextClust(int, int, int *);

/* Writes one entry of a folder on a memory card, by its place in the folder. In: `idx`, the card; `ent`, the entry;
   `cl`, the folder's first block; `n`, which entry, counting from 0. Out: 0 when written, 0x8101006F on a card error
   or when the folder is shorter than that.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B8928.c _SetEntryByPos
int _SetEntryByPos(int idx, MC2Ent *ent, int cl, int n) {
    int err = 0;
    for (;;) {
        /* The entry is in this block: read the block, put the entry in, and write the block back. */
        if (n < 2) {
            if (!func_002BB2D0(idx, D_00269180, cl, 1)) return 0x8101006F;
            D_00269180[n] = *ent;
            return func_002BB2E8(idx, D_00269180, cl, 1) ? 0 : 0x8101006F;
        }
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x8101006F;
        cl &= 0x7FFFFFFF;
        n -= 2;
    }
}
