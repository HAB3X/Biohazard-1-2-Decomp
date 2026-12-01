/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netaq/aq_leaf.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Small functions of the AQ session layer (netaq), decompiled by hand. */
#include "mh1/types.h"
void func_001CBCA0(int);
void func_001CBCB0(int);
extern s32 D_0023B9B8;
extern s8 D_003065CA[];

void func_007D4AC0(void);
void func_007D4AF0(void);

void func_007D4AC0(void) {
    func_001CBCA0(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}

void func_007D4AF0(void) {
    func_001CBCB0(D_0023B9B8);
    D_003065CA[0] = 0;
    D_003065CA[1] = 0;
}
