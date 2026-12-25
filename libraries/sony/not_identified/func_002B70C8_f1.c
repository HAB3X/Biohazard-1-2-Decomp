// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B70C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B70C8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00269180[];
extern int delegate_libmc2_single_cluster_read_through_bulk_cache(int, void *, int, int);
extern int _sceMcFatGetNextClust(int idx, int n, int *err);

/* Reads one entry of a folder on a memory card, by its place in the folder. The card library uses it to look at a
   save's entry (its name, size and dates). A memory card's space is cut into "blocks" (clusters) of 1,024 bytes; a
   folder's entries sit two to a block (512 bytes each), and the card's chain table (its "FAT", file allocation table)
   says which block follows which. In: `idx`, the card; `out`, where to put the entry; `cl`, the folder's first block;
   `n`, which entry, counting from 0. Out: 0 when read. 0x81010002 when the folder is shorter than that. 0x8101006F on a
   card error.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B70C8.c _GetEntryByPos
int _GetEntryByPos(int idx, MC2Ent *out, int cl, int n) {
    int err = 0;
    for (;;) {
        /* The entry is in this block: read the block and copy the entry out. */
        if (n < 2) {
            if (!delegate_libmc2_single_cluster_read_through_bulk_cache(idx, D_00269180, cl, 1)) return 0x8101006F;
            *out = D_00269180[n];
            out->d[0x5F] = 0; /* end the entry's name (32 letters from byte 0x40) with a 0, so it cannot run on */
            return 0;
        }
        /* Further on: follow the chain to the folder's next block. -1 is the chain's end; the top bit (0x80000000) of
           a link is its "in use" mark, taken off with & 0x7FFFFFFF. */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err) return err;
        if (cl == -1) return 0x81010002;
        cl &= 0x7FFFFFFF;
        n -= 2;
    }
}
