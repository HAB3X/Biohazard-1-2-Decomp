// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B70C8_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B70C8.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _GetEntryByPos func_00182F70 /* File 2's lists still call it by its place in memory */
#define _sceMcFatGetNextClust func_00182BD0 /* File 2's lists still call it by its place in memory */
typedef struct { char d[0x200]; } MC2Ent;
extern MC2Ent D_00278400[];
extern int func_00187390(int, void *, int, int); /* reads blocks from the card (File 2's copy of
                                                  delegate_libmc2_single_cluster_read_through_bulk_cache) */
extern unsigned int _sceMcFatGetNextClust(int, unsigned int, int *);

/* Reads one entry of a folder on a memory card, by its place in the folder. The card library uses it to look at a
   save's entry (its name, size and dates). A memory card's space is cut into "blocks" (clusters) of 1,024 bytes; a
   folder's entries sit two to a block (512 bytes each), and the card's chain table (its "FAT", file allocation table)
   says which block follows which. In: `idx`, the card; `out`, where to put the entry; `cl`, the folder's first block;
   `n`, which entry, counting from 0. Out: 0 when read. 0x81010002 when the folder is shorter than that. 0x8101006F on a
   card error.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B70C8.c _GetEntryByPos
int _GetEntryByPos(int idx, MC2Ent *out, unsigned int cl, int n) {
    int err = 0;
    for (;;) {
        /* The entry is in this block: read the block and copy the entry out. */
        if (n < 2) {
            if (!func_00187390(idx, D_00278400, cl, 1)) {
                return 0x8101006F;
            }
            *out = D_00278400[n];
            out->d[0x5F] = 0; /* end the entry's name (32 letters from byte 0x40) with a 0, so it cannot run on */
            return 0;
        }
        /* Further on: follow the chain to the folder's next block. This copy's chain step reports the chain's end as
           error 0x81010059, which becomes "not there" (0x81010002). */
        cl = _sceMcFatGetNextClust(idx, cl, &err);
        if (err == 0x81010059) {
            return 0x81010002;
        }
        if (err) {
            return err;
        }
        n -= 2;
    }
}
