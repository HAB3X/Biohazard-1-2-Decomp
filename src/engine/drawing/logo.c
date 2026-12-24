/* BOTH GAMES | engine > drawing > logo.c */
/* The boot logos (full-screen pictures from demo_com.tex, texture ids 1-3) and the "now loading" picture (texture
   id 0). Two functions draw the loading picture: one into the frame being built, one for three frames in a row.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "capcom/render_state.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "cnf_work_f2_externs.h"
#include "engine_drawing_decls.h"
#include "logo_decls.h"
s32 flReloadTexture(s32 n, s32 *handles);

#ifdef VERSION_F2
#define D_00216880 f2_D_0021BFA0    /* the same sprite sits at another address in File 2, whose list names it so */
#endif
extern Sprite2D D_00216880;

/* Logo_Draw: draws one of the three start-up pictures over the whole screen (the notices shown when the console is
   switched on). In: logo, 1, 2 or 3. Nothing is drawn until the picture is loaded. It sets up plain flat drawing (no
   depth, smooth scaling) and draws the picture in one of two shapes: one for picture 1, another for 2 and 3.
   Games: File 1 only.
   Versions: Japanese. File 2's start-up draws its notices with Boot_DrawNotice (boot_f2.c). */
void Logo_Draw(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
    if (tex != 0) {
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&D_00217340[wide]);
    }
}

/* Loading_DrawPictureThrice: shows the small "Now Loading" picture in the bottom right corner (256 by 128 dots at
   368, 320) and keeps it there for three frames, so it is on both of the screen's picture buffers before a long load
   freezes the picture. Nothing happens if the picture itself is not loaded.
   Games: Both games.
   Versions: Japanese. File 2 first waits for the graphics hardware to finish its drawing commands. */
void Loading_DrawPictureThrice(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        for (i = 0; i < 3; i++) {
            Frame_RunSystemFrames(1);
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, RF_TEX_NEAREST);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            Sprite2D_DrawTexRectScreen(&D_00216880);
        }
    }
}

/* Loading_DrawPicture: draws the "Now Loading" picture into the frame being built, once.
   Games: Both games.
   Versions: Japanese. */
void Loading_DrawPicture(void) {
    s32 tex = rescache_lookup_current(0);

    if (tex != 0) {
        set_blend_mode(4, 5);
        flSetRenderState(RS_TEX_FILTER, RF_TEX_NEAREST);
        flSetRenderState(RS_ZWRITE, 0);
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        Sprite2D_DrawTexRectScreen(&D_002168A0);
    }
}
