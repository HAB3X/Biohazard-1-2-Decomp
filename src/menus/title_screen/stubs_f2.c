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
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Collection_BuffersReadyHook(void) {
}

/* Does nothing: leaving the Collection's page 4 needs no work. The Collection's pages after the list are, in order,
   2 the pictures, 3 the 3D preview and 4 to 6, three pages with nothing of their own in File 2 (the player passes
   through them with L1 and R1).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen4_Leave(void) {
}

/* Runs the Collection's page 4 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1
   move to another page (Collection_SwitchScreen). Out: 1 when the page changed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen4_Run(void) {
    return Collection_SwitchScreen();
}

/* Does nothing: leaving the Collection's page 5, one of the three empty pages, needs no work.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen5_Leave(void) {
}

/* Runs the Collection's page 5 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1
   move to another page. Out: 1 when the page changed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen5_Run(void) {
    return Collection_SwitchScreen();
}

/* Does nothing: leaving the Collection's page 6, one of the three empty pages, needs no work.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CollectionScreen6_Leave(void) {
}

/* Runs the Collection's page 6 for a frame, one of the three pages with nothing of their own: it only lets L1 and R1
   move to another page. Out: 1 when the page changed.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CollectionScreen6_Run(void) {
    return Collection_SwitchScreen();
}

/* Render_EmptyCallbackF2: does nothing. It stands in where the drawing code wants a function to call and there is
   nothing to draw.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Render_EmptyCallbackF2(void) {
}

/* Closes the select screen's last list and starts the game: stops drawing the select screen's steps (func_00554870),
   lets three frames pass, puts the screen fades back to normal, leaves the select screen and marks the list's task
   as finished (unk70 1). In: task, the list's notes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ModeList_Leave(ListTask *task) {
    unregister_render_callback(func_00554870);
    Frame_RunSystemFrames(3);
    Fade_ResetAll();
    Title_LeaveSelectScreen(task);
    task->unk70 = 1;
}

/* Says whether one of the extras the save can unlock is unlocked: the mark worth 8 in the unlock byte D_00311D53
   (which extra it is is not known yet; the select screen reads it into f2_unkACF0, which opens its second two-row
   list). Out: not 0 when unlocked.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Unlocks_TestBit3(void) {
    return D_00311D53[0] & 8;
}

/* Shows piece 212 of the select screen again (128 + 84: the screen's second group of pictures starts at 128) when
   the player goes from the messages list back to the events list; Choice_HideElem84 hides it the other way. Which
   picture it is is not known yet. In: w, the screen's notes.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Choice_ShowElem84(SelectWork *w) {
    w->elems[128 + 84].visible = 1;
}

#pragma tailcall off
/* Says whether the hard disk option is switched off by developer switch 0x52 (switch number 82). In the shipped game
   the switches are all off, so the answer is always 0.

   In plain words: a note to the compiler keeps this function's form as the original. match: without the tailcall
   pragma the compiler turns the call into a jump; the original has a stack frame.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 is_hdd_option_disabled(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
