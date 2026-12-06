// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_0013ED88 SFX_GetOutZoffset

// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_configured_sampling_frequency_candidate
int get_PS2RNA_configured_sampling_frequency_candidate(p0) char *p0;  {
    return *(int *)(p0 + 40);
}

// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c func_0013ED88
int func_0013ED88(p0) char *p0;  {
    return *(int *)(p0 + 44);
}

// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_configured_volume_attenuation_candidate
int get_PS2RNA_configured_volume_attenuation_candidate(p0) char *p0;  {
    return *(int *)(p0 + 48);
}
