// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B66A0_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B66A0.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _strtok func_00182508 /* File 2's lists still call it by its place in memory */
extern char D_002771C8[];    /* the copy of the text being cut */
extern char *D_002771C0;     /* where the next part starts; 0 when the text is used up */
extern char f2_D_00229F70[]; /* the text "\"": a closing double quote ends a quoted part */
char *Libc_Strcpy(char *d, const char *s) __asm__("strcpy");
char *strchr(const char *s, int c);

/* Cuts a path into its parts at the separator characters, one part per call ("string tokenise"). A part inside
   double quotes is kept whole. The memory card library uses it to walk a path folder by folder (_make_path,
   _SearchEntry's callers). It works on its own copy of the text, so the caller's text is left as it was. In:
   `str`, the text on the first call and 0 after that; `delim`, the separators. Out: the next part, or 0 when there are
   no more.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B66A0.c _strtok
char *_strtok(char *str, char *delim) {
    char *tok;
    /* Step 1. A new text: copy it in and start at its beginning. Otherwise carry on where the last call stopped. */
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
    /* Step 2. Pass over separators; the text ending first leaves no part. */
    while (strchr(delim, *str++)) {
        if (str[-1] == 0) {
            return 0;
        }
    }
    /* Step 3. The part starts here. A quoted part runs to the closing quote; any other to the next separator. */
    tok = str - 1;
    if (*tok == '"') {
        tok = str;
        do {
        } while (!strchr(f2_D_00229F70, *str++));
    } else {
        do {
        } while (!strchr(delim, *str++));
    }
    /* Step 4. Remember where the next part starts (none when the text ended), and end this part with a 0. */
    if (*(str - 1)) {
        D_002771C0 = str;
    }
    else D_002771C0 = 0;
    *(str - 1) = 0;
    return tok;
}
