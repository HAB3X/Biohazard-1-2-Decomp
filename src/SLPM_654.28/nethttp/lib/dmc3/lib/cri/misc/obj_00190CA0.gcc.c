// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190CA0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00597E00 D_007184A8
#define func_00190CA0 op_label
#define func_00190CA8 OP_all_funcs

// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA0
int func_00190CA0() {
    return 0;
}

extern char D_00597E00[];


// src: DMC3 src/lib/cri/misc/obj_00190CA0.gcc.c func_00190CA8
int func_00190CA8() {
    return (int)D_00597E00;
}

int func_00190CB8();

extern char D_006459D0[];

extern char D_006459DC[];

void func_00190E98();

void func_00190D58();
