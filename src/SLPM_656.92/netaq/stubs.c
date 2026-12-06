/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"

void func_007D5210(void *, char *, char *, char *);

/* Jumps to func_007D5210 with the same four arguments. */
void func_00823050(void *r, char *a, char *b, char *c) {
    func_007D5210(r, a, b, c);
}

s32 func_007D6D50(void);

s32 func_007D6D50(void) {
    return 0;
}
