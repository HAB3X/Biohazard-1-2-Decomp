// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00149650.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00525B38 sfa_init_cnt
#define func_00149678 ADXRNA_SetStmHdInfo
#define func_00149698 SFA_Init
#define func_0015E6C0 PS2RNA_SetStmHdInfo
void func_0015DE48();

void func_00149650();


// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_0012C628
void func_0012C628() {
}

void func_00149670();

void func_0015E6C0();


// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149678
int func_00149678() {
    func_0015E6C0();
    return 0;
}

extern char D_00525B38[];


// src: DMC3 src/lib/cri/adx/obj_00149650.gcc.c func_00149698
int func_00149698() {
    int tmp0;
    tmp0 = (*(int *)(D_00525B38 + 0) + 1);
    *(int *)(D_00525B38 + 0) = (*(int *)(D_00525B38 + 0) + 1);
    return tmp0;
}

extern char D_00525B48[];

void func_00128488();

void func_00141208();

void func_001496C8();

void func_001496F8();
