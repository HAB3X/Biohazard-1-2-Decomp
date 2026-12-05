/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"
#include "object.h"
#include "item.h"

typedef struct {
    f32 x, y, z;
} Point3;

extern u8 *D_0024B518;
extern u8 D_003FFCA0[][0xDB0];
extern s16 *D_00725530[];
extern u8 D_0049135A[];
extern u8 D_003967F4[][0x3C];   /* ItemSlot 0x24 on */
extern ItemSlot D_003967D0[];
extern DrawObjFull D_00476DD0[];
extern f32 D_002492A4;
void func_007D4900(void);
void func_007D50F0(void);
void func_00838070(void);
s32 func_007E37F0(f32 *p);
u16 func_001ADEF0(s32 a);
void func_0082A690(DrawObjFull *o, u16 v);
s32 func_00823780(DrawObjFull *o);
void func_00823340(DrawObjFull *o, s32 a);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
u8 func_00836150(DrawObjFull *o, u8 item);
s32 func_008360C0(DrawObjFull *o, u16 id);
void func_00834E60(DrawObjFull *o, u8 item, u8 v);
void func_007E5A60(DrawObjFull *o);

extern s32 D_008534C0[];
s32 func_007E9AD0(u8 *, s32);
s32 func_008232F0(u8 *);
s32 func_0082A6D0(u8 *);
s32 func_0082BE60(u8 *);

s32 func_007D5ED0(void);
void func_007E99D0(u8 *arg0);

/* Runs the step D_0024B518 asks for: 1 func_007D4900 or func_007D50F0, 2 func_00838070. */
void func_007D4890(void) {
    if (D_0024B518 != NULL) {
        if (D_0024B518[0] == 1) {
            if (D_0024B518[1] == 0) {
                func_007D4900();
            } else {
                func_007D50F0();
            }
            return;
        }
        if (D_0024B518[0] == 2) {
            func_00838070();
        }
    }
}

s32 func_007D5ED0(void) {
    return D_008534C0[0] != 0;
}

/* Flags the partner (unk1048 & 2) when its watched character isn't the enemy unk106E names. */
void func_007E2270(DrawObjFull *o) {
    if ((u8)o->unk106E == 0xFF) {
        o->unk1048 |= 2;
    } else if (D_003FFCA0[(u8)o->unk106E] != (u8 *)o->unk1068) {
        o->unk1048 |= 2;
    }
}

/* Without a target (0x106E) and with func_007E37F0 at its place: half the time. */
s32 func_007E3A20(DrawObjFull *o) {
    f32 p[4];

    *(Point3 *)p = *(Point3 *)o->unk38;
    if (FIELD(o, u16, 0x106E) != 0) {    /* (File 2; object.h has no field there) */
        return 0;
    }
    if (func_007E37F0(p) == 0) {
        return 0;
    }
    return func_001ADEF0(1) % 100 < 50;
}

/* For each of the four items on the partner (unkC84) other than the one in hand: loads the first of
   0x101-0x105 its kind (0x18-0x1B) allows. */
void func_007E5A60(DrawObjFull *o) {
    s32 i;
    u8 it;
    s16 kind;
    s32 j;
    s32 n;
    u8 r;

    for (i = 0; i < 4; i++) {
        it = o->unkC84[i];
        if (it != 0 && it != o->unkC7C) {
            kind = D_003967D0[it].unk6;
            if (kind >= 0x17 && kind < 0x1C && kind != 0x17) {
                n = kind - 0x17;
                for (j = 0; j < 5; j++) {
                    r = func_008360C0(o, j + 0x101);
                    if (j < n) {
                        func_00834E60(o, it, r);
                        break;
                    }
                }
            }
        }
    }
}

/* Of list's items 0x1A2-0x1A4, the one with the least func_00836150; -1 without. */
s8 func_007E85E0(DrawObjFull *o, u8 *list, s32 n) {
    s32 i;
    s8 best = -1;
    u8 low = 0xFF;
    u8 it;
    u16 kind;
    u8 v;

    for (i = 0; i < n; i++) {
        it = list[i];
        if (it != 0) {
            kind = D_003967D0[it].unk6;
            if ((u32)(kind - 0x1A2) <= 1 || kind == 0x1A4) {
                v = func_00836150(o, it);
                if (v < low) {
                    low = v;
                    best = i;
                }
            }
        }
    }
    return best;
}

