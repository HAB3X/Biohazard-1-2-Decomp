#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_3B3394[];
extern f32 D_007177D0[];
extern f32 D_007177D4[];

/* Sets two values from a table by the record's kind, or clears them. */
void func_005596B0(void) {
    u32 k = *(u16 *)(D_3B3394 + (*(u8 *)0x3B31D3) * 0x198);

    if (k < 0xC) {
        (*(f32 *)0x475060) = D_007177D0[k * 2];
        (*(f32 *)0x475068) = D_007177D4[k * 2];
    } else {
        (*(u32 *)0x475060) = 0;
        (*(u32 *)0x475068) = 0;
    }
}
