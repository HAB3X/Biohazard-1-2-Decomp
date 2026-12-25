// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002BA950_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186510.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
extern int func_00183D48(int, int, char *);
extern int _sceMcFatSearchFile(int, char *, char *, int, int);
extern int _GetFreeEntrySize(int, int, int, int *);

/* Counts the unused places in a folder on a memory card, so the game knows whether a new save fits. Card job 15. Its
   own name is still its place in memory (Sony's name is not known); func_00183D48 is the name check in
   func_002B8188_f1.c. In: `a`, the card; `b`, the folder's name. Out: the count, or an error code: 0x81010014 when the
   name is not a folder.
   Called by basic_thread.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00186510.c func_00186510
int func_00186510(int a, int b) {
    char buf[0x200];
    char name[0x80];
    int err;
    int v;
    /* Check the name, find the entry, check it is a folder, then count. */
    err = func_00183D48(a, b, name);
    if (err) return err;
    err = _sceMcFatSearchFile(a, name, buf, 0, 0);
    if (err != 0x81010011) return err;                         /* 0x81010011: "found" */
    if (!(*(unsigned short *)buf & 0x20)) return 0x81010014;   /* mode bit 0x20: a folder */
    /* The entry's word at byte 0x10 is the folder's first block; the one at byte 4 its entry count. */
    v = _GetFreeEntrySize(a, *(int *)(buf + 0x10), *(int *)(buf + 4), &err);
    return err ? err : v;
}
