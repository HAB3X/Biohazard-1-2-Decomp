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

/* Render_EmptyCallbackF2: does nothing. run_opening_movie_and_title puts it on the list of jobs the drawing code runs
   every frame while File 2's opening movie and title play, and takes it off when that part ends; it draws nothing.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Render_EmptyCallbackF2(void) {
}

/* Closes the select screen's last list and starts the game: stops drawing the select screen's character and partner
   steps (func_00554870), lets three frames pass, puts the screen fades back to normal, leaves the select screen and
   marks the list as finished (its unk70 set to 1). In: task, the list's working memory. The partner step and the
   two-row and main menu lists call it when the player's last choice is made.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void ModeList_Leave(ListTask *task) {
#ifdef VERSION_F2_PAL
    Frame_RunSystemFrames(3);
#endif
    unregister_render_callback(func_00554870);
    Frame_RunSystemFrames(3);
    Fade_ResetAll();
    Title_LeaveSelectScreen(task);
    task->unk70 = 1;
}

/* Says whether one of the extras the save can unlock is unlocked: the mark worth 8 in the first unlock byte (eight
   on/off marks of what the player has opened up). Which extra it is is not known yet; the select screen's lists
   (build_select_listsF2) read it to decide whether the screen offers its second two-row list. Out: not 0 when
   unlocked.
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

   File 2's main menu runs it each time the cursor moves (where File 1 blinks the entry) and does not use the answer.
   Name: worked out from what it does.
   match: a note to the compiler (tailcall off) keeps the call as an ordinary call, as the original has it.
   Games: File 2 only.
   Versions: Japanese. */
s32 is_hdd_option_disabled(void) {
    return disabled_feature_query_zero(0x52);
}
#pragma tailcall reset
