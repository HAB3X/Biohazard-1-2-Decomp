// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00190AC0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00180180 sfd_ReportError
#define func_00190BA8 SFVOM_Standby
#define func_00190BB0 SFVOM_Start
#define func_00190BB8 SFVOM_Stop
#define func_00190BE8 SFVOM_GetWrite
int func_00190B88();

int func_00190B90();

int func_00190B98();

int flmatTranspose33();


// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BA8
int func_00190BA8() {
    return 0;
}


// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB0
int func_00190BB0() {
    return 0;
}


// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BB8
int func_00190BB8() {
    return 0;
}

int func_00190BC0();

void func_00180180();


// src: DMC3 src/lib/cri/misc/obj_00190AC0.gcc.c func_00190BE8
void func_00190BE8(p0) int p0; {
    func_00180180(p0, 0xff000701);
}

int func_0017DF28();

int flFCVFcurveInterpolateLinear();

int func_00190C08();
