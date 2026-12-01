/* File 2's own functions (no File 1 twin), first drafted with m2c, matching. Names and types are placeholders until
   someone works out what they do. */
#include "common.h"

extern s32 D_008534C0[];
s32 func_007E5380();
s32 func_007E55A0(s32);
s32 func_007E5A60(s32);
s32 func_007E9AD0(u8 *, s32);
s32 func_008232F0(u8 *);
s32 func_0082A6D0(u8 *);
s32 func_0082BE60(u8 *);

s32 func_007D5ED0(void);
void func_007E5340(s32 arg0);
void func_007E99D0(u8 *arg0);

s32 func_007D5ED0(void) {
    return D_008534C0[0] != 0;
}

void func_007E5340(s32 arg0) {
    if (arg0 != 0) {
        func_007E5380();
        func_007E55A0(arg0);
        func_007E5A60(arg0);
    }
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
