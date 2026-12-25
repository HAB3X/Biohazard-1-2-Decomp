// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6380_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6380.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define isCorrNameSize func_00182208 /* File 2's lists still call it by its place in memory */
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);

/* Checks that a file name is short enough for a memory card ("is the name size correct"): the part after the last "/"
   must be under 32 (0x20) characters, the most a card's folder entry holds. The card library checks every name it is
   given. Out: 1 when fine, 0 when too long.
   Called by _sceMcFatRename, func_00183D48.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6380.c isCorrNameSize
int isCorrNameSize(char *s) {
    if (strchr(s, '/')) {
        if (strlen(strrchr(s, '/') + 1) >= 0x20) return 0;
    } else if (strlen(s) >= 0x20) return 0;
    return 1;
}
