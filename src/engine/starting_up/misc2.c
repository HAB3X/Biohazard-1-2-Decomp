/* BOTH GAMES | engine > starting up > misc2.c */
/* Small engine steps run around each frame: opening and closing the frame's drawing (a render pass: the stretch of a
   frame in which the game sends its drawing to the console's drawing chip), setting how drawing blends, the movie
   picture, the sound bank queue and the controllers.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/render_state.h"
#include "system.h"
#include "options.h"
#include "engine_pictures_and_textures_decls.h"
#include "engine_sound_decls.h"
#include "engine_movies_decls.h"
#include "engine_starting_up_decls.h"

s32 flBeginRender(void);
s32 flEndRender(void);

void repeat_menu_directions(void *pad);
extern u8 gCtrl[], D_00306500[], D_00306530[], D_00306560[];

/* Opens the frame's drawing (a render pass) unless one is already open; the screens call it before they draw.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void begin_render_pass_once(void) {
    if (gRenderPassOpen == 0) {
        flBeginRender();
        gRenderPassOpen++;
    }
}

/* Closes the frame's drawing when it is open, at the end of each frame's drawing (draw_frame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void end_render_pass(void) {
    if (gRenderPassOpen != 0) {
        flEndRender();
        gRenderPassOpen--;
    }
}

/* flBeginRender: fl stands for Capcom's low-level library.
   Marks the drawing buffer as open for this frame's drawing (its state, bufState, 1: being drawn); always returns 1.
   Runs at the start of each frame's drawing (begin_render_pass_once).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00177540
s32 flBeginRender(void) {
    flPs2State.bufState = 1;
    return 1;
}

/* flEndRender: fl stands for Capcom's low-level library.
   Marks this frame's drawing as finished (its state, bufState, 2: done), ready to be shown; always returns 1. Runs at
   the end of each frame's drawing (end_render_pass).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00177550
s32 flEndRender(void) {
    flPs2State.bufState = 2;
    return 1;
}

/* Always answers 0 (no); the game asks it whether a feature that is switched off in the released game is on (callers
   include drawing the characters and the avatar screen's camera).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 disabled_feature_query_zero(void) {
    return 0;
}

/* Runs this frame's step of loading sound banks (files of sound effects), after each frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void service_sound_bank_queue(void) {
    SoundBank_ServiceQueue();
}

/* flSetRenderState: fl stands for Capcom's low-level library.
   Sets drawing setting cmd (a render state, such as how colours blend) to arg; the drawing code calls it throughout.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
void flSetRenderState(s32 cmd, u32 arg) {
    Render_ApplyState(cmd, arg);
}

/* Sets how what is drawn mixes with what is already on screen: a picks how much of the new colour, b how much of the
   old (each turned into the GS's setting through a table: D_002167F0 for a, D_00216820 for b); the options keep both
   (gOptions.unk40). Fades and notices call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void set_blend_mode(s32 a, s32 b) {
    gOptions.unk40[0] = a;
    gOptions.unk40[1] = b;
    flSetRenderState(RS_BLEND, D_002167F0[a] | D_00216820[b]);
}

/* Turns the next movie picture into an image, after each frame: through SUBMAIN's movie player (update_movie) when
   that player is in use (gOptions.unk15 is 1, set while one of its movies plays), else the effect movie's (a movie
   shown inside a scene).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Movie_DecodeFrame(void) {
    if (gOptions.unk15 == 1) {
        update_movie();
    } else {
        decode_effect_movie_picture();
    }
}

/* Reads the controllers for this frame, after each frame: the players' controllers, then the held-direction repeat on
   the four menu controller records (gCtrl and the three others, D_00306500, D_00306530 and D_00306560; a held
   direction moves a menu cursor again after a while), then the menus' input for the frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void update_all_controllers(void) {
    update_player_ctrls();
    repeat_menu_directions(gCtrl);
    repeat_menu_directions(D_00306500);
    repeat_menu_directions(D_00306530);
    repeat_menu_directions(D_00306560);
    build_menu_input_snapshot();
}
