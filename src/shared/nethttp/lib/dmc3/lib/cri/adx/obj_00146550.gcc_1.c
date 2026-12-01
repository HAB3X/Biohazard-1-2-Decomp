// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00146550.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0051AEA0 D_00718724
#define func_001467C0 RSA_set_ASN1_OCTET_sign_cb
extern char D_00590B30[];

void func_001446F0();

int func_00146550();

extern char D_00590B60[];

int func_00146580();

extern char D_0051AEA0[];


// src: DMC3 src/lib/cri/adx/obj_00146550.gcc.c func_001467C0
void func_001467C0(p0) int p0; {
    *(int *)D_0051AEA0 = p0;
}
