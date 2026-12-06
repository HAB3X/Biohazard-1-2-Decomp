/* Short functions of this part of netwk, m2c drafts cleaned up until byte-identical (map/online-map.csv: capcom, browser and portal pages). */
#include "mh1/types.h"
#include "netwk_browser.h"
typedef long long s64;
typedef unsigned long long u64;
extern s8 D_003065BB[];

int b_camera_reset__Fv();
int func_001B39B0();
int HttpTaskCleanup();
int func_00571270();
int func_00571790();
int func_00571A60();
int func_00571FD0();
int func_005723F0();
int func_005727B0();
int func_00572C30();
int func_005732C0();
int func_00573BC0();
int load_browser_static_graphics_for_requested_ui_group();

void func_00561350(void) {
    b_camera_reset__Fv();
    HttpTaskCleanup();
    D_003065BB[0] = 0;
    func_001B39B0(7);
}

s32 func_0056ED60(void *);
void To_QuitMain_Init(s32);
extern u8 *D_0023C090;

void func_00574EA0(void);
void func_0056EC80(void);
void func_00561430(void);
void run_registered_browser_draw_callbacks_with_render_state_setup(void);
extern u8 D_0023C0C8;
extern void (*D_005E1920[])(void);
extern s32 D_0023C05C;

extern u8 D_0023C0BC;
void To_ReqCancelWait();

void func_00561390(void) {
    switch (D_0023C0BC) {
    case 0:
        break;
    case 1:
        switch (D_0023C090[0x2E]) {
        case 1:
            To_ReqCancelWait(0xF);
            break;
        case 8:
            To_ReqCancelWait(0xC);
            break;
        default:
            To_QuitMain_Init(0);
            break;
        }
        D_0023C0BC = 2;
        break;
    case 2:
    case 3:
        break;
    }
}

s32 func_005615F0(void) {
    func_00574EA0();
    func_0056EC80();
    func_00561430();
    D_005E1920[D_0023C0C8]();
    run_registered_browser_draw_callbacks_with_render_state_setup();
    return D_0023C05C;
}

#ifdef VERSION_F2
extern u8 f2_D_0024B328;      /* File 2 only: cleared when a browser request answers, set while idle */
#endif

void func_005631A0(void) {
    if (func_0056ED60(D_0023C08C->unk4F97C) != 0) {
#ifdef VERSION_F2
        f2_D_0024B328 = 0;
#endif
        To_QuitMain_Init(0);
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
    }
}

void func_001B5EF0(s32, s32, u32, u32, u32);

void func_005633F0(void) {
    D_0023C08C->colors[0].used = 1;
    D_0023C08C->colors[0].color = -1;
    D_0023C08C->colors[0].flag = 0;
    func_001B5EF0(0xD, 0, 0xFF000000, -1, -1);
    D_0023C08C->colors[1].used = 1;
    D_0023C08C->colors[1].color = 0xFF000001;
    D_0023C08C->colors[1].flag = 0;
    func_001B5EF0(0xE, 0, 0xFF000000, 0xFF000001, 0xFF000001);
}

extern u8 *D_0023C094;
void BsUrlSet(u8 *, char *);
void To_ReqCancelWait(s32);
void func_0056C790(void);

#ifdef NON_MATCHING   /* 4 instructions: the loop test and the body use the two copies of i in swapped registers */
/* The browser's text colour as a palette slot: finds the one already made for color (0 means 1) and flag, else makes
   one in a free slot (2 to 15); 1 if none is free. */
u8 func_005634A0(s32 color, s32 flag) {
    u8 k;
    u8 i;
    s32 c;

    if (color == 0) {
        color = 1;
    }
    c = color | 0xFF000000;
    for (k = 0; k < 16; k++) {
        if (D_0023C08C->colors[k].color == c && D_0023C08C->colors[k].flag == (u8)flag) {
            return k;
        }
    }
    for (i = 2; (s64)i < 16; i++) {
        if (D_0023C08C->colors[i].used == 0) {
            D_0023C08C->colors[i].used = 1;
            D_0023C08C->colors[i].color = c;
            D_0023C08C->colors[i].flag = flag;
            if (flag != 0) {
                func_001B5EF0(i + 0xD, 0, c, c, c);
            } else {
                func_001B5EF0(i + 0xD, 0, 0xFF000000, c, c);
            }
            return i;
        }
    }
    return 1;
}
#endif

s32 func_00565AD0(void) {
    u8 *wait = &D_0023C090[0x38];
    s32 *refresh;
    s32 *redraw;

    if (*wait != 0) {
        (*wait)--;
    }
    refresh = (s32 *)((u8 *)D_0023C08C + 0x69014);
    if (*refresh > 0) {
        if (*((u8 *)D_0023C08C + 0x68E83) != 0) {
            return 0;
        }
        if (*((u8 *)D_0023C08C + 0x68E84) != 2) {
            return 0;
        }
        if (*((u8 *)D_0023C08C + 0x68E85) != 1) {
            return 0;
        }
        if (--*refresh == 0) {
            BsUrlSet((u8 *)D_0023C08C + 0x4F97C, (char *)D_0023C090 + 0x3B);
            if (D_0023C090[0x2E] == 8) {
                To_ReqCancelWait(8);
                return 1;
            }
            func_0056C790();
            return 1;
        }
    }
    redraw = (s32 *)((u8 *)D_0023C08C + 0x69018);
    if (*redraw > 0) {
        (*redraw)--;
    } else {
        D_0023C094[3] = 0;
    }
    return 0;
}

void func_00565C00(void) {
    load_browser_static_graphics_for_requested_ui_group(3);
    load_browser_static_graphics_for_requested_ui_group(4);
#ifndef VERSION_F2
    load_browser_static_graphics_for_requested_ui_group(3);
#endif
    func_00571270(1);
    func_00571790(1);
    func_00571A60(1);
    func_00571FD0(1);
    func_005723F0(1);
    func_005727B0(1);
    func_00572C30(1);
    func_005732C0(1);
    func_00573BC0(1);
}

extern void (*D_005E19E0[])(void);
void BsSetRenderState(s32, u32);

void func_00565C80(void) {
    D_005E19E0[D_0023C090[2]]();
    BsSetRenderState(0x14, 0xFF000000);
}
