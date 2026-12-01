/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: unknown, end of netwk). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s8 D_0062E230[];
extern s8 D_0062E240[];
extern u8 D_0062E65B[];
int func_001AD470();
int func_001B39B0();
int free_channel_slots_4200_and_flush();

void func_005D3170(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xB)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D31C0(void) {
    if ((D_0062E230[0] != 6) && (D_0062E65B[0] == 0xD)) {
        D_0062E65B[0] = 0;
        D_0062E240[0] += 1;
    }
}

void func_005D3700(void) {
    func_001AD470();
    free_channel_slots_4200_and_flush(0x1B);
    func_001B39B0(7);
}
