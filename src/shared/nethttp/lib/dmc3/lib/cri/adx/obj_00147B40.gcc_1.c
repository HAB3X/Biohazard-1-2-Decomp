// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147B40.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0051E1F8 D_00718604
#define func_00147F78 R_locked_add_get_cb
void func_0010DBE0();

int func_0010DC50();

int func_00147B40();

extern char D_0051E1F8[];


// src: DMC3 src/lib/cri/adx/obj_00147B40.gcc.c func_00147F78
int func_00147F78() {
    return *(int *)D_0051E1F8;
}
