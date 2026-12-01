// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/003264c8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define func_0031DE10 __muldi3
#define func_003B7FE0 __divdi3
#include "godhand/globals.h"

extern volatile int D_003CF9E8;
extern char D_003CF9F0;
extern void func_003A52F0(void *, int, int);
extern void ADXB_Init(void);
extern long long func_0031DE10(long long, long long);
extern long long func_003B7FE0(long long, long long);
extern void SfErrSlot_report(int);
extern int Obj35C0_GetIndexed_1F30_C338(int, int);
extern int Obj35D0_ReturnOne_D0D0(int);
extern void Obj35C0_SetIndexed_1F30_C320(int, int, int);
extern int Obj35C0_GetIndexed_1F34_C368(char *a0, int a1);
extern int sfvom_IsTerm(char *a0);
extern void Obj35C0_SetIndexed_1F34_C350(char *a0, int a1, int a2);
extern int Obj35D0_ReturnOne_D428(char *a0);
extern void Obj34D8_SetFields_0_4(char *a0, int a1, int a2);
extern int Obj34D8_SetGlobalEE0B8_IfField48(char *a0);
extern struct ADX_BASIC;
extern void adxb_ResetAinf(struct ADX_BASIC *self);
extern int ADXB_CheckAu(int);
extern int sfhds_CallS(int, int, void *);
extern int SFH_IsEffFtrInf(int, int, int *);
extern int SFH_AnlyElemCodecVid();
extern int SFH_AnlyElemBitRate();
extern int SFH_AnlyElemPicRate();
extern int SFH_AnlyFtrColType();
extern int SFH_AnlyFtrPicType();
extern int SFH_AnlyFtrFixFlg();
extern int SFH_AnlyFtrShcFixFlg();
extern int SFH_AnlyFtrExpand();
extern int SFH_AnlyFtrGopN();
extern int SFH_AnlyFtrGopM();

__attribute__((section(".text.ADXSJD_Finish")))
void ADXSJD_Finish(void);

__attribute__((section(".text.ADXSJD_Init")))
int ADXSJD_Init(void);


// src: GODHAND src/cod/003264c8.c SFTST_GoNextFrame
void SFTST_GoNextFrame(char *a0, char *a1) {
    long long r, r2;
    if (*(int *)(a0 + 0xC) == 0) {
        r = func_0031DE10(*(long long *)(a0 + 0x130), *(long long *)(a1));
        r2 = func_003B7FE0(r, *(long long *)(a1 + 8));
        *(long long *)(a0 + 0x128) += r2;
    }
}

__attribute__((section(".text.func_0034DD70")))
int func_0034DD70(int a0, int a1);

__attribute__((section(".text.func_0035D050")))
void func_0035D050(int a0);

__attribute__((section(".text.func_0035D2E0")))
void func_0035D2E0(char *a0);

__attribute__((section(".text.func_0035D3A8")))
void func_0035D3A8(char *a0);

__attribute__((section(".text.func_0034DE20")))
int func_0034DE20(char *a0, int a1, int a2);

__attribute__((section(".text.ADXB_DecodeHeader")))
int ADXB_DecodeHeader(int a0, int a1, int a2);

__attribute__((section(".text.sfhds_AnlyVideo")))
void sfhds_AnlyVideo(int a0, int a1, int *obj);
