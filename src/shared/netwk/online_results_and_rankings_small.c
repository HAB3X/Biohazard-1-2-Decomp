/* Small functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: outbreak, online results and rankings). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0062F1D7[];
extern s32 D_0023C1D0;
extern s32 D_0023C1CC;
extern s16 D_0023C1F8;
int func_00599AE0();
extern s8 D_0023C1F0;
extern s16 D_0023C1EC;
extern s8 D_0023BD3C;
int func_005BDD00();
extern s32 D_0023C1E4;
extern s8 D_0062E6C8[];
extern s8 D_0062E6C9[];
extern s8 D_0062E6CA[];
extern s8 D_0062E6CB[];

s8 func_005A9920(void) {
    return D_0062F1D7[0];
}

s8 func_005B68A0(void) {
    return D_0062F1D7[0];
}

void func_005B9490(void) {
    D_0023C1D0 = 0;
    D_0023C1CC = 0;
}

void func_005BC0B0(void) {
    D_0023C1F8 = (s16) (D_0023C1F8 + 1);
}

void func_005BC0C0(void) {
    func_00599AE0();
}

void func_005BC160(void) {
    D_0023C1F0 = 0;
    D_0023C1EC = 0;
}

void func_005BCA60(void) {
    func_005BDD00();
    D_0023BD3C = 2;
}

void func_005BCE10(s8 *arg0) {
    *arg0 += 1;
    D_0023C1E4 = 0x4650;
}

void func_005BE050(s32 *arg0) {
    *arg0 = 0xD2F0;
}

s8 func_005BE100(void) {
    if (D_0062E6C8[0] != 0) {
        return D_0062E6C9[0];
    }
    return D_0062E6CA[0];
}

s8 func_005BE130(void) {
    return D_0062E6CB[0];
}
