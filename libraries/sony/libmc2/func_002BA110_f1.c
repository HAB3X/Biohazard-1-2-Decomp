// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > libmc2 > func_002BA110_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA110.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
char * Libc_Strcat__as_strcat(char *, const char *) __asm__("strcat");
extern int strcmp(const char *, const char *);
extern const char D_00223448[];
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00268850[];
extern int func_00183D48(int, char *, char *);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);

/* Changes the folder that later card commands work in. In: `idx`, the card; `path`, the folder; `out`, where to put
   its full path (may be left out). Out: 0 when changed. 0x81010014 when the path is not a folder. Other codes from the
   search.
   Name: Sony's, from Viewtiful Joe's symbol list. The card worker (basic_thread) calls it for a change-folder job.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA110.c _sceMcFatChDir
int _sceMcFatChDir(int idx, char *path, char *out) {
    unsigned short st[0x100];
    char name[0x80];
    int r;
    /* Step 1. Turn the path into a full one. */
    r = func_00183D48(idx, path, name);
    if (r) return r;
    /* Step 2. The top folder "/" needs no look-up: just remember it. */
    if (strcmp(name, D_00223448) == 0) {
        Libc_Strcpy__as_strcpy(D_00268850[idx].cwd, name);
        if (out) Libc_Strcpy__as_strcpy(out, name);
        return 0;
    }
    /* Step 3. Any other: find it on the card and check it is a folder. */
    r = _sceMcFatSearchFile(idx, name, st, 0, 0);
    if (r != 0x81010011) return r;
    if (!(st[0] & 0x20)) return 0x81010014;
    /* Step 4. Remember it as the current folder, with a "/" on the end. */
    Libc_Strcpy__as_strcpy(D_00268850[idx].cwd, name);
    Libc_Strcat__as_strcat(D_00268850[idx].cwd, D_00223448);
    if (out) Libc_Strcpy__as_strcpy(out, name);
    return 0;
}
