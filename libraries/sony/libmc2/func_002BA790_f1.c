// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA790_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA790.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { int x; char pad[0x894]; } E2BA790;
extern E2BA790 D_002688D4[];
extern int test_libmc2_dbc_connection_ready(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int flush_libmc2_cluster_cache(int);

/* Renames a file or folder on a memory card. In: `idx`, the card; `path`, the entry; `newname`, the new name, with no
   "/" in it. Out: 0 when renamed. 0x81010013 nothing plugged in. 0x81010016 bad name. 0x8101005B name too long.
   0x81010011 when the new name is already in use. 0x8101006F on a card error.
   The card worker (basic_thread) runs it for the "rename" job; no game screen asks for that job.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA790.c _sceMcFatRename
int _sceMcFatRename(int idx, char *path, char *newname) {
    unsigned short st[0x100];
    char name[0x80];
    char buf[0x80];
    int x, y;
    int r;
    /* Step 1. The card must be plugged in and its header read. */
    if (!test_libmc2_dbc_connection_ready(idx)) return 0x81010013;
    if (D_002688D4[idx].x == 0) return 0x8101006F;
    /* Step 2. Turn the path into a full one, and build the full path the entry would have under its new name. */
    if (!_make_path(idx, path, name)) return 0x81010016;
    if (strchr(newname, '/')) return 0x81010016;
    Libc_Strcpy__as_strcpy(buf, name);
    Libc_Strcpy__as_strcpy(strrchr(buf, '/') + 1, newname);
    /* Step 3. Both names must use allowed characters and be short enough. */
    if (!isCorrFname(path)) return 0x81010016;
    if (!isCorrFname(newname)) return 0x81010016;
    if (!isCorrNameSize(path)) return 0x8101005B;
    if (!isCorrNameSize(newname)) return 0x8101005B;
    /* Step 4. The new name must not exist yet, and the old one must. */
    r = _sceMcFatSearchFile(idx, buf, st, &x, &y);
    if (r != 0x81010002) return r;
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) return r;
    /* Step 5. Put the new name in the entry, write the entry back to its folder, and write everything held in memory
       to the card. */
    Libc_Strcpy__as_strcpy((char *)st + 0x40, newname);
    r = _SetEntryByPos(idx, st, x, y);
    if (r) return r;
    return flush_libmc2_cluster_cache(idx) ? 0 : 0x8101006F;
}
