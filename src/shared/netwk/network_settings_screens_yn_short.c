/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, network settings screens (yn)). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;

extern s32 CurDevice;
int DeviceSelectInitialize();
int DeviceRollbackDriver();
int DeviceUpdateStatus();
extern s32 D_0023C22C;
extern s32 D_0023C230;
int func_001B4350();
int func_001B5F30();

void func_005C8190(void) {
    if (CurDevice != 0) {
        DeviceRollbackDriver();
    }
    DeviceSelectInitialize();
    DeviceUpdateStatus();
}

s32 func_005C8890(s32 arg0) {
    D_0023C22C = arg0;
    D_0023C230 = 0;
    func_001B5F30();
    func_001B4350(1);
    return 0;
}
