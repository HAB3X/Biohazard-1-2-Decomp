/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

s32 func_005446C0();
void unregister_render_callback(s32 *fn);
void func_001B9140(s32 n);
void cancel_profile_fade_clear_fullscreen(void);
void func_00542F70(void *w);
extern s32 func_00554870[];
extern u8 D_00311D53[];

s32 disabled_feature_query_zero(s32 id);
void func_00544B40(void);
void func_00546170(void);
s32 func_00546180(void);
void func_00546190(void);
s32 func_005461A0(void);
void func_005461B0(void);
s32 func_005461C0(void);
void func_00550C10(void);

/* Empty function. */
void func_00544B40(void) {
}

/* Empty function. */
void func_00546170(void) {
}

/* Calls func_005446C0 and returns its result. */
s32 func_00546180(void) {
    return func_005446C0();
}

/* Empty function. */
void func_00546190(void) {
}

/* Calls func_005446C0 and returns its result. */
s32 func_005461A0(void) {
    return func_005446C0();
}

/* Empty function. */
void func_005461B0(void) {
}

/* Calls func_005446C0 and returns its result. */
s32 func_005461C0(void) {
    return func_005446C0();
}

/* Empty function. */
void func_00550C10(void) {
}

/* A screen's start: func_00554870 as unregister_render_callback's, then step 0x70 set. */
void f2_func_00552C10(void *w) {
    unregister_render_callback(func_00554870);
    func_001B9140(3);
    cancel_profile_fade_clear_fullscreen();
    func_00542F70(w);
    *(s32 *)((u8 *)w + 0x70) = 1;
}

/* Returns bit 3 of the first unlock byte. */
s32 func_00551820(void) {
    return D_00311D53[0] & 8;
}

/* Sets a menu flag. */
void func_0055AF50(void *w) {
    *(s16 *)((u8 *)w + 0x453A) = 1;
}

/* Asks the disabled-feature query about feature 0x52 and returns the answer. Called, not jumped to: the original has a stack frame. */
#pragma tailcall off /* match: the compiler would turn the call into a jump */
s32 query_disabled_feature_52(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
