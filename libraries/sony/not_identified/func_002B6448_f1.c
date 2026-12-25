// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B6448_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/test_libmc2_valid_basename.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

extern char D_00223430[];
extern char D_00223438[];

/* Checks that the last part of a path can be used as a new name on a memory card: under 32 characters, and not "." or
   "..". Out: 1 when fine, 0 when not.
   Name: worked out from what it does. No C or asm code in the game calls it.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/test_libmc2_valid_basename.c test_libmc2_valid_basename
int test_libmc2_valid_basename(char *path) {
    char buf[0x20];
    /* Take the part after the last "/" (or the whole text) and check its length. */
    if (strchr(path, '/')) {
        if (strlen(strrchr(path, '/') + 1) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, strrchr(path, '/') + 1);
    } else {
        if (strlen(path) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, path);
    }
    /* The two standard folder entries cannot be used as names. */
    if (strcmp(buf, D_00223430 /* "." */) == 0 || strcmp(buf, D_00223438 /* ".." */) == 0) return 0;
    return 1;
}
