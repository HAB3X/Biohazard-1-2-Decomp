/* File 2's own functions (no File 1 twin) that compile from the C of File 1 functions in src/shared/main/boottask.c,
   renamed and pointed at File 2's own callees and data. The declarations and notes below are that file's. */
#include "task.h"
/* The first task: started by the frame loop, it loads SUBMAIN.BIN and starts the game. */

void func_001BACB0(Task *t);
void func_005940A0(Task *t);
void forward_frontend_transition_task_to_substate_runner_candidate(Task *t);
void Obj_FreeAll(Task *t);
void em_erase(Task *t);
void func_001B8D00(Task *t);

void func_00594050(Task *t);
void func_00594220(Task *t);
void func_00594270(Task *t);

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

extern u16 D_003065AA[];
extern s16 D_0031F866[], D_0031F868[];
extern s32 D_0023C270;
void set_resident_callback_slot_cleanup_function_candidate(s32, void *);
void func_001B39B0(s32);
void configure_network_backend_mode_1_11(void);
void func_008229F0(void);
void func_00594390();
void halt_baddata_stub(void);
void func_005431E0(void);
s32 internet_connect_minimum_cleanup(void);

/* The boot task's network step: connects, then hands the result to the task's next state. */
void func_00594270(Task *t) {
    s32 r;

    switch (t->sub) {
    case 0:
        t->sub++;
        D_003065AA[0] = 0xFFFF;
    case 1:
        set_resident_callback_slot_cleanup_function_candidate(4, func_00594390);
        func_001B39B0(7);
        if (D_0023C270 == 0) {
            configure_network_backend_mode_1_11();
            D_0023C270 = 1;
        }
        halt_baddata_stub();
        func_008229F0();
        t->sub++;
        break;
    case 2:
        if ((r = internet_connect_minimum_cleanup()) != 0) {
            t->step++;
            t->sub = 0;
            D_0031F866[0] = 0x64;
            D_0031F868[0] = r;
            func_005431E0();
        }
        break;
    }
}
