// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00174FF0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001750D8 mwPlyChkSupply
#define func_001753D8 MWSFRNA_SetOutVol
#define func_001753F0 MWSFRNA_GetOutVol
#define func_00175408 MWSFRNA_SetOutPan
#define func_0017A958 MWSTM_GetStat
#define func_0017C4B0 SFD_GetOutVol
#define sfxcnv_MakeAlpFull SFD_SetOutPan
#define func_0017C638 SFD_SetOutVol
#define func_0018BA60 SFD_TermSupply
int func_0017A958();

void func_0018BA60();


// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001750D8
void func_001750D8(p0) char *p0; {
    int v0;
    int v1;
    int v2;
    v2 = *(int *)(p0 + 68);
    v0 = *(int *)(p0 + 64);
    v1 = v2;
    if (v2 != 0) {
        v2 = func_0017A958(v1);
        if (v2 == 3) {
            func_0018BA60(v0);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

void func_001751C8();

void func_001751A8();

void sfset_SetCondAll();

void func_001751C8();

void func_0017C5B8();

void func_001753C0();

void func_0017C638();


// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753D8
void func_001753D8(p0) char *p0; {
    func_0017C638(*(int *)(p0 + 64));
}

void func_0017C4B0();


// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_001753F0
void func_001753F0(p0) char *p0; {
    func_0017C4B0(*(int *)(p0 + 64));
}

void sfxcnv_MakeAlpFull();


// src: DMC3 src/lib/cri/adx/obj_00174FF0.gcc.c func_00175408
void func_00175408(p0) char *p0; {
    sfxcnv_MakeAlpFull(*(int *)(p0 + 64));
}
