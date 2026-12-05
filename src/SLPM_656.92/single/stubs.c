/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

s32 func_007DCA20();
s32 func_0082A690();
s32 func_0082D030();
s32 func_0082D350();
s32 func_0082D690();
s32 func_0082D860();
s32 func_008316D0();

void func_007D4090(void);
void func_007DA6E0(void);
s32 func_007DD8D0(s32 arg0);
s32 func_007DDAA0(s32 arg0);
s32 func_007DDC40(s32 arg0);
s32 func_007DDC50(s32 arg0);
s32 func_007DDC60(s32 arg0);
s32 func_007DDC70(s32 arg0);
void func_007DDC80(s32 arg0);
s32 func_007EB990(void);
s32 func_007EC720(s32 arg0);
void func_007EDE80(void);

void func_007D4090(void) {
}

void func_007DA6E0(void) {
}

s32 func_007DD8D0(s32 arg0) {
    return func_0082D030(arg0);
}

s32 func_007DDAA0(s32 arg0) {
    return func_0082D350(arg0);
}

s32 func_007DDC40(s32 arg0) {
    return func_0082D860(arg0);
}

s32 func_007DDC50(s32 arg0) {
    return func_0082D860(arg0);
}

s32 func_007DDC60(s32 arg0) {
    return func_0082D030(arg0);
}

s32 func_007DDC70(s32 arg0) {
    return func_0082D690(arg0);
}

void func_007DDC80(s32 arg0) {
    func_007DDAA0(arg0);
}

s32 func_007EB990(void) {
    return 0;
}

s32 func_007EC720(s32 arg0) {
    return func_007DCA20(arg0);
}

void func_007EDE80(void) {
}
