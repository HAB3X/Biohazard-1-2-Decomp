/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, browser and portal pages). */
#include "mh1/types.h"
typedef long long s64;
typedef unsigned long long u64;
extern s8 D_003065BB[];

int b_camera_reset__Fv();
int func_001B39B0();
int func_00712920();
int func_00571270();
int func_00571790();
int func_00571A60();
int func_00571FD0();
int func_005723F0();
int func_005727B0();
int func_00572C30();
int func_005732C0();
int func_00573BC0();
int func_005765A0();

void func_00561350(void) {
    b_camera_reset__Fv();
    func_00712920();
    D_003065BB[0] = 0;
    func_001B39B0(7);
}

void func_00565C00(void) {
    func_005765A0(3);
    func_005765A0(4);
    func_005765A0(3);
    func_00571270(1);
    func_00571790(1);
    func_00571A60(1);
    func_00571FD0(1);
    func_005723F0(1);
    func_005727B0(1);
    func_00572C30(1);
    func_005732C0(1);
    func_00573BC0(1);
}
