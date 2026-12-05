/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/netwk/online_results_and_rankings_short.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online results and rankings). */
#include "mh1/types.h"
extern u8 D_0062E65B[];
extern s8 D_0062E240[];
extern s8 D_0062E23F[];
extern s8 D_0062E230[];
extern s8 D_0062E242[];
extern s8 D_006354A2[];

void func_00545B30(void);
void func_005AA770(void);
void func_005AA7C0(void);
void func_005AE320(void);
void func_005C8110(void);
void func_005D2EA0(void);
void func_005D2EF0(void);

void func_00545B30(void) {
    if (D_0062E230[0] != 6) {
        D_006354A2[0] += 1;
    }
}

void func_005AA770(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xc)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005AA7C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xe)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005AE320(void) {
    if (D_0062E230[0] != 6) {
        D_0062E242[0] += 1;
    }
}

void func_005C8110(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0x1b)) {
        D_0062E65B[0] = 0;
        D_0062E23F[0] += 1;
    }
}

void func_005D2EA0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xc)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D2EF0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xe)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}
