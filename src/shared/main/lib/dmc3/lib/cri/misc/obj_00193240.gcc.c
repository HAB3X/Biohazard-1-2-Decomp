// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00193240.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00193328 SFX_SetOutZoffset
#define func_00193420 SFXSET_SetTblPtn
#define func_00193428 SFXSET_GetTblPtn
void func_00193250();

int func_00193258();


// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193328
void func_00193328(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 44) = p1;
}

int func_00193330();

void func_00193338();

int flGetMatrixWithoutScale();

void func_00194070();

void func_00193348();

void func_00193A60();

void func_00193378();

void func_001926B8();

void func_00193398();

void func_001926D8();

void func_001933B0();

void func_00192710();

void func_00193408();


// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193420
void func_00193420(p0, p1) char *p0; int p1; {
    *(int *)(p0 + 56) = p1;
}


// src: DMC3 src/lib/cri/misc/obj_00193240.gcc.c func_00193428
int func_00193428(p0) char *p0; {
    return *(int *)(p0 + 56);
}

void func_00193430();

int func_00193438();

void func_00193440();

int func_00193448();

void func_00193450();

int func_00193458();
