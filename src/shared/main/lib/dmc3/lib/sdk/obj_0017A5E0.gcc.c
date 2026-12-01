// cc: ee-gcc2.96 -O2 -G0
/* From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0017A5E0.gcc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001758A8 mwPlySaveRsc
#define func_001758C0 mwPlyRestoreRsc
#define func_00179980 MWSFSVM_GotoIdleBorder
#define func_001799F0 MWSFSVR_CheckForceSvrBdr
#define SFX_CnvFrmARGB8888 MWSFD_SetReqSvrBdrHn
#define func_0017A5E0 mwlSfdSleepDecSvr
#define func_0017A630 MWSTM_Init
#define func_0017A638 MWSTM_InitStatic
void func_001758A8();

void func_001758C0();

void func_00179980();

void func_001799F0();

void SFX_CnvFrmARGB8888();


// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A5E0
void func_0017A5E0(p0) int p0; {
    func_001758A8();
    SFX_CnvFrmARGB8888(p0, 1);
    func_00179980();
    SFX_CnvFrmARGB8888(p0, 0);
    func_001758C0();
    func_001799F0(p0);
}


// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A630
int func_0017A630() {
    return 0;
}


// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A638
int func_0017A638() {
    return 0;
}

int func_0017A640();

int func_0017A648();

int func_0017A678();

void func_0017A768();
