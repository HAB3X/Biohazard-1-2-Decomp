/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/boottask.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "task.h"
/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */

void func_001BACB0(Task *t);
void func_005940A0(Task *t);
void func_00594270(Task *t);
void func_001BAE10(Task *t);
void Obj_FreeAll(Task *t);
void em_erase(Task *t);
void func_001B8D00(Task *t);

void func_00594050(Task *t);
void func_00594220(Task *t);

void func_00594050(Task *t) {
    switch (t->step) {
    case 0:
        func_005940A0(t);
        break;
    case 1:
        em_erase(t);
        break;
    }
}

void func_00594220(Task *t) {
    switch (t->step) {
    case 0:
        func_00594270(t);
        break;
    case 1:
        Obj_FreeAll(t);
        break;
    }
}
