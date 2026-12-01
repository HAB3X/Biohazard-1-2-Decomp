// cc: ee-gcc2.96 -O1 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00164B80.gcc_o1.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00164C88 M2VHDEC_Init

// src: DMC3 src/lib/sdk/obj_00164B80.gcc_o1.c func_00164C88
int func_00164C88() {
    int v0;
    v0 = 63;
    do {
        v0 = (v0 + -32);
    } while (v0 >= 0);
    return v0;
}

int func_00164D30();

void func_00164D58();
