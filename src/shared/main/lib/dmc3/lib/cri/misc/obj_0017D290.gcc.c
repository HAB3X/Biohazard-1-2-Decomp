// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_0017D290.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define SFX_GetMaxAlpha SFBUF_RingGetRead
#define SFXSUD_Init sfbuf_RingGetSub
int func_0017D320();

void SFXSUD_Init();

void func_0017D348();


// src: DMC3 src/lib/cri/misc/obj_0017D290.gcc.c SFX_GetMaxAlpha
void SFX_GetMaxAlpha(p0, p1, p2) int p0; int p1; int p2; {
    SFXSUD_Init(p0, p1, p2, 1);
}
