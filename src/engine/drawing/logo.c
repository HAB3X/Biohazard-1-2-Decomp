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

extern Sprite2D gLoadingSprite;    /* where and how big the "Now Loading" picture is drawn */

/* Logo_Draw: draws one of the three start-up pictures over the whole screen (the notices shown when the console is
   switched on). In: logo, 1, 2 or 3. Nothing is drawn until the picture is loaded. It draws the picture flat on the
   screen, in one of two sizes (gLogoSprites): 512 dots wide for picture 1, the full 640 for pictures 2 and 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. File 2's start-up draws its notices with Boot_DrawNotice (boot_f2.c). */
void Logo_Draw(s32 logo) {
    s32 tex;
    s32 wide = logo >= 2;

    tex = rescache_lookup_current(logo);
    if (tex != 0) {
        /* Set up the drawing: the picture's fully clear dots (alpha 0) are skipped, it is smoothed (RS_TEX_FILTER 0:
           blended between neighbouring dots; RF_TEX_NEAREST would make it blocky), and it leaves no depth record (the
           graphics chip's note of how near each dot is). */
        begin_render_pass_once();
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_TEX_FILTER, 0);
        flSetRenderState(RS_ZWRITE, 0);
        /* Hand the picture to the graphics chip, set how it mixes with what is behind (set_blend_mode 4 and 5: the
           entries of the game's two blend lists that its flat pictures use), and draw it at its size. */
        flReloadTexture(1, &tex);
        flSetRenderState(RS_TEXTURE, tex);
        set_blend_mode(4, 5);
        Sprite2D_DrawTexRectScreen(&gLogoSprites[wide]);
    }
}

/* Loading_DrawPictureThrice: shows the small "Now Loading" picture in the bottom right corner (256 by 128 dots at
   368, 320) and keeps it there for three frames, so it is on both of the screen's picture buffers before a long load
   freezes the picture. Nothing happens if the picture itself is not loaded. File 2 first waits for the graphics
   hardware to finish its drawing commands.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Loading_DrawPictureThrice(void) {
    s32 tex;
    s32 i;

    tex = rescache_lookup_current(0);
    if (tex != 0) {
#ifdef VERSION_F2
        flPS2DmaWait();
#endif
        /* Three frames: each one ends the frame before, then draws the picture flat (mix 4, 5, not smoothed, no
           depth record) into the new one. */
        for (i = 0; i < 3; i++) {
            Frame_RunSystemFrames(1);
            set_blend_mode(4, 5);
            flSetRenderState(RS_TEX_FILTER, RF_TEX_NEAREST);
            flSetRenderState(RS_ZWRITE, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(RS_TEXTURE, tex);
            Sprite2D_DrawTexRectScreen(&gLoadingSprite);
        }
    }
}

/* Loading_DrawPicture: draws the "Now Loading" picture once, into the picture the game is drawing for the next
   frame, the same way and in the same place as Loading_DrawPictureThrice (gLoadingSpriteAgain holds the same
   place). The online lobby calls it before its loads.
   Name: worked out from what it does.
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
        Sprite2D_DrawTexRectScreen(&gLoadingSpriteAgain);
    }
}
