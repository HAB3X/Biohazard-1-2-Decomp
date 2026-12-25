// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > sony > not identified > func_002B66A0_f1.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B66A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
char * Libc_Strcpy__as_strcpy(char *d, const char *s) __asm__("strcpy");
extern char D_00267F48[]; /* the copy of the text being cut */
extern char *D_00267F40;  /* where the next part starts; 0 when the text is used up */
extern char D_00223440[]; /* the text "\"": a closing double quote ends a quoted part */
char *strchr(const char *s, int c);

/* Cuts a path into its parts at the separator characters, one part per call ("string tokenise"). A part inside
   double quotes is kept whole. The memory card library uses it to walk a path folder by folder (_make_path,
   _SearchEntry's callers). It works on its own copy of the text, so the caller's text is left as it was. In:
   `str`, the text on the first call and 0 after that; `delim`, the separators. Out: the next part, or 0 when there are
   no more.
   Name: from Syphon Filter's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B66A0.c _strtok
char *_strtok(char *str, char *delim) {
    /* match: the gotos put the scan test at the loop's bottom; while and for (;;) loops change order and registers.
       In plain words: the jumps (goto) keep the steps in the game's order. */
    char *tok;
    char *e;
    /* Step 1. A new text: copy it in and start at its beginning. Otherwise carry on where the last call stopped. */
    if (str) {
        Libc_Strcpy__as_strcpy(D_00267F48, str);
        str = D_00267F48;
        if (str) goto have;
    }
    str = D_00267F40;
    if (!str) goto ret0;
have:
    if (*str != 0) goto scan;
    return 0;
    /* Step 2. Pass over separators; the text ending first leaves no part. */
loop:
    if (str[-1] == 0) return 0;
scan:
    if (strchr(delim, *str++)) goto loop;
    /* Step 3. The part starts here. A quoted part runs to the closing quote; any other to the next separator. */
    tok = str - 1;
    if (*tok == '"') {
        tok = str;
        do {
        } while (!strchr(D_00223440, *str++));
    } else {
        do {
        } while (!strchr(delim, *str++));
    }
    /* Step 4. Remember where the next part starts (none when the text ended), and end this part with a 0. */
    e = str - 1;
    if (*e) D_00267F40 = str;
    else D_00267F40 = 0;
    *e = 0;
    return tok;
ret0:
    return 0;
}
