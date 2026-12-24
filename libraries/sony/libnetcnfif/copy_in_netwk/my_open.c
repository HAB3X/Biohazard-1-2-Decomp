// cc: ee-gcc2.9-991111-01 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libnetcnfif > copy in netwk > my_open.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BC960.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
int Libc_Strncmp__as_strncmp(const char *, const char *, int) __asm__("strncmp");
typedef struct { int state; int x4; int x8; int pad[5]; int x20; int x24; } CtxC960;
extern CtxC960 D_006B9640;
extern int Libc_Strncmp__as_strncmp(const char *, const char *, int);
extern int create_mc2_socket(int);
extern int sceMc2GetInfo(int, int);
extern int sceMc2GetDir(int, int, int, int, int *, int *);
extern void delete_mc2_socket(void);

extern char D_005FE160[];

/* The "open a file" step the network settings library uses for memory cards: connects to the card in the named slot,
   checks it is there, looks the file up and reports its size through `out`. Out: 0 or above when found, -1 on
   failure.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: SYPHON src/lib/func_002BC960.c my_open
int my_open(const char *name, int a1, int a2, int a3, int *out) {
    int buf[16];
    int n;
    int r;
    if (create_mc2_socket(Libc_Strncmp__as_strncmp(name, D_005FE160 /* "mc1" */, 3) == 0 ? 3 : 2) < 0) return -1;
    r = sceMc2GetInfo(D_006B9640.x20, 0);
    if (r < 0 && (r & 0xFFFF) != 0x9003) {
        delete_mc2_socket();
        return -1;
    }
    if (sceMc2GetDir(D_006B9640.x20, a1, 0, 1, buf, &n) < 0) {
        delete_mc2_socket();
        return -1;
    }
    *out = 0;
    if (n == 1) *out = buf[4];
    return D_006B9640.x24;
}
