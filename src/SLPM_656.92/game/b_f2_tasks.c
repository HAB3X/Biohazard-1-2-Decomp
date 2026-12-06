/* GAME.BIN (File 2 only): the two tasks that start a scenario sound for one room variant and then delete themselves. */

#include "common.h"

extern u16 D_003137BC[];
extern u8 D_0074ED10[];
extern u8 D_0074FF10[];

void func_005AAE20(u8 *a);
void func_005436F0(void *task);

/* match: a one-case switch gives the original's branch over the call (an if compiles to other branches). */
void func_006F8060(void *task) {
    switch (D_003137BC[0]) {
    case 6:
        func_005AAE20(D_0074ED10);
        break;
    }
    func_005436F0(task);
}

/* match: the same one-case switch. */
void func_006FDDF0(void *task) {
    switch (D_003137BC[0]) {
    case 0xE:
        func_005AAE20(D_0074FF10);
        break;
    }
    func_005436F0(task);
}
