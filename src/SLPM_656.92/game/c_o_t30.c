#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

void f2_func_006B5440(void);
void func_006B5E40(void *p);
extern void *D_24B228;

/* Starts the page for mode 0 or 1 unless the other is running; returns 1 if it started. */
s32 func_006BAB40(s32 mode) {
    (*(u8 *)0x49134E) = 1;
    if (mode == 0) {
        (*(u8 *)0x49134D) = 0;
        if ((*(u8 *)0x49134C) == 1) {
            return 0;
        }
        f2_func_006B5440();
        return 1;
    }
    if (mode == 1) {
        (*(u8 *)0x49134C) = 0;
        if ((*(u8 *)0x49134D) == 1) {
            return 0;
        }
        func_006B5E40(D_24B228);
        return 1;
    }
    return 0;
}
