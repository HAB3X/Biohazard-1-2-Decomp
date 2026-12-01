/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, between netcnfif and the memory card code). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0062E230[];
extern s8 D_0062E23F[];
extern u8 D_0062E65B[];

void func_005D0820(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0x1A)) {
        D_0062E65B[0] = 0;
        D_0062E23F[0] += 1;
    }
}
