// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6518_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6518.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define isWildFit func_00182388 /* File 2's lists still call it by its place in memory */
extern int func_001821A8(char *s, char c); /* File 2's find_char_offset_or_minus_one */
extern int Libc_Strncmp(char *a, char *b, int n) __asm__("strncmp");
extern int strcmp(const char *a, const char *b);

/* Says whether a name fits a pattern ("is wild fit": "?" and "*" are "wildcards"), where "?" stands for any one
   character and "*" for any run of characters. The
   save screens use patterns to list only this game's saves. In: `s`, the name; `p`, the pattern. Out: 1 when it fits,
   0 when not.
   Called by _sceMcFatGetDir.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6518.c isWildFit
int isWildFit(char *s, char *p) {
    int q, a, n;
    /* Step 1. Find the first "?" or "*" in the pattern. With neither left, the rest must match exactly (the last
       line). */
    while ((q = func_001821A8(p, '?')), (a = func_001821A8(p, '*')), q >= 0 || a >= 0) {
        if (q < 0)
            n = a;
        else if (a < 0)
            n = q;
        else
            n = q < a ? q : a;
        /* Step 2. The plain characters before it must match the name. */
        if (Libc_Strncmp(p, s, n) != 0)
            return 0;
        p += n;
        s += n;
        /* Step 3. Each "?" passes over one character of the name. A name that runs out at a "?" counts as a fit. */
        while (*p == '?') {
            if (*s == 0)
                return 1;
            s++;
            p++;
        }
        /* Step 4. A "*": skip it (and any "*" or "?" right after it), and try the rest of the pattern at every later
           place in the name where its next character appears. Trying it is this same function run again on what is
           left of both. */
        if (*p != '*')
            continue;
        do
            p++;
        while (*p == '*' || *p == '?');
        if (*p == 0)
            return 1;
        while ((n = func_001821A8(s, *p)) >= 0) {
            s += n;
            if (isWildFit(s, p) == 1)
                return 1;
            s++;
        }
        return 0;
    }
    return strcmp(p, s) == 0;
}
