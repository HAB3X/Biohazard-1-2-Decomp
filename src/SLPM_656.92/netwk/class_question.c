/* NETWK.BIN, File 2: the class question before entering a floor. */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"
#include "netwk_f2.h"

extern u8 D_0062DCEA[], D_0062DCEB[];

s32 input_pressed(s32);
s32 input_pressed_L(void);
s32 input_pressed_R(void);
void func_001B6F00(s32);
void func_00551170(s32);
void func_00550EC0(s32);
void func_00550F40(s32, void *);
void func_001BC8C0(s32);
s32 func_001BC8F0(void);
void net_action_if_link_ready(s32);

/* Asks the question about the floor's class (kind picks the wording) by pad or keyboard, then runs func_001BC8C0 and
   shows its result; returns 1 to enter, -1 to give up, 0 while asking. */
s32 func_005441A0(NetF2Work *w, s32 kind) {
    s32 r = 0;

    switch (w->unk11) {
    case 0:
        w->unk43C = 1;
        w->unk43F = 0;
        w->unk11++;
        if (kind != 0) {
            func_00550F40(-0x4A, &w->unk43C);
        } else {
            func_00550F40(-0x49, &w->unk43C);
        }
        break;
    case 1:
        if (input_pressed(0x40004) != 0 || D_0062DCEA[0] == 0x50 || (D_0062DCEA[0] == 0x2B && (D_0062DCEB[0] & 0x22))) {
            if (w->unk43C != 0) {
                func_001B6F00(0);
            }
            w->unk43C = 0;
        } else if (input_pressed(0x80008) != 0 || D_0062DCEA[0] == 0x4F || D_0062DCEA[0] == 0x2B) {
            if (w->unk43C == 0) {
                func_001B6F00(0);
            }
            w->unk43C = 1;
        } else if (input_pressed_L() != 0) {
            if (w->unk43C == 0) {
                w->unk11++;
                w->unk43F = 1;
                w->unk16 = 8;
                w->unk45A = 0;
            } else {
                func_00551170(0x4C);
                r = -1;
            }
            func_001B6F00(1);
        } else if (input_pressed_R() != 0) {
            r = -1;
            func_001B6F00(2);
            func_00551170(0x4C);
        }
        break;
    case 2:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk43F = 0;
            func_00551170(0x4C);
            func_001BC8C0(kind);
        }
        break;
    case 3:
        switch (func_001BC8F0()) {
        case 1:
            w->unk98E = 0;
            break;
        case 0:
            w->unk98E = 1;
            net_action_if_link_ready(3);
            if (kind != 0) {
                func_00550EC0(-0x4C);
            } else {
                func_00550EC0(-0x4D);
            }
            w->unk11++;
            w->unk16 = 0x5A;
            break;
        case -1:
            w->unk11 = 5;
            net_action_if_link_ready(3);
            func_00550EC0(-0x53);
            w->unk16 = 0x1E;
            break;
        }
        break;
    case 4:
        if (--w->unk16 < 0) {
            r = 1;
            func_00551170(0x4C);
            w->unk45A = r;
        }
        break;
    case 5:
        if (--w->unk16 < 0) {
            w->unk11++;
            w->unk16 = 0x5A;
        }
        break;
    case 6:
        w->unk16--;
        if (input_pressed(0x30) != 0 || w->unk16 < 0) {
            r = -1;
            func_00551170(0x4C);
            w->unk45A = 1;
        }
        break;
    }
    return r;
}
