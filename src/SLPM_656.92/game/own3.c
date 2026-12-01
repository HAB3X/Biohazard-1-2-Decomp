/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern u8 D_00386310[];
extern u8 D_00395720[];
extern u8 D_0071A000[];
extern s16 D_0071A004[];
extern s16 D_0071A006[];
extern u8 D_0071A008[];
extern u8 D_0071A075[];
s32 f2_func_006A4C70(u8 *);
s32 func_005400E0(u16, s32);
s32 func_00551590(s32, s32, s32);
s32 func_00588E30(void *);
s32 func_0058DD50(void *);
s32 func_0058EB60();
s32 func_005F4080();
s32 func_005F41F0(u8 *, u8 *);
s32 func_005F4B30(u8);
s32 func_005F4BE0(void *);
s32 func_005F4C10(void *);
s32 func_00639CE0(void *);
s32 func_00652B50(u8 *, s32);
s32 func_0067CA80();
s32 func_00688950(void *);
s32 func_00689F40();
s32 func_00692FA0(u8 *);
s32 func_006A0A90(u8 *);
s32 func_006A4720(u8 *);
s32 func_006A4980(u8 *);
s32 func_006CA760(u8 *);
u8 *func_006EFE00();
s32 func_006F1D20();
s32 func_006F8240();
s32 func_006F8330();
s32 func_006F8340();
s32 func_006F8350();
s32 func_006F8360();
s32 func_006F8370();
s32 func_006F8380();
s32 func_00703650();
s32 func_007036D0();
s32 func_007036F0();
s32 func_00703700();
s32 func_00703710();
s32 func_00703720();
s32 func_00703730();
s32 func_00703740();
s32 func_0070DE90();
s32 func_00712E00();
s32 func_00712EB0();
s32 func_00712FA0();
s32 func_00712FB0();
s32 func_00712FC0();
s32 func_00712FD0();
s32 func_00712FE0();
s32 func_00712FF0();
s32 func_00713BB0();
s32 func_00713C90();
s32 func_00713CB0();
s32 func_00713CC0();
s32 func_00713CD0();
s32 func_00713CE0();
s32 func_00713CF0();
s32 func_00713D00();

u8 func_0068C420(s32 arg0);
void func_0068C460(s32 arg0);
void func_006A0A10(u8 *arg0);
void func_006A46A0(u8 *arg0);
void func_006A4BF0(u8 *arg0);
void func_006A5660(u8 *arg0);
void func_006B45B0(u8 *arg0);
void func_006CA6E0(u8 *arg0);
void func_006EA2C0(void *arg0, void *arg1);
void func_006EAFC0(void *arg0);
void func_006ED870(u8 *arg0, u8 *arg1);
u8 *func_006ED8D0(s32 arg0, u8 *arg1);
s32 func_006EF5D0(u8 *arg0, u8 *arg1);
void func_006F1CB0(void *arg0, u8 arg1, u8 arg2);
void func_006F21D0(void *arg0);
void func_006F80B0(void *arg0);
void func_006F8DE0(void *arg0);
void func_006FB020(void *arg0);
void func_006FE870(void *arg0);
void func_00703560(void *arg0);
void func_00703840(void *arg0);
void func_007046A0(void *arg0);
s32 func_00707E90(s32 arg0, s32 arg1);
void func_00708D80(void *arg0);
void func_00709BF0(void *arg0);
void func_0070AB70(void *arg0);
void func_0070D200(void *arg0);
void func_0070DE40(void *arg0, u8 arg1, u8 arg2);
s32 func_0070FA20(void *arg0);
void func_00710190(void *arg0);
void func_00712D10(void *arg0);
void func_007131A0(void *arg0);
void func_00713AC0(void *arg0);
void func_00713EA0(void *arg0);

u8 func_0068C420(s32 arg0) {
    void *temp_v1;

    temp_v1 = D_00395720 + ((arg0 & 0xFF) << 6);
    if (*(s8 *)((u8 *)temp_v1 + 0) == 0) {
        return 0U;
    }
    return *(u8 *)((u8 *)temp_v1 + 5);
}

void func_0068C460(s32 arg0) {
    void *temp_a0;

    temp_a0 = D_00395720 + ((arg0 & 0xFF) << 6);
    if (*(s8 *)((u8 *)temp_a0 + 0) != 0) {
        *(s32 *)((u8 *)temp_a0 + 0x20) = (s32) (*(s32 *)((u8 *)temp_a0 + 0x20) & ~0x82);
        *(s8 *)((u8 *)temp_a0 + 0x1B) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x1C) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x27) = 0;
        *(s8 *)((u8 *)temp_a0 + 0x28) = 0;
        if ((*(s32 *)((u8 *)temp_a0 + 0x20) & 1) && (*(u8 *)((u8 *)temp_a0 + 1) == *(u16 *)0x3137BC)) {
            func_00688950(temp_a0);
        }
        func_0067CA80();
    }
}

