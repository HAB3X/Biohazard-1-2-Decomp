// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001493A0 MPSGET_Init
#define func_001493A8 ADXRNA_SetOutPan
#define func_0015D820 set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate

// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

void func_0015D820();


// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
void func_001493A8() {
    func_0015D820();
}
