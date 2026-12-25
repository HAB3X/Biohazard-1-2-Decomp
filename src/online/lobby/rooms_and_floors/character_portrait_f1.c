/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > character_portrait_f1.c */
/* NETWK.BIN, File 1: the character screen's portrait staging.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "capcom/types_4.h"
#include "gamedecl.h"
#include "engine_starting_up_decls.h"
#include "lobby_rooms_and_floors_f1_decls.h"
#include "character_portrait_f1_decls.h"

/* The character pictures (page 6, 56 by 128): the first byte is 0xFF for none. */
UiDef D_005ECDD0[18] = {
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 128, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 0, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 56, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 112, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 168, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 224, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 280, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 336, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 392, 0, 56, 128 },
    { 6, 0, 0, 0, 0, 0, 56, 128, 448, 0, 56, 128 },
};

/* The character screen's controller state (pointed to by D_003065FC). */

s32 Movie_GetState(void);

/* CharSelect_Step: the "choose your character" screen of the online lobby, one frame at a time.

   What the player sees: a short movie plays behind the screen, then the character pictures to choose from. When the
   game runs it: once a frame while the screen is up. Each frame it first copies the controller's buttons into the
   screen's notes. The steps (w->state):
     0  start the background movie and allow 150 frames (5 seconds at 30 a second) for it to begin; with a developer
        switch on (number 14), the movie is not started and 1 frame is allowed
     1  wait until the movie is going or the time is up; then start the screen's music (tune 69). Every frame of this
        step also asks for area fade 8, the fade that brings the screen in over the movie
     2  the choosing itself (CharSelect_RunChoice)
     3  finished
   Out: 0 while the screen is up; at step 3, -1 when the player backed out and 1 when a character was chosen.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
s32 CharSelect_Step(void) {
    NetSelectWork *w;

    w = D_003065FC[0];
    w->held = gMenuPadHeld[0];
    w->pressed = gMenuPad.pressed;
    w->nav = gMenuPadRepeat[0] | w->pressed;
    switch (w->state) {
    case 0:
        w->state++;
        if (disabled_feature_query_zero(0xE) != 0) {
            w->timer = 1;
        } else {
            w->timer = 0x96;
            Movie_StartSelectLoop();
        }
        break;
    case 1:
        w->timer--;
        if (Movie_GetState() == 2 || w->timer <= 0) {
            w->timer = 0;
            w->state++;
            request_stream_or_prior_transition(0, 0x45, 0);
        }
        AreaFade_Start(8);
        break;
    case 2:
        CharSelect_RunChoice(w);
        break;
    case 3:
        if (w->result == 1) {
            return -1;
        }
        return 1;
    }
    return 0;
}
