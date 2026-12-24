/* FILE 2 ONLY | menus > title screen > stubs_f2.c */
/* DEMO.BIN, File 2 only: small functions without a File 1 twin: empty ones, ones that only call another function, an
   unlock flag test, and steps of the list screen.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Collection_BuffersReadyHook: does nothing. An empty function the Collection still calls once its memory is set up.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_BuffersReadyHook(void) {
}

/* CollectionScreen4_Leave: does nothing. Leaving the Collection's screen 4 needs no work.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen4_Leave(void) {
}

/* CollectionScreen4_Run: runs the Collection's screen 4 for a frame; it only hands over to the function that
   switches between the Collection's screens. Out: that function's answer.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen4_Run(void) {
    return Collection_SwitchScreen();
}

/* CollectionScreen5_Leave: does nothing. Leaving screen 5 needs no work.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen5_Leave(void) {
}

/* CollectionScreen5_Run: the same as CollectionScreen4_Run, for screen 5.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen5_Run(void) {
    return Collection_SwitchScreen();
}

/* CollectionScreen6_Leave: does nothing. Leaving screen 6 needs no work.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen6_Leave(void) {
}

/* CollectionScreen6_Run: the same as CollectionScreen4_Run, for screen 6.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen6_Run(void) {
    return Collection_SwitchScreen();
}

/* Render_EmptyCallbackF2: does nothing. It stands in where the drawing code wants a function to call and there is
   nothing to draw.
   Games: File 2 only.
   Versions: Japanese. */
void Render_EmptyCallbackF2(void) {
}

/* ModeList_Leave: closes the title screen's list of game modes: stops drawing it, lets three frames pass, resets the
   fades, leaves the select screen and marks the list as finished (unk70). In: task, the list's notes.
   Games: File 2 only.
   Versions: Japanese. */
void ModeList_Leave(ListTask *task) {
    unregister_render_callback(func_00554870);
    Frame_RunSystemFrames(3);
    Fade_ResetAll();
    Title_LeaveSelectScreen(task);
    task->unk70 = 1;
}

/* Unlocks_TestBit3: says whether one particular extra is unlocked (bit 3 of the first byte of unlock marks; which
   extra it is has not been worked out). Out: not 0 when unlocked.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit3(void) {
    return D_00311D53[0] & 8;
}

/* Choice_ShowElem84: makes one piece of the choice screen visible (piece 84 of its second group). In: w, the
   screen's notes.
   Games: File 2 only.
   Versions: Japanese. */
void Choice_ShowElem84(SelectWork *w) {
    w->elems[128 + 84].visible = 1;
}

#pragma tailcall off
/* is_hdd_option_disabled: asks whether the hard disk option is switched off (developer switch 0x52). In the finished
   game the answer is always 0.
   Games: File 2 only.
   Versions: Japanese. */
/* match: without this pragma the compiler turns the call into a jump; the original has a stack frame. */
s32 is_hdd_option_disabled(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
