// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B66A0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B66A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _strtok func_00182508
extern char D_002771C8[];
extern char *D_002771C0;
extern char f2_D_00229F70[];
char *Libc_Strcpy(char *d, const char *s) __asm__("strcpy");
char *strchr(const char *s, int c);

/* Cuts a path into its parts at the separator characters, one part per call. A part inside double quotes is kept
   whole. The card library brings its own so that it does not disturb the game's use of the C library's version. In:
   `str`, the text on the first call and 0 after that; `delim`, the separators. Out: the next part, or 0 when there are
   no more.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B66A0.c _strtok
char *_strtok(char *str, char *delim) {
    char *tok;
    if (str) {
        Libc_Strcpy(D_002771C8, str);
        str = D_002771C8;
    }
    if (!str) {
        str = D_002771C0;
        if (!str) {
            return 0;
        }
    }
    if (*str == 0) {
        return 0;
    }
    while (strchr(delim, *str++)) {
        if (str[-1] == 0) {
            return 0;
        }
    }
    tok = str - 1;
    if (*tok == '"') {
        tok = str;
        do {
        } while (!strchr(f2_D_00229F70, *str++));
    } else {
        do {
        } while (!strchr(delim, *str++));
    }
    if (*(str - 1)) {
        D_002771C0 = str;
    }
    else D_002771C0 = 0;
    *(str - 1) = 0;
    return tok;
}
