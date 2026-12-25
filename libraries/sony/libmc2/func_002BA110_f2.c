// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libmc2 > func_002BA110_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BA110.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _sceMcFatChDir func_001860E0
#define _sceMcFatSearchFile func_00184320
extern int strcmp(const char *, const char *);
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *Libc_Strcat(char *, const char *) __asm__("strcat");
extern const char D_00229F78[];
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00277AD0[];
extern int func_00184048(int, char *, char *);
extern int func_00183FA0(int);
extern int _sceMcFatSearchFile(int, char *, unsigned short *, int *, int *);

/* Changes the folder that later card commands work in. In: `idx`, the card; `path`, the folder; `out`, where to put
   its full path (may be left out). Out: 0 when changed. 0x81010014 when the path is not a folder. Other codes from the
   search.
   The card worker runs it for the "change folder" job.
   Name: Sony's, from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BA110.c _sceMcFatChDir
int _sceMcFatChDir(int idx, char *path, char *out) {
    unsigned short st[0x100];
    char name[0x80];
    int r;
    /* Step 1. Turn the path into a full one. */
    r = func_00184048(idx, path, name);
    if (r) {
        return r;
    }
    /* Step 2. The top folder "/" needs no look-up: just remember it. */
    if (strcmp(name, D_00229F78) == 0) {
        Libc_Strcpy(D_00277AD0[idx].cwd, name);
        if (out) {
            Libc_Strcpy(out, name);
        }
        return 0;
    }
    /* Step 3. Any other: the card must be usable; find the folder on it and check it is a folder. */
    r = func_00183FA0(idx);
    if (r) {
        return r;
    }
    r = _sceMcFatSearchFile(idx, name, st, 0, 0);
    if (r != 0x81010011) {
        return r;
    }
    if (!(st[0] & 0x20)) {
        return 0x81010014;
    }
    /* Step 4. Remember it as the current folder, with a "/" on the end. */
    Libc_Strcpy(D_00277AD0[idx].cwd, name);
    Libc_Strcat(D_00277AD0[idx].cwd, D_00229F78);
    if (out) {
        Libc_Strcpy(out, name);
    }
    return 0;
}
