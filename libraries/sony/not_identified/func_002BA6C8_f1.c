// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BA6C8_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186288.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
extern int func_00183D48(int, int, char *);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int flush_libmc2_cluster_cache(int);

/* Changes a folder's mode switches (its "mode bits": on/off switches packed in one number, such as "may not be copied")
   on a memory card. Card job 13. Its own name is still its place in memory (Sony's name is not known); func_00183D48 is
   the name check in func_002B8188_f1.c. In: `idx`, the card; `path`, the folder; `mode`, the new bits. Out: 0 when
   done. 0x81010014 when the path is not a folder. 0x8101006F on a card error.
   Called by basic_thread.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00186288.c func_00186288
int func_00186288(int idx, int path, unsigned short mode) {
    char name[0x80];
    unsigned short st[0x100];
    int x, y;
    int r;
    /* Step 1. Check the name and find the entry. It must be a folder. */
    r = func_00183D48(idx, path, name);
    if (r) return r;
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) return r; /* 0x81010011: "found" */
    if (!(st[0] & 0x20)) return 0x81010014; /* 0x20: a folder */
    /* Step 2. Swap in the switches that may be changed (the four lowest, 0x000F, and 0x0800 and 0x1000: the mask
       0x180F), keeping all the others (0xE7F0). */
    st[0] = (st[0] & 0xE7F0) | (mode & 0x180F);
    /* Step 3. Write the entry back, then write everything held in memory to the card. */
    r = _SetEntryByPos(idx, st, x, y);
    if (r) return r;
    return flush_libmc2_cluster_cache(idx) ? 0 : 0x8101006F;
}
