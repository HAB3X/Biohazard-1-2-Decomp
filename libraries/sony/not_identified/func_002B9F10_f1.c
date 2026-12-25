// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B9F10_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00185AD0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
char * Libc_Strcat__as_strcat(char *, const char *) __asm__("strcat");
typedef struct { unsigned char zero,sec,min,hour,day,month; unsigned short year; } MCDate;
typedef struct { unsigned short mode,pad; int size; MCDate created; int cl,index; MCDate modified; int f20; char pad24[0x3c]; unsigned char extra; char rest[0x19f]; } MCEnt;
typedef struct { int busy; char pad[0x894]; } MCPortTail;
extern MCPortTail D_002688D8[];
extern const char D_002234A0[];
extern int func_00183D48(int,char*,char*);
extern int _sceMcFatSearchFile(int,char*,MCEnt*,int*,int*);
extern int _sceMcFatGetDir(int,char*,int,int,int,int*);
extern int _SetEntryByPos(int,MCEnt*,int,int);
extern int _sceMcFatWriteFatData(int,int,int,int*);
extern int _sceMcFatGetNextClust(int,int,int*);
extern int _sceMcFatFlushFatCache(int);
extern int flush_libmc2_cluster_cache(int);

/* Deletes a file, or an empty folder, from a memory card. This is the worker behind "delete save". Its own name is
   still its place in memory (Sony's name is not known); func_00183D48 is the name check in func_002B8188_f1.c. An
   entry's mode bits: 0x8000 in use, 0x20 a folder, 2 may be written.
   In: `dev`, the card; `path`. Out: 0 when deleted. 0x8101000D when the entry may not be written. 0x8101005A when a
   folder is not empty. 0x8101006F on a card error. Other codes from the search.
   Called by basic_thread.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_00185AD0.c func_00185AD0
int func_00185AD0(int dev, char *path) {
    MCEnt st;
    char full[0x80];
    char tmp[0x80];
    int parent, index;
    int cnt;
    int err;
    int cur, cl;
    /* Step 1. Check the name and find the entry. */
    err = func_00183D48(dev, path, full);
    if (err) return err;
    err = _sceMcFatSearchFile(dev, full, &st, &parent, &index);
    if (err != 0x81010011) return err; /* 0x81010011: "found" */
    /* Step 2. An entry that may not be written cannot be deleted. A folder must be empty. */
    if (!(st.mode & 2)) return 0x8101000D;
    if (st.mode & 0x20) {
        Libc_Strcpy__as_strcpy(tmp, full);
        Libc_Strcat__as_strcat(tmp, D_002234A0); /* add the pattern that lists everything in the folder */
        err = _sceMcFatGetDir(dev, tmp, 0, -1, 0, &cnt);
        if (err) return err;
        if (cnt > 0) return 0x8101005A;
    }
    /* Step 3. Mark the entry as unused in its folder (flip off its 0x8000 bit) and write that out. */
    st.mode ^= 0x8000;
    err = _SetEntryByPos(dev, &st, parent, index);
    if (err) return err;
    if (!flush_libmc2_cluster_cache(dev)) goto fail;
    /* Step 4. Free the file's blocks: walk its chain, clearing the "in use" bit (0x80000000) of each link, until the
       chain's end (-1). -3 from the chain step, or a link already without the bit, also stops the walk. */
    { int first = st.cl;
    if (first == -1) return 0;
    cl = first; }
    while (1) {
        cur = cl;
        cl = _sceMcFatGetNextClust(dev, cur, &err);
        if (err) return err;
        if (cl == -3) break;
        if (!(cl & 0x80000000)) break;
        _sceMcFatWriteFatData(dev, cur, cl ^ 0x80000000, &err);
        if (err) return err;
        if (cl == -1) break;
        cl &= 0x7FFFFFFF;
    }
    /* Step 5. Write the table and the data held in memory back to the card. */
    if (!_sceMcFatFlushFatCache(dev)) goto fail;
    if (!flush_libmc2_cluster_cache(dev)) {
fail:
        return 0x8101006F;
    }
    /* Done: mark the card's record as no longer busy with a job. */
    D_002688D8[dev].busy = 0;
    return 0;
}
