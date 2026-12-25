// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002B84E0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B84E0.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
char * Libc_Strcpy__as_strcpy(char *, const char *) __asm__("strcpy");
typedef struct { unsigned short mode; unsigned short pad; int f4; int f8; int fC; int f10; char pad2[0x2C]; char name[0x20]; char rest[0x1A0]; } MC2Dirent;
typedef struct { char pad[0x3C]; int f3C; char pad2[0x144]; } MC2Super;
extern MC2Super D_00211F98[];
extern char D_00223430[];
extern const char D_00223448[];
extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern char *_strtok(char *, const char *);
extern int func_00183D48(int, char *, char *);
extern int _GetEntryByPos(int, MC2Dirent *, int, int);
extern int _SearchEntry(int, MC2Dirent *, int *, char *, int, int);

/* Finds a file or folder on a memory card by its full path, walking down from the top folder one name at a time.
   In: `idx`, the card; `path`; `st`, where to put the entry found; `x`, `y`, where to put the folder that holds it and
   its place in that folder.
   Out: 0x81010011 when found. 0x81010002 when the last name does not exist (`st` then gets the folder it would be in).
   0x81019FFF when a folder on the way does not exist. 0x8101000D when a name on the way is a protected entry.
   0x81019002 when the card's top folder is damaged.
   Name: Sony's, from Viewtiful Joe's symbol list. The card worker and the file jobs call it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B84E0.c _sceMcFatSearchFile
int _sceMcFatSearchFile(int idx, char *path, MC2Dirent *st, int *x, int *y) {
    MC2Dirent buf;
    MC2Dirent dir;
    char name[0x20];
    char full[0x80];
    int pos;
    char *f = full;
    MC2Super *sb = &D_00211F98[idx];
    char *p;
    int last;
    int r;

    /* Step 1. Turn the path into a full one, starting from the top. */
    r = func_00183D48(idx, path, f);
    if (r) return r;
    last = 0;
    /* Step 2. Read the top folder's first entry and check it is the standard ".". */
    r = _GetEntryByPos(idx, &buf, sb->f3C, 0);
    if (r) return r;
    if (strlen(buf.name) >= 0x20) return 0x81019002;
    if (strcmp(buf.name, D_00223430)) return 0x81019002;
    /* Step 3. The path is just "/": the answer is the top folder itself. */
    if (strcmp(f, D_00223448) == 0) {
        *st = buf;
        return 0x81010011;
    }
    /* Step 4. Cut the path at each "/" and look each name up in the folder found so far. */
    p = _strtok(f + 1, D_00223448);
    for (;;) {
        Libc_Strcpy__as_strcpy(name, p);
        p = _strtok(0, D_00223448);
        if (p == 0) last = 1;
        dir = buf;
        r = _SearchEntry(idx, &buf, &pos, name, dir.f10, dir.f4);
        if (buf.mode & 0x2000) return 0x8101000D;
        if (last == 1) goto done;
        if (r) return r == 0x81010002 ? 0x81019FFF : r;
    }
/* Step 5. The last name: found, not there, or an error. */
done:
    if (r == 0) {
        if (st) *st = buf;
        if (y) *y = pos;
        if (x) *x = dir.f10;
        return 0x81010011;
    }
    if (r == 0x81010002) {
        *st = dir;
        return 0x81010002;
    }
    return r;
}
