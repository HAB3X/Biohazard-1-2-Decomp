// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6A00_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6A00.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D_0048BD90 D_00216018
#define D_00512C88 D_002772C8
#define func_002B6A00 func_001828C0
#define func_002BACB8 func_00186DC8
typedef struct { int buf[0x200]; int f800; int f804; char cwd[0x8C]; int f894; } MC2Cache;
typedef struct { char pad[0x50]; int ifc[0x4D]; } MC2Super;
extern MC2Cache D_00512C88[];
extern MC2Super D_0048BD90[];
extern int func_002BACB8(int, void *, int, int);

/* Looks up where part of a memory card's allocation table is stored. The card keeps a table of which blocks belong to
   which file; a second table says where the pieces of the first one are, and this reads that second table, keeping the
   last piece read in memory. In: `idx`, the card slot; `n`, the entry wanted; `err`, where to put an error number.
   Out: the block number, or 0 with `err` set.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6A00.c func_002B6A00
int func_002B6A00(int idx, int n, int *err) {
    MC2Super *sb = &D_0048BD90[idx];
    /* Step 1. Split the entry number into which piece of the table and which place in it. */
    int hi = n / 0x10000;
    int lo = n / 0x100 - hi * 0x100;
    int v;
    /* Step 2. Read that piece from the card unless it is the one already in memory. */
    if (D_00512C88[idx].f804 != hi) {
        if (!func_002BACB8(idx, D_00512C88[idx].buf, sb->ifc[hi], 1)) {
            *err = 0x8101006F;
            return 0;
        }
        D_00512C88[idx].f804 = hi;
    }
    /* Step 3. Take the entry. A negative one is not valid. */
    v = D_00512C88[idx].buf[lo];
    if (v < 0) {
        *err = 0x81019001;
        return 0;
    }
    *err = 0;
    return v;
}
