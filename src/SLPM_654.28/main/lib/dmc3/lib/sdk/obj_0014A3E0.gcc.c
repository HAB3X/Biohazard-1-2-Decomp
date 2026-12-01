// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014A3E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0014A850 SFX_SetColAdj
#define func_0014A858 SFX_GetColAdj
extern char D_00525B48[];

int func_0014A490();

int func_0014A7C8();

int func_0014A828();

int func_0014A830();

void func_00141E08();

void func_0014A838();


// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A850
void func_0014A850(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 52) = p1;
}


// src: DMC3 src/lib/sdk/obj_0014A3E0.gcc.c func_0014A858
int func_0014A858(p0) char *p0; {
    return *(int *)(p0 + 52);
}

void func_0014A860();

int func_0014A868();

void func_00141B20();

void func_0014A870();
