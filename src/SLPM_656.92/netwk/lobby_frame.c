/* NETWK.BIN, File 2: the lobby's frame (File 1's ObjAttach_FreeUnkept in the shared online_front_end_short.c has two
   screens fewer and another keyboard call). */
#include "common.h"
#include "mh1/types.h"

extern s32 D_003064D0[];
extern s32 D_003064D8[];
extern s32 D_003064E8[];
extern s32 D_0062DCD0[];
extern s32 D_0062DCD8[];
extern s32 D_0062DCE0[];
extern s8 D_0062E64A[];
extern s8 f2_D_0062E23E[];
void func_00549B20(void);
void func_005431C0(void);
void func_005B6640(void);
void func_005BC370(void);
void func_005BC1E0(void);
s32 func_005BBB90(void);
void menu_state4_enter(void);
void func_00543640(void);
void func_005433F0(void);
void menu_state3_step(void);
void roomlist_screen_tick(void);
void func_005BDD20(void);


/* The lobby's frame: takes the pad words, then runs the screen D_0062E64A names (0 to 10, or 0x17). Only screen 5
   passes its result on. */
s32 ObjAttach_FreeUnkept(void) {
    func_00549B20();
    f2_D_0062E23E[0] = 0;
    D_0062DCD8[0] = D_003064D0[0];
    D_0062DCD0[0] = D_003064D8[0];
    D_0062DCE0[0] = D_003064E8[0];
    switch (D_0062E64A[0]) {
    case 6:
        func_005BDD20();
        break;
    case 7:
        roomlist_screen_tick();
        break;
    case 3:
        menu_state3_step();
        break;
    case 0:
        func_005433F0();
        break;
    case 1:
        func_00543640();
        break;
    case 4:
        menu_state4_enter();
        break;
    case 5:
        return func_005BBB90();
    case 8:
        func_005BC1E0();
        break;
    case 9:
        func_005BC370();
        break;
    case 10:
        func_005B6640();
        break;
    case 0x17:
        func_005431C0();
        break;
    }
    return 0;
}