/* What the first player is told about item (its D_003967F4 count 0 or less) by status and health. */
u8 func_007E8AD0(DrawObjFull *o, u8 item) {
    f32 hp;
    s32 status;
    u8 r = 0;

    if (*(s16 *)D_003967F4[item] > 0) {
        return 0;
    }
    hp = (f32)D_00476DD0[0].unk544 / (f32)D_00476DD0[0].unk546;
    status = D_00476DD0[0].unkBA0;
    if (status & 2) {
        r = Char_FindItemSlot(o, 0x137);
    } else if (hp <= D_002492A4) {
        r = Char_FindItemSlot(o, 0x136);
    } else if (status & 1) {
        r = Char_FindItemSlot(o, 0x13A);
    }
    return r;
}


void func_007E99D0(u8 *arg0) {
    s32 var_a1;
    u8 *temp_a0;

    var_a1 = 0;
    *(s32 *)((u8 *)arg0 + 0xF90) = 0;
    *(s32 *)((u8 *)arg0 + 0xF88) = 0;
    *(s32 *)((u8 *)arg0 + 0xF94) = 0;
    do {
        temp_a0 = arg0 + (var_a1 * 8);
        var_a1 += 1;
        *(s16 *)((u8 *)temp_a0 + 0xFA8) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAA) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAC) = 0;
        *(s16 *)((u8 *)temp_a0 + 0xFAE) = 0;
    } while (var_a1 < 2);
    *(s8 *)((u8 *)arg0 + 0x100E) = 1;
    *(s8 *)((u8 *)arg0 + 0x100F) = 0;
    *(s8 *)((u8 *)arg0 + 0x10BC) = 0;
    if ((*(u8 *)0x3137B2 == 0) && (*(u8 *)((u8 *)arg0 + 0x100D) == 0) && (*(u8 *)((u8 *)arg0 + 0xBE8) == 0) && (*(u8 *)0x49135D == 0) && !(*(s32 *)((u8 *)arg0 + 0xBB8) & 0x40)) {
        func_007E9AD0(arg0, var_a1);
        if (*(u16 *)((u8 *)arg0 + 0x10BA) & 0x800) {
            *(u16 *)((u8 *)arg0 + 0x546) = (u16) (*(u16 *)((u8 *)arg0 + 0x546) | 4);
        }
        func_008232F0(arg0);
        if (*(u8 *)((u8 *)arg0 + 0x1077) != 0) {
            func_0082BE60(arg0);
            return;
        }
        func_0082A6D0(arg0);
    }
}

/* The partner's thinking step 0xB: waits for unkFF8 to clear, then picks by 0xCBE. */
s32 func_007EDB70(DrawObjFull *o) {
    if (o->unkFFC[0] == 0) {
        o->unkFFC[0]++;
        func_0082A690(o, 0xB);
    }
    if (o->unkFF8 == 0) {
        if (o->unk1096 != 0 && func_00823780(o) != 0) {
            return 1;
        }
        switch (FIELD(o, u16, 0xCBE)) {    /* (File 2) */
        case 0x3201:
        case 0x2B02:
        case 0xA0:
            func_00823340(o, 3);
            break;
        case 0x2CF4:
        default:
            func_00823340(o, 0);
            break;
        }
    }
    return 0;
}

/* Of D_00725530's row, which of four columns is greatest for p's id (Char_FindItemSlot 0x19E on). */
s32 func_007EE0E0(DrawObjFull *o, u8 *p) {
    u32 i;
    s32 who;
    s16 *tbl = D_00725530[D_0049135A[0] & 3];
    s16 best;
    s32 n;

    if (p == NULL) {
        return 0;
    }
    n = FIELD(p, s16, 0x62);
    best = tbl[n];
    who = 0;
    for (i = 0; i < 4; i++) {
        if (best < tbl[i * 8 + n]) {
            best = tbl[i * 8 + n];
            who = i;
        }
    }
    return Char_FindItemSlot(o, who + 0x19E);
}
