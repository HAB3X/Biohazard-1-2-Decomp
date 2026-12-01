// cc: ee-gcc2.96 -O2 -G8
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00172D50 mwPlyGetFrmSync
#define func_00172DA0 MWSFD_GetFrmSync
#define func_00175E88 MWSFD_IsEnableHndl
#define func_001798E8 MWSFSVM_Error
extern char D_002208A0[];

void func_00172DA0();

int func_00175E88();

void func_001798E8();


// src: DMC3 src/lib/cri/sofdec/obj_00172CD0.gcc_g8.c func_00172D50
int func_00172D50(p0) int p0; {
    int v0;
    int tmp0;
    tmp0 = func_00175E88();
    v0 = p0;
    if (tmp0 == 0) {
        func_001798E8(D_002208A0);
        return 0;
    } else {
        func_00172DA0(v0);
        return;
    }
}
