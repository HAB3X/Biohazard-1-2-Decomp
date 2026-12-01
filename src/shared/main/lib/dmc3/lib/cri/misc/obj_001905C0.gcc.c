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
void func_0017D290();

void func_00180180();

int func_001803A0();

void func_00190910();

int func_001905C0();


// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906D0
int func_001906D0() {
    return 0;
}

int func_001906D8();

void func_001787B8();

void func_00178840();

int func_00190838();


// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001906E0
int func_001906E0(p0) int p0; {
    int tmp0;
    func_001787B8();
    tmp0 = func_00190838(p0);
    func_00178840(p0);
    return tmp0;
}


// src: DMC3 src/lib/cri/misc/obj_001905C0.gcc.c func_001907A8
int func_001907A8() {
    return 1;
}
