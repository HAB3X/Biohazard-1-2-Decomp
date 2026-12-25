// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 2 ONLY | libraries > unidentified > func_002B6448_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6448.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
void Libc_Strcpy__as_strcpy(char *, char *) __asm__("strcpy");
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);

extern char D_00229F60[];
extern char D_00229F68[];

/* Checks that the last part of a memory card path (the file's own name) is usable as a new name on the card. No C or asm
   code in the game calls it. Its own name is still its place in memory (Sony's name is not known). It must be under 32
   characters, and neither "." (this folder) nor ".." (the folder above). In: `path`. Out: 1 when usable, 0 when not.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_001822D0.c func_001822D0
int func_001822D0(char *path) {
    char buf[0x20];
    if (strchr(path, '/')) {
        if (strlen(strrchr(path, '/') + 1) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, strrchr(path, '/') + 1);
    } else {
        if (strlen(path) >= 0x20) return 0;
        Libc_Strcpy__as_strcpy(buf, path);
    }
    if (strcmp(buf, D_00229F60 /* "." */) == 0 || strcmp(buf, D_00229F68 /* ".." */) == 0) return 0;
    return 1;
}
