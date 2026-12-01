// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC0778.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3F144 D_00718604
#define func_00BC0748 R_lock_ctrl
#define func_00BC0778 R_locked_add

extern int (*D_00C3F144)(int *pointer, int amount, int type, char *file, int line);
extern int func_00BC0748(int mode, int type, char *file, int line);


// src: PES6 src/overlays/https/func_00BC0778.c func_00BC0778
int func_00BC0778(int *pointer, int amount, int type, char *file, int line) {
    int ret;
    if (D_00C3F144 != ((void *)0)) {
        ret = D_00C3F144(pointer, amount, type, file, line);
    } else {
        if (!func_00BC0748(1 | 8, type, file, line))
            ret = -1;
        else {
            ret = (*pointer) + amount;
            *pointer = ret;
            if (!func_00BC0748(2 | 8, type, file, line))
                ret = -1;
        }
    }
    return ret;
}
