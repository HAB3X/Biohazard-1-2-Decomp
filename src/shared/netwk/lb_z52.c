/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z52.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
#include "netwk_browser.h"
extern u8 * bsSys;
extern char BsBgImgTrans[];
extern char BsPageObjTrans[];
extern char BsHScrlBarTrans[];
extern char BsVScrlBarTrans[];
extern char BsTitleBarTrans[];
extern char BsToolMenuTrans[];
extern char BsSoftKbdTrans[];
extern char BsDialogTrans[];
extern char BsCursorTrans[];

// src: MH1 0x005F7190
void BsQuit01_Push1(void) {
    BsWorkMove(0);
    TransSet(&BsBgImgTrans);
    BsWorkMove(1);
    TransSet(&BsPageObjTrans);
    BsWorkMove(2);
    TransSet(&BsHScrlBarTrans);
    TransSet(&BsVScrlBarTrans);
    TransSet(&BsTitleBarTrans);
    BsWorkMove(3);
    TransSet(&BsToolMenuTrans);
    BsWorkMove(4);
    TransSet(&BsSoftKbdTrans);
    BsWorkMove(6);
    TransSet(&BsDialogTrans);
    BsWorkMove(8);
    TransSet(&BsCursorTrans);
    F(s8, bsSys, 2) = 2;
}

void func_00576240(s32);
extern u8 *D_0023C090;

void func_00565E90(void) {
    u16 i;

    for (i = 0; i < 0x1F4; i++) {
        s32 p = D_0023C08C->unk5FFC0[i];

        if (p == 0) {
            break;
        }
        func_00576240(p);
    }
    D_0023C090[2] = 3;
}

extern u8 D_0023C0BC;
extern s32 D_0023C05C;
void func_005763A0(void);
void link_browser_fixed_128_byte_free_node_pool(void);

void func_00565F10(void) {
    func_005763A0();
    if (D_0023C0BC != 0) {
        D_0023C0BC = 3;
    }
    link_browser_fixed_128_byte_free_node_pool();
    switch (D_0023C090[0x2E]) {
    case 0:
        *(s32 *)((u8 *)D_0023C08C + 0x6901C) = 3;
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    case 5:
        D_0023C090[1] = 2;
        D_0023C090[2] = 0;
        break;
    }
    D_0023C05C = 1;
}
