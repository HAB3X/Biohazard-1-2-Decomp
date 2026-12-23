/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > obj_pools.c */
/* NETWK.BIN: a frame of the network front end.
 *
 * The code is the same as Monster Hunter 2's Obj_FreeAll (mh2-decomp, CC0): src/sub_main/obj_pools.c, which frees
 * object pools; here the function frees nothing and runs the keyboard and the lobby, so it is named for that. */
#include "common.h"
#include "keyboard_functions.h"
#include "obj_pools_decls.h"

/* The front end task's frame once it is set up: clears D_0064AFCB, reads the USB keyboard and runs the lobby.
   File 1 JP/US + File 2 only. */
// src: MH2 0x00363D50 (the place of MH2's Obj_FreeAll, a community name; this code frees nothing)
void Lobby_RunTaskFrame(void) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    Lobby_RunFrame();
}
