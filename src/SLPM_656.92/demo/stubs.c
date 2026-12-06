/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

s32 func_005446C0();
void unregister_first_render_callback_and_compact(s32 *fn);
void func_001B9140(s32 n);
void cancel_profile_fade_and_clear_fullscreen_fade_candidate(void);
void func_00542F70(void *w);
extern s32 func_00554870[];
extern u8 D_00311D53[];

void func_00544B40(void);
void func_00546170(void);
s32 func_00546180(void);
void func_00546190(void);
s32 func_005461A0(void);
void func_005461B0(void);
s32 func_005461C0(void);
void func_00550C10(void);

void func_00544B40(void) {
}

void func_00546170(void) {
}

s32 func_00546180(void) {
    return func_005446C0();
}

void func_00546190(void) {
}

s32 func_005461A0(void) {
    return func_005446C0();
}

void func_005461B0(void) {
}

s32 func_005461C0(void) {
    return func_005446C0();
}

void func_00550C10(void) {
}

/* A screen's start: func_00554870 as unregister_first_render_callback_and_compact's, then step 0x70 set. */
void f2_func_00552C10(void *w) {
    unregister_first_render_callback_and_compact(func_00554870);
    func_001B9140(3);
    cancel_profile_fade_and_clear_fullscreen_fade_candidate();
    func_00542F70(w);
    *(s32 *)((u8 *)w + 0x70) = 1;
}

s32 func_00551820(void) {
    return D_00311D53[0] & 8;
}

void func_0055AF50(void *w) {
    *(s16 *)((u8 *)w + 0x453A) = 1;
}
