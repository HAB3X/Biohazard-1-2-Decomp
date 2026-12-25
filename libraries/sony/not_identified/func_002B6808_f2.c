// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > not identified > func_002B6808_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002B6808.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define _make_path func_00182670 /* File 2's lists still call it by its place in memory */
#define _strtok func_00182508 /* File 2's lists still call it by its place in memory */
extern char *strrchr(const char *, int);
extern unsigned int strlen(const char *);
extern int strcmp(const char *, const char *);
extern char *strcpy(char *, const char *);
extern void Libc_Strcpy(char *, char *) __asm__("strcpy");
extern char *_strtok(char *, char *);
extern char *Libc_Strcat(char *, char *) __asm__("strcat");
extern char D_00229F60[]; /* the text ".": this folder */
extern char D_00229F68[]; /* the text "..": the folder above */
typedef struct { char cwd[0x898]; } MC2Port;
extern MC2Port D_00277AD0[]; /* one record per card port (0x898 bytes each); it starts with the current folder */

/* Turns a file name into a full path on the card, starting from the current folder and working out "." (here) and ".."
   (up one). In: `idx`, the card; `path`, the name as given; `out`, where the full path goes. Out: 1, or 0 when the
   name is 128 characters or more or climbs above the top folder.
   Called by _sceMcFatGetDir, _sceMcFatRename, func_00183D48.
   Name: from Syphon Filter's decomp.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/func_002B6808.c _make_path
int _make_path(int idx, char *path, char *out) {
    char *tok;
    if (strlen(path) >= 0x80) {
        return 0;
    }
    /* Step 1. Start from the current folder, or from the top when the name begins with "/". */
    Libc_Strcpy(out, D_00277AD0[idx].cwd);
    if (*path == '/') {
        strcpy(out, "/");
        tok = _strtok(path + 1, "/");
    } else {
        tok = _strtok(path, "/");
    }
    /* Step 2. Take the name one piece at a time. "." changes nothing; ".." removes the last folder; anything else is
       added with a "/" after it. */
    while (tok) {
        if (strcmp(tok, D_00229F60) == 0) {
            tok = _strtok(0, "/");
        } else if (strcmp(tok, D_00229F68) == 0) {
            char *p;
            out[strlen(out) - 1] = 0;
            p = strrchr(out, '/');
            if (!p) {
                return 0;
            }
            p[1] = 0;
            tok = _strtok(0, "/");
        } else {
            Libc_Strcat(out, tok);
            Libc_Strcat(out, "/");
            tok = _strtok(0, "/");
        }
    }
    /* Step 3. Take off the last "/", unless the path is just "/". */
    if (strcmp(out, "/") != 0) {
        *strrchr(out, '/') = 0;
    }
    return 1;
}
