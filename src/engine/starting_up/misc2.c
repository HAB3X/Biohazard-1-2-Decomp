/* BOTH GAMES | engine > starting up > misc2.c */
/* Opening and closing the frame's drawing and other small engine steps. */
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

/* Starts a render pass unless one is already open.
   Both games. */
void begin_render_pass_once(void) {
    if (gRenderPassOpen == 0) {
        flBeginRender();
        gRenderPassOpen++;
    }
}

/* Ends rendering when a render pass is open and counts it down.
   Both games. */
void end_render_pass(void) {
    if (gRenderPassOpen != 0) {
        flEndRender();
        gRenderPassOpen--;
    }
}

/* flBeginRender: Capcom's low-level library, begin render.
   Marks the start of a render pass.
   Both games. */
// src: MH1 0x00177540
s32 flBeginRender(void) {
    flPs2State.bufState = 1;
    return 1;
}

/* flEndRender: Capcom's low-level library, end render.
   Marks the end of a render pass.
   Both games. */
// src: MH1 0x00177550
s32 flEndRender(void) {
    flPs2State.bufState = 2;
    return 1;
}

/* Returns 0.
   Both games. */
s32 disabled_feature_query_zero(void) {
    return 0;
}

/* Runs the sound bank loading steps for this frame.
   File 1 only. */
void service_sound_bank_queue(void) {
    SoundBank_ServiceQueue();
}

/* flSetRenderState: Capcom's low-level library, set render state.
   Sets render state cmd to the given value.
   Both games. */
void flSetRenderState(s32 cmd, u32 arg) {
    Render_ApplyState(cmd, arg);
}

/* Sets how drawing blends with the picture: source factor a, destination factor b; the options keep both.
   Both games. */
void set_blend_mode(s32 a, s32 b) {
    gOptions.unk40[0] = a;
    gOptions.unk40[1] = b;
    flSetRenderState(RS_BLEND, D_002167F0[a] | D_00216820[b]);
}

/* Decodes the next movie picture through whichever movie player is active.
   File 1 only. */
void Movie_DecodeFrame(void) {
    if (gOptions.unk15 == 1) {
        update_movie();
    } else {
        decode_effect_movie_picture();
    }
}

/* Updates the player and menu controllers for this frame, including the repeat of held menu directions.
   Both games. */
void update_all_controllers(void) {
    update_player_ctrls();
    repeat_menu_directions(gCtrl);
    repeat_menu_directions(D_00306500);
    repeat_menu_directions(D_00306530);
    repeat_menu_directions(D_00306560);
    build_menu_input_snapshot();
}
