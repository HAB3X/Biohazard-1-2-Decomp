// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0035e8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "godhand/include_asm.h"
#include "godhand/sfxlib.h"
#include "godhand/globals.h"

extern void *getElemInfPtr(int a0, int a1);
typedef struct Elem {
    char pad0[0x20];
    unsigned char codec;
} Elem;
extern int chkStmId(unsigned int id);
extern int isEnableVidFtr(int a0, Elem *a1);


// src: GODHAND src/cod/0035e8.c SFH_AnlyFtrFxType
int SFH_AnlyFtrFxType(int a0, int a1, int *a2) {
    void *s1;
    int s0;
    s0 = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    s1 = getElemInfPtr(a0, s0);
    if (s1 == 0) {
        return 0;
    }
    if (isEnableVidFtr(s0, s1) == 0) {
        return 0;
    }
    if (*(int *)((char *)a0 + 0xC) < 0xD2) {
        return 0;
    }
    *a2 = *(unsigned char *)((char *)s1 + 0x27);
    return 1;
}

__attribute__((section(".text.isEnableAudFtr")))
int isEnableAudFtr(int id, Elem *e);

__attribute__((section(".text.isEnableVidFtr")))
int isEnableVidFtr(int id, Elem *e);

__attribute__((section(".text.chkStmId")))
int chkStmId(unsigned int id);

__attribute__((section(".text.Obj35E8_StepCounter_EA60")))
void Obj35E8_StepCounter_EA60(char *a0);

__attribute__((section(".text.Obj35E8_SetField_68")))
void Obj35E8_SetField_68(char *a0, int a1);

__attribute__((section(".text.Obj35E8_SetField_6C")))
void Obj35E8_SetField_6C(char *a0, int a1);

__attribute__((section(".text.Obj35E8_SetIndirect_30_18")))
void Obj35E8_SetIndirect_30_18(char *a0, int a1);

__attribute__((section(".text.Obj35E8_SetIndirect_30_20")))
void Obj35E8_SetIndirect_30_20(char *a0, int a1);

__attribute__((section(".text.Obj35E8_SetIndirect_30_1C")))
void Obj35E8_SetIndirect_30_1C(char *a0, int a1);

__attribute__((section(".text.Obj35E8_SetField_70")))
void Obj35E8_SetField_70(char *a0, int a1);

extern void SFX_ShiftYccPtrByPix(void *a, int b, int c);
extern int func_0035F830(void *a, void *b);
extern void sfxcnv_ExecCnvFrmByCbFunc(void *a, void *b, int c, int d);
extern void sfxcnv_ExecFullAlphaByCbFunc(void *a, void *b, int c);
extern void SFXZ_MakeCnvZTbl(int a, int b, void *c);
extern void SFXA_MakeAlpLumiTbl(int a, int b, void *c);
extern void SFXA_MakeAlp3110Tbl(int a, int b, void *c);
extern void SFXA_MakeAlp3211Tbl(int a, int b, void *c);

__attribute__((section(".text.SFX_SetClipping")))
void SFX_SetClipping(void *self, SfxCtxArg *b, int c, int d, int e, int f);

extern int SFX_DecideTableAlph3(SfxTypeView *a, SfxModeView *b);

__attribute__((section(".text.SFX_MakeTable")))
void SFX_MakeTable(void *a, void *b, int mode);

__attribute__((section(".text.sfxcnv_MakeZTbl")))
void sfxcnv_MakeZTbl(SfxCtx *a, SfxCtxArg *b);

__attribute__((section(".text.func_0035EDC8")))
void func_0035EDC8(SfxCtx *a);

__attribute__((section(".text.func_0035EE98")))
void func_0035EE98(SfxCtx *a, SfxCtxArg *b);

__attribute__((section(".text.func_0035EEB8")))
void func_0035EEB8(SfxCtx *a, SfxCtxArg *b);

__attribute__((section(".text.func_0035EED8")))
void func_0035EED8(SfxCtx *a, SfxCtxArg *b);

__attribute__((section(".text.sfxcnv_MakeColAdjTbl")))
void sfxcnv_MakeColAdjTbl(SfxCtx *a);


__attribute__((section(".text.SFXCNV_MakeCcirFromY")))
void SFXCNV_MakeCcirFromY(unsigned char *t);

__attribute__((section(".text.sfxcnv_IsCnvUpHalf")))
int sfxcnv_IsCnvUpHalf(SfxTypeView *a);

__attribute__((section(".text.func_0035EF78")))
void func_0035EF78(SfxTypeView *a, SfxModeView *b, int c);
