// cc: ee-gcc2.96 -O2 -G0
/* From God Hand's decomp (god-hand-decomp, MIT): src/cod/0034e140.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "godhand/globals.h"

extern void *getElemInfPtr();
extern int isEnableVidFtr();
extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(void *);
extern int M2VERR_SetCode(int, unsigned int);
extern int Obj34D8_SetGlobalEE0B8_IfField48(void *);
extern void SFPLY_Stop(void *);

__attribute__((section(".text.SFMPV_RestoreCond")))
void SFMPV_RestoreCond(char *obj, int *arr, int count);


// src: GODHAND src/cod/0034e140.c SFH_AnlyFtrShcFixFlg
int SFH_AnlyFtrShcFixFlg(void *a0, int a1, int *out) {
    void *p;
    unsigned char k;
    unsigned char b;

    k = a1 & 0xFF;
    /* Outbreak's leaves the output alone until it is set */
    p = getElemInfPtr(a0, k);
    if (p == 0)
        return 0;
    if (isEnableVidFtr(k, p) == 0)
        return 0;
    b = (*(unsigned char *)((char *)p + 0x23)) & 0x10;
    *out = b != 0;
    return 1;
}

__attribute__((section(".text.func_0034E140")))
int func_0034E140(void);

__attribute__((section(".text.m2v_RequestStop")))
void m2v_RequestStop(void *a0);

__attribute__((section(".text.SFPTS_ReadPtsQue")))
int SFPTS_ReadPtsQue(char *p0, int index, unsigned int p2, long long *p3);

__attribute__((section(".text.SFD_Stop")))
int SFD_Stop(void *thisp);
