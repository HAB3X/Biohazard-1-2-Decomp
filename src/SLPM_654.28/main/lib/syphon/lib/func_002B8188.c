// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00183D48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BAA50 func_00186610
typedef struct { int x; char pad[0x894]; } E2B8188;
extern E2B8188 D_002688D4[];
extern int func_00188348(void);
extern int _make_path(int, char *, char *);
extern int isCorrFname(char *);
extern int isCorrNameSize(char *);
extern int func_002BAA50(int);

// src: SYPHON src/lib/func_00183D48.c func_00183D48
int func_00183D48(int idx, char *path, char *out) {
    if (!func_00188348()) return 0x81010013;
    if (D_002688D4[idx].x == 0) return 0x8101006F;
    if (!_make_path(idx, path, out)) return 0x81010016;
    if (!isCorrFname(out)) return 0x81010016;
    if (!isCorrNameSize(out)) return 0x8101005B;
    return func_002BAA50(idx) ? 0 : 0x8101006F;
}
