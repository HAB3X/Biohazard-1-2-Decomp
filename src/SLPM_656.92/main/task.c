/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/task.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "sce.h"
#include "task.h"
#include "options.h"
void D_00594220(Task *t);
s32 func_001AF500(void);

void func_001B6630(void (*fn)(Task *), s16 slot);
void func_001B67C0(s8 ovl, s8 ovl2);
void func_001B7A10(void);

void func_001B7A10(void) {
    func_001AF500();
    func_001B6630(D_00594220, 4);
    func_001B67C0(3, 9);
}
