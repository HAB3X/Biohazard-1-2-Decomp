// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BA790_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA790.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _SetEntryByPos func_00184770
#define _make_path func_00184048
#define _sceMcFatRename func_001868B0
#define _sceMcFatSearchFile func_00184320
#define isCorrFname func_00182278
#define isCorrNameSize func_00182208
extern int func_00183FA0(int);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern char *Libc_Strcpy(char *, const char *) __asm__("strcpy");
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);
extern int _SetEntryByPos(int, unsigned short *, int, int);
extern int func_00186E48(int);

/* Renames a file or folder on a memory card. In: `idx`, the card; `path`, the entry; `newname`, the new name, with no
   "/" in it. Out: 0 when renamed. 0x81010013 nothing plugged in. 0x81010016 bad name. 0x8101005B name too long.
   0x81010011 when the new name is already in use. 0x8101006F on a card error.
   The card worker runs it for the "rename" job; no game screen asks for that job.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA790.c _sceMcFatRename
int _sceMcFatRename(int idx, char *path, char *newname) {
    unsigned short st[0x100];
    char name[0x80];
    char buf[0x80];
    int x, y;
    int r;
    /* Step 1. The card must be usable. */
    r = func_00183FA0(idx);
    if (r) {
        return r;
    }
    /* Step 2. Turn the path into a full one, and build the full path the entry would have under its new name. */
    r = _make_path(idx, path, name);
    if (r) {
        return r;
    }
    if (strchr(newname, '/')) {
        return 0x81010016;
    }
    Libc_Strcpy(buf, name);
    Libc_Strcpy(strrchr(buf, '/') + 1, newname);
    /* Step 3. The new name must use allowed characters and be short enough. */
    if (!isCorrFname(newname)) {
        return 0x81010016;
    }
    if (!isCorrNameSize(newname)) {
        return 0x8101005B;
    }
    /* Step 4. The new name must not exist yet, and the old one must. */
    r = _sceMcFatSearchFile(idx, buf, st, &x, &y);
    if (r != 0x81010002) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, name, st, &x, &y);
    if (r != 0x81010011) {
        return r;
    }
    /* Step 5. Put the new name in the entry, write the entry back to its folder, and write everything held in memory
       to the card. */
    Libc_Strcpy((char *)st + 0x40, newname);
    r = _SetEntryByPos(idx, st, x, y);
    if (r) {
        return r;
    }
    return func_00186E48(idx) ? 0 : 0x8101006F;
}
