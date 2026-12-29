/* FILE 1 JP/US + FILE 2 ONLY | online > lobby > menus > obj_pools.c */
/* NETWK.BIN: a frame of the network front end.
 *
 * The code is the same as Monster Hunter 2's Obj_FreeAll (mh2-decomp, CC0): src/sub_main/obj_pools.c, which frees
 * object pools; here the function frees nothing and runs the keyboard and the lobby, so it is named for that. */
#include "common.h"
#include "keyboard_functions.h"
#include "lobby_task_frame_decls.h"

/* Lobby_RunTaskFrame: one frame of the online lobby. It clears the "keyboard was read" mark, reads the USB keyboard
   (for chat), and runs the lobby's screens. The game runs it every frame while the player is in the lobby. */
// src: MH2 0x00363D50 (Monster Hunter 2's Obj_FreeAll, a name another decomp's team gave it; this code frees nothing)
void Lobby_RunTaskFrame(void) {
    kbdExecServer_flag_clear();
    kbdExecServer();
    Lobby_RunFrame();
}
