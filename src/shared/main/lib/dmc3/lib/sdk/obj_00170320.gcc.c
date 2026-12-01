// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00170320.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001704B8 MPV_GetDctCnt
#define func_00170540 mpvlib_AllocLc

// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_001704B8
int func_001704B8(p0, p1, p2) char *p0; char *p1; char *p2; {
    int tmp0;
    p0 = (p0 + 120);
    tmp0 = *(int *)(p0 + 24);
    *(int *)(p1 + 0) = *(int *)(p0 + 24);
    *(int *)(p2 + 0) = *(int *)(p0 + 28);
    return tmp0;
}

void func_00170538();


// src: DMC3 src/lib/sdk/obj_00170320.gcc.c func_00170540
void func_00170540() {
}

void func_00170548();

extern char D_00634240[];

int func_00170618();
