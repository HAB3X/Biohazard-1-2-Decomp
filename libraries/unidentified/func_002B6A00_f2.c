// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6A00_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6A00.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
/* Each card port's record (0x898 bytes): the piece of the table last read, which piece it is (f804), and more. */
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
/* The card's header record; from byte 0x50 it lists the blocks that hold the pieces of the allocation table. */
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_002772C8[];
extern MC2Super D_00216018[];
extern int func_00186DC8(int, void *, int, int); /* reads blocks from the card */

/* Looks up where part of a memory card's allocation table is stored. Its own name is still its place in memory. The
   card keeps a table of which blocks belong to which file; a second table says where the pieces of the first one are,
   and this reads that second table, keeping the last piece read in memory. In: `idx`, the card slot; `n`, the entry
   wanted; `err`, where to put an error number.
   Out: the block number, or 0 with `err` set.
   Called by _sceMcFatWriteFatData, func_00182A70 and func_001878A0, when the card library follows a file from block
   to block.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_001828C0.c func_001828C0
int func_001828C0(int idx, int n, int *err) {
    MC2Super *sb = &D_00216018[idx];
    /* Step 1. Split the entry number into which piece of the table (each piece covers 0x10000 = 65,536 entries) and
       which place in it (n / 0x100, counted within the piece). */
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    /* Step 2. Read that piece from the card unless it is the one already in memory (f804); 0x8101006F is a card
       error. */
    if (D_002772C8[idx].f804 != hi) {
        if (!func_00186DC8(idx, D_002772C8[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_002772C8[idx].f804 = hi;
    }
    /* Step 3. Take the entry. A negative one is not valid: error 0x81019001, a damaged table. */
    v = D_002772C8[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}
