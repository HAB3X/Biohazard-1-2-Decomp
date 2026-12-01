/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/lobby/f/lb_z52.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */
#define bsSys D_0023C090
#include "mh1/lobby_f.h"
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
