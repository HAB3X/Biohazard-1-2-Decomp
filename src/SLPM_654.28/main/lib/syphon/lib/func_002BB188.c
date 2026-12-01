// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_002BB188.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_002BB188 func_00186D48
typedef struct { int a; int b; int s; int c; char d[0x2000]; } R;
typedef struct { char pad0[0x2A]; unsigned short m; unsigned short n; char pad2E[6]; int base; char pad38[0x14C]; } Info;
extern R D_00269580[];
extern Info D_00211F98[];
extern void *memcpy(void *, const void *, unsigned int);
extern int func_00186878(int, char *, int, int);

// src: SYPHON src/lib/func_002BB188.c func_002BB188
int func_002BB188(int i, char *dst, int blk) {
    int sec = blk + D_00211F98[i].base;
    if (sec >= D_00269580[i].a && sec < D_00269580[i].a + D_00269580[i].c) {
        memcpy(dst, D_00269580[i].d + (sec - D_00269580[i].a) * 0x400, 0x400);
        return 1;
    }
    return func_00186878(i, dst, sec, 1);
}
