/* FILE 2 ONLY | menus > title screen > stubs_f2.c */
/* DEMO.BIN, File 2 only: small functions without a File 1 twin: empty ones, ones that only call another function, an
   unlock flag test, and steps of the list screen. */
#include "common.h"
#include "demoui.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "menus_collection_decls.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "menus_title_screen_decls.h"
#include "menus_title_screen_f2_decls.h"

/* The mode list's task (ModeListTask in lists_f2.c), as far as the functions here use it. */
typedef struct {
    u8 unk0[0x70];
    s32 unk70;              /* 0x70 */
} ListTask;

s32 Collection_SwitchScreen();

/* Empty function.
   File 2 only. */
void Collection_BuffersReadyHook(void) {
}

/* Empty function.
   File 2 only. */
void CollectionScreen4_Leave(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 CollectionScreen4_Run(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void CollectionScreen5_Leave(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 CollectionScreen5_Run(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void CollectionScreen6_Leave(void) {
}

/* Calls Collection_SwitchScreen and returns its result.
   File 2 only. */
s32 CollectionScreen6_Run(void) {
    return Collection_SwitchScreen();
}

/* Empty function.
   File 2 only. */
void Render_EmptyCallbackF2(void) {
}

/* Leaves the mode list: takes its drawing off, runs three system frames, resets the fades, leaves the select screen and
   sets unk70.
   File 2 only. */
void ModeList_Leave(ListTask *task) {
    unregister_render_callback(func_00554870);
    Frame_RunSystemFrames(3);
    Fade_ResetAll();
    Title_LeaveSelectScreen(task);
    task->unk70 = 1;
}

/* Returns bit 3 of the first unlock byte.
   File 2 only. */
s32 Unlocks_TestBit3(void) {
    return D_00311D53[0] & 8;
}

/* Shows the choice screen's element 0x54.
   File 2 only. */
void Choice_ShowElem84(SelectWork *w) {
    w->elems[128 + 84].visible = 1;
}

#pragma tailcall off
/* Asks the disabled-feature query about feature 0x52 and returns the answer.
   File 2 only. */
/* match: without this pragma the compiler turns the call into a jump; the original has a stack frame. */
s32 is_hdd_option_disabled(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