void func_006A0A10(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_006A0A90(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006A46A0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_006A4720(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006A4BF0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        f2_func_006A4C70(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006A5660(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_00692FA0(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006B45B0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_006A4980(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006CA6E0(u8 *arg0) {
    s32 temp_v0;

    temp_v0 = func_005F4080();
    if (temp_v0 == 0) {
        func_006CA760(arg0);
        func_005F41F0(arg0, arg0 + 0x10C0);
        return;
    }
    if (temp_v0 == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        func_005F4B30(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    func_00652B50(arg0, 0);
}

void func_006EA2C0(void *arg0, void *arg1) {
    *(s16 *)((u8 *)arg1 + 0x1C) = (s16) *(s16 *)((u8 *)arg0 + 0x540);
    D_0071A004[0] = *(s16 *)((u8 *)arg0 + 0x540);
}

void func_006EAFC0(void *arg0) {
    D_0071A004[0] = (s16) *(f32 *)((u8 *)arg0 + 0x38);
}

void func_006ED870(u8 *arg0, u8 *arg1) {
    s32 temp_a1;
    s32 var_t0;

    var_t0 = 0;
    *(s16 *)((u8 *)arg1 + 0x1C) = (s16) *(s16 *)((u8 *)arg0 + 0x540);
    do {
        temp_a1 = var_t0 & 0xFFFF;
        var_t0 = (var_t0 + 1) & 0xFFFF;
        *(u8 *)((u8 *)((D_0071A000 + temp_a1)) + 0xA) = (u8) *(u8 *)((u8 *)((arg0 + temp_a1)) + 8);
    } while (var_t0 < 4);
    D_0071A004[0] = *(s16 *)((u8 *)arg0 + 0xC);
    D_0071A006[0] = *(s16 *)((u8 *)arg0 + 0x12);
    D_0071A008[0] = *(u8 *)((u8 *)arg0 + 0xC43);
}

u8 *func_006ED8D0(s32 arg0, u8 *arg1) {
    s32 temp_a0;
    s32 var_a2;
    u8 *temp_v0;

    temp_v0 = func_006EFE00();
    var_a2 = 0;
    if (temp_v0 == NULL) {
        return NULL;
    }
    do {
        temp_a0 = var_a2 & 0xFFFF;
        var_a2 = (var_a2 + 1) & 0xFFFF;
        *(u8 *)((u8 *)((temp_v0 + temp_a0)) + 8) = (u8) *(u8 *)((u8 *)((arg1 + temp_a0)) + 6);
    } while (var_a2 < 4);
    *(s16 *)((u8 *)temp_v0 + 0xC) = (s16) *(s16 *)((u8 *)arg1 + 0);
    *(s16 *)((u8 *)temp_v0 + 0x12) = (s16) *(s16 *)((u8 *)arg1 + 2);
    *(u8 *)((u8 *)temp_v0 + 0xC43) = (u8) *(u8 *)((u8 *)arg1 + 4);
    return temp_v0;
}

s32 func_006EF5D0(u8 *arg0, u8 *arg1) {
    *(D_00386310 + *arg0) = *arg1;
    return 0;
}

void func_006F1CB0(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8) *(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8) *(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_006F1D20();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

void func_006F21D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
}

void func_006F80B0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00689F40();
        break;
    case 1:
        func_006F8240();
        break;
    case 2:
        func_006F8380();
        break;
    case 3:
        func_006F8350();
        break;
    case 5:
        func_006F8330();
        break;
    case 6:
        func_006F8340();
        break;
    case 7:
        func_006F8360();
        break;
    case 4:
        func_006F8370();
        break;
    }
    func_00639CE0(arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}

void func_006F8DE0(void *arg0) {
    *(u16 *)((u8 *)arg0 + 0x546) = (u16) (*(u16 *)((u8 *)arg0 + 0x546) | 1);
}

void func_006FB020(void *arg0) {
    if (func_0058EB60() != 0) {
        *(s8 *)((u8 *)arg0 + 4) = 4;
    } else {
        *(s8 *)0x491359 = 3;
    }
    func_005400E0(*(u16 *)((u8 *)arg0 + 0x68), 0x3C);
    func_00588E30(arg0);
}

void func_006FE870(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0xF;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xC55) = 0;
}

void func_00703560(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00703650();
        break;
    case 1:
        func_007036D0();
        break;
    case 2:
        func_00703740();
        break;
    case 3:
        func_00703710();
        break;
    case 5:
        func_007036F0();
        break;
    case 6:
        func_00703700();
        break;
    case 7:
        func_00703720();
        break;
    case 4:
        func_00703730();
        break;
    }
    func_00639CE0(arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}

void func_00703840(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1168) = (s32) (*(s32 *)((u8 *)arg0 + 0x1168) + 1);
    *(s8 *)((u8 *)arg0 + 0xFEE) = 0;
    *(s8 *)((u8 *)arg0 + 0xFEF) = 0;
}

void func_007046A0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
    *(s16 *)((u8 *)arg0 + 0x546) = 0xF;
    *(u8 *)((u8 *)arg0 + 0x32) = 0xFF;
    *(s8 *)((u8 *)arg0 + 0xC55) = 0;
}

s32 func_00707E90(s32 arg0, s32 arg1) {
    func_00551590(2, ((arg1 & 0xFF) - 0x10) & 0xFF, arg0);
    return 2;
}

void func_00708D80(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 0xA;
    *(s8 *)((u8 *)arg0 + 9) = 0;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

void func_00709BF0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

void func_0070AB70(void *arg0) {
    *(s8 *)((u8 *)arg0 + 1) = 0;
}

void func_0070D200(void *arg0) {
    u8 *temp_a0;

    temp_a0 = D_0071A075 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60);
    *temp_a0 |= 0x10;
}

void func_0070DE40(void *arg0, u8 arg1, u8 arg2) {
    *(u8 *)((u8 *)arg0 + 0xBFC) = (u8) *(u8 *)((u8 *)arg0 + 8);
    *(u8 *)((u8 *)arg0 + 0xBFD) = (u8) *(u8 *)((u8 *)arg0 + 9);
    *(u8 *)((u8 *)arg0 + 8) = arg1;
    *(u8 *)((u8 *)arg0 + 9) = arg2;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
    func_0070DE90();
    *(s8 *)((u8 *)arg0 + 0xC54) = 1;
}

s32 func_0070FA20(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_v1;

    temp_f1 = *(f32 *)((u8 *)arg0 + 0x38);
    if (temp_f1 < (f32) 0x186A) {
        return 0;
    }
    if (!(temp_f1 <= (f32) 0x1AC2)) {
        return 0;
    }
    temp_f1_2 = *(f32 *)((u8 *)arg0 + 0x40);
    if (temp_f1_2 < (f32) 0x1996) {
        return 0;
    }
    var_v1 = 1;
    if (temp_f1_2 <= (f32) 0x1BEE) {
        var_v1 = 0;
    }
    return (s8) ((var_v1 ^ 1));
}

void func_00710190(void *arg0) {
    *(s8 *)((u8 *)arg0 + 8) = 1;
    *(s8 *)((u8 *)arg0 + 9) = 8;
    *(s8 *)((u8 *)arg0 + 0xA) = 0;
    *(s8 *)((u8 *)arg0 + 0xB) = 0;
}

void func_00712D10(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00712E00();
        break;
    case 1:
        func_00712EB0();
        break;
    case 2:
        func_00712FF0();
        break;
    case 3:
        func_00712FC0();
        break;
    case 5:
        func_00712FA0();
        break;
    case 6:
        func_00712FB0();
        break;
    case 7:
        func_00712FD0();
        break;
    case 4:
        func_00712FE0();
        break;
    }
    func_00639CE0(arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}

void func_007131A0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1168) = (s32) (*(s32 *)((u8 *)arg0 + 0x1168) + 1);
    *(s8 *)((u8 *)arg0 + 0xFEE) = 0;
    *(s8 *)((u8 *)arg0 + 0xFEF) = 0;
}

void func_00713AC0(void *arg0) {
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0xFEB);
    switch (temp_v0) {
    case 0:
        func_00713BB0();
        break;
    case 1:
        func_00713C90();
        break;
    case 2:
        func_00713D00();
        break;
    case 3:
        func_00713CD0();
        break;
    case 5:
        func_00713CB0();
        break;
    case 6:
        func_00713CC0();
        break;
    case 7:
        func_00713CE0();
        break;
    case 4:
        func_00713CF0();
        break;
    }
    func_00639CE0(arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}

void func_00713EA0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEC) = 0;
    *(s32 *)((u8 *)arg0 + 0x1168) = (s32) (*(s32 *)((u8 *)arg0 + 0x1168) + 1);
    *(s8 *)((u8 *)arg0 + 0xFEE) = 0;
    *(s8 *)((u8 *)arg0 + 0xFEF) = 0;
}
