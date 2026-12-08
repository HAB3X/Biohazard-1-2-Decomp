#include "common.h"
#include "gamedecl.h"

s32 f2_func_00688010(void *arg0);

/* Tells whether the actor's slot is in state 1, once its countdown is at or below zero. */
s32 f2_func_00688010(void *arg0) {
    if (*(s16 *)((u8 *)arg0 + 0x540) > 0) {
        return 0;
    }
    return *(D_0071A074 + (*(u8 *)((u8 *)arg0 + 0xBB0) * 0x60)) == 1;
}
