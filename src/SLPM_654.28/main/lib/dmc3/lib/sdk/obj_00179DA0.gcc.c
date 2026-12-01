// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00179DA0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_0017A4E8 SFX_SetSplitField
#define func_0017A4F0 SFX_GetSplitField
void func_0017A080();

int func_0017A060();

extern char D_0053EE28[];

void func_00179E30();

void func_0017A4E8();

void SFXA_MakeAlp3Tbl();

int func_00189CF0();

void func_00189D80();

int func_0017A3A8();

int sfxalp_InitHn();

void func_0017A240();

void func_0017A488();


// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4E8
void func_0017A4E8(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 100) = p1;
}


// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4F0
int func_0017A4F0(p0) char *p0; {
    return *(int *)(p0 + 100);
}

void SFXA_MakeAlp3Tbl();

int func_0017A500();

int func_0017A590();

int func_0017A4C8();

int func_0017A5B8();
