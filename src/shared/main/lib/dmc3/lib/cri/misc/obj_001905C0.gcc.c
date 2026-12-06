// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001905C0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define func_001906D0 SFUO_Init
#define func_001906E0 SFUO_ExecServer
#define func_001907A8 sfuo_IsTerm
#define func_00190838 sfuo_OutputServer

// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0
int func_001906D0()  {
    return 0;
}

void Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate();

void Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate();

int func_00190838();

// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0
int func_001906E0(p0) int p0;  {
    int tmp0;
    Sofdec_latch_component_eight_word_four_from_input_flag114C_candidate();
    tmp0 = func_00190838(p0);
    Sofdec_latch_component_eight_word_zero_from_input_flag1148_candidate(p0);
    return tmp0;
}

// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8
int func_001907A8()  {
    return 1;
}
