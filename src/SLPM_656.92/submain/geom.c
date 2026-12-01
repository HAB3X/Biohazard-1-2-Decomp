/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/submain/geom.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "common.h"
#include "model.h"
void clr_eft_work(void);
void func_001AEC40(void (*fn)(void));
void func_001AEC40(void (*fn)(void));
void func_001B3920(void);
void func_001B3920(void);
void func_00341AF0(void);

void func_00344C80(void);

void func_00344C80(void) {
    clr_eft_work();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}
