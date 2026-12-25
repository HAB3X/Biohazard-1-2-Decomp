/* BOTH GAMES | engine > drawing > fade.c */
/* The covers drawn over the picture, five in all. They are stepped once a frame from the task loop and drawn when the
   frame's overlays are drawn:
   - the full-screen fade (gFullscreenFade): one colour over the whole screen, its alpha stepping up or down, used
     for the black-outs;
   - the area fade (gAlphaFade): a colour whose alpha moves toward a target inside a rectangle of the gFadeAreas table;
   - the letterbox bars: a bar at the top and one at the bottom of the screen, fading in or out;
   - the backdrop: the rectangle behind messages, in the colour the message's colour keys give;
   - the level fade (gLevelFade): a second full-screen cover, driven by a float level, that the room changes use.
   Rectangles are drawn by Sprite2D_DrawRectScreen in 640x448 screen coordinates. */
#include "common.h"
#include "capcom/render_state.h"
#include "options.h"
#include "task.h"
#include "sce.h"
#include "ps2mem.h"
#include "message.h"
#include "sprite2d.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "gamedecl.h"
#include "engine_starting_up_decls.h"
#include "engine_types.h"
#include "capcom/draw_helpers.h"
#include "engine_drawing_decls.h"
#include "fade_decls.h"

/* The full-screen fade: the cover's level goes between 0 and 1 by speed each frame, and its alpha is level * 255. */

/* The area fade: a colour whose alpha (top byte) moves toward the target area's by step each frame. */

/* The letterbox bars (top and bottom), fading in or out. */

void Letterbox_SetBars(s32 top, s32 bottom);

/* The level fade: a full-screen cover whose alpha is a float level between 0 and 1. */

/* Both the mode and the wait of the level fade hold this when it has reached its end. */
#define LEVEL_FADE_DONE 99

void LevelFade_Draw(void);
void Backdrop_UpdateColour(void);

/* Steps the full-screen fade's level down (the cover fades away) or up (the picture fades to the colour) each frame and
   updates its alpha (the see-through level, 0 clear to 255 solid). At the top it stops with the cover solid (state 2);
   at the bottom it goes idle. Runs every frame, from Fade_StepFullAndArea.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FullFade_Step(void) {
    Fade *f = &gFullscreenFade;

    switch (gFullscreenFade.state) {
    case 0:
        break;
    case 1:
        if (f->toColour == 0) {
            if ((f->level -= f->speed) <= 0.0f) {
                f->state = 0;
                f->level = 0.0f;
            }
            f->alpha = 255.0f * f->level;
        } else {
            if (!((f->level += f->speed) < 1.0f)) {
                f->state = 2;
                f->level = 1.0f;
            }
            f->alpha = 255.0f * f->level;
        }
        break;
    case 2:
        break;
    }
}

/* match: built at optimization level 4 while the rest of the file is at level 3 (12 words differ without it). */
#pragma push
#pragma optimization_level 4
/* Steps the full-screen fade, then the area fade: its alpha (the see-through level, 0 clear to 255 solid) moves by step
   toward the target area's, and it ends when it arrives (mode 1) or goes on holding the target alpha (mode 2). Mode 0
   stops the area fade at once. Runs every frame (run_frame_tasks).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Fade_StepFullAndArea(void) {
    AlphaFade *f = &gAlphaFade;
    s32 a;

    FullFade_Step();
    /* The area fade: state 0 idle, 1 moving. */
    switch (gAlphaFade.state) {
    case 0:
        if (f->active == 0) {
            break;
        }
        f->state++;
    case 1:
        if (f->active == 0) {
            f->state = 0;
            f->target = NULL;
            break;
        }
        /* Each mode moves the alpha by step toward the target's and stops exactly on it (how each mode ends is in the
           opening). */
        switch (f->mode) {
        case 0:
            f->active = 0;
            break;
        case 1:
            a = (f->color & 0xFF000000) >> 24;
            if (a != f->target->to) {
                a += f->step;
                if (a < f->target->to) {
                    a = f->target->to;
                }
                f->color = (a << 24) | (f->color & 0xFFFFFF);
            } else {
                f->active = 0;
            }
            break;
        case 2:
            a = (f->color & 0xFF000000) >> 24;
            if (a != f->target->to) {
                a += f->step;
                if (f->target->to < a) {
                    a = f->target->to;
                }
                f->color = (a << 24) | (f->color & 0xFFFFFF);
            }
            break;
        }
        break;
    }
}
#pragma pop

/* Queues the screen-clear rectangle (colour 0, mode 0: it clears the depth buffer, the distance the graphics chip keeps
   per screen dot to hide what is behind), then, while the full-screen fade is running, draws a rectangle of the fade's
   colour over the whole screen (640 by 448 screen dots) with the fade's alpha (see-through level). The test of feature
   0x58 (disabled_feature_query_zero) always answers 0 in the released game, so it never stops the drawing. Runs every
   frame (through Fade_DrawFullAndArea).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void FullFade_ClearAndDraw(void) {
    Fade *f = &gFullscreenFade;
    Rect2D r;

    flSetRenderState(RS_ZWRITE, 1);
    Sprite2D_FillScreenRect(0, 0);
    Render_ApplyState(RS_ZWRITE, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->state != 0) {
        Render_ApplyState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        Render_ApplyState(RS_ALPHA_REF, 0);
        set_blend_mode(4, 5);
        r.x0 = 0;
        r.x1 = 640;
        r.y0 = 0;
        r.y1 = 448;
        r.color = (f->color & 0xFFFFFF) | (f->alpha << 24);
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Whether the full-screen fade is in its running state (1). The network screens ask it each frame to wait for a fade to
   end (Net_fade_check).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 FullFade_IsRunning(void) {
    return gFullscreenFade.state == 1;
}

/* Applies the brightness option (gOptions.brightness, 0x80 the middle) by laying one see-through rectangle over the
   whole 640 by 448 screen: above 0x80 it adds white (as much as the setting is over 0x80), below it darkens with black
   (twice as much as it is under). At 0x80 it draws nothing. Runs every frame while the game or the collection screen
   draws (ingame.c, collection_f1.c). Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Brightness_DrawTint(void) {
    u32 b = gOptions.brightness;
    s32 c;
    Rect2D r;

    if (b == 0x80) {
        return;
    }
    /* Brighter: add white. Darker: blend black over, at twice the strength. */
    if (b > 0x80) {
        set_blend_mode(4, 1);
        b -= 0x80;
        c = 0xFF;
    } else {
        set_blend_mode(4, 5);
        c = 0;
        b = 0x80 - b;
        b *= 2;
    }
    /* The whole screen (640 by 448 screen dots), its strength in the colour's see-through level (the alpha, the top
       byte); drawn flat on top (no depth writes: it hides nothing drawn later) and only where it is not fully clear. */
    r.x1 = 640;
    r.y0 = 0;
    r.y1 = 448;
    r.x0 = 0;
    r.color = c | (c << 8 | (b << 24 | c << 16));
    flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    Sprite2D_DrawRectScreen(&r);
}

/* The frame's screen effects: the full-screen fade (outside the game only), then asks for the loading picture
   (Loading_Request), then the area fade over its rectangle. The test of feature 0x58 (disabled_feature_query_zero)
   always answers 0 in the released game, so it never stops the drawing. Runs every frame (draw_frame); the player sees
   the screen go dark or come back.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Fade_DrawFullAndArea(void) {
    AlphaFade *f = &gAlphaFade;
    Rect2D r;

    if (gOptions.inGame == 0) {
        FullFade_ClearAndDraw();
    }
    Loading_Request();
    flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
    flSetRenderState(RS_ALPHA_REF, 0);
    flSetRenderState(RS_ZWRITE, 0);
    if (disabled_feature_query_zero(0x58) == 0 && f->active != 0) {
        set_blend_mode(4, 5);
        r.x0 = f->target->x;
        r.y0 = f->target->y;
        r.x1 = r.x0 + f->target->w;
        r.y1 = r.y0 + f->target->h;
        r.color = f->color;
        Sprite2D_DrawRectScreen(&r);
    }
}

/* Starts area fade number id from the list gFadeAreas (1 is the list's first): the colour's see-through level (alpha, 0
   clear to 255 solid) goes from the area's `from` to its `to` over its `frames` (30 a second), in the colour
   gFadeColours picks for the area. Called when a screen fades in or out: start-up, the character choice, the COLLECTION
   and others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AreaFade_Start(s32 id) {
    AlphaFade *f;
    FadeArea *a;
    u8 from;
    u8 to;

    f = &gAlphaFade;
    gAlphaFade.active = id;
    a = &gFadeAreas[id - 1];
    gAlphaFade.target = a;
    from = a->from;
    to = a->to;
    if (to < from) {
        f->mode = 1;
        f->step = from - to;
    } else {
        f->mode = 2;
        f->step = to - from;
    }
    f->frames = a->frames;
    f->step = f->step / f->frames;
    if (f->mode == 1) {
        f->step = -f->step;
    }
    f->color = ((from & 0xFF) << 24) | (gFadeColours[a->colorIndex] & 0xFFFFFF);
}

/* Resets both fades: the area fade goes idle with no target, then clear_fullscreen_fade empties the full-screen
   fade (gFullscreenFade).
   Runs when the player leaves a game, at start-up and when screens change.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Fade_ResetAll(void) {
    gAlphaFade.state = 0;
    gAlphaFade.active = 0;
    gAlphaFade.mode = 0;
    gAlphaFade.target = NULL;
    gAlphaFade.frames = 0;
    clear_fullscreen_fade();
}

/* A task (a job the game's task loop runs once a frame): each frame moves the black letterbox bars' see-through level
   up (mode 1) or down (mode 2) over their set duration. The player sees the bars across the top and bottom of the
   picture during scenes and when the results show. On its first run it only clears the bars' state and sets bars 64
   screen dots high.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Letterbox_Update(Task *t) {
    s32 a;

    /* The first run: clear the bars and set them up. */
    if (t->step == 0) {
        t->step++;
        memset(&gLetterbox, 0, sizeof(Letterbox));
        Letterbox_SetBars(64, 64);
        return;
    }
    switch (gLetterbox.mode) {
    case 0:
        break;
    case 2:
        /* Mode 2: the bars fade out over their time. */
        if (gLetterbox.timer > 0) {
            gLetterbox.timer--;
        }
        if (gLetterbox.timer == 0) {
            gLetterbox.mode = 0;
            break;
        }
        a = gLetterbox.timer * 255 / gLetterbox.duration;
        gLetterbox.top.color &= 0xFFFFFF;
        gLetterbox.top.color |= (a & 0xFF) << 24;
        gLetterbox.bottom.color = gLetterbox.top.color;
        break;
    case 1:
        /* Mode 1: the bars fade in over their time. */
        if (gLetterbox.timer > 0) {
            gLetterbox.timer--;
        }
        a = (gLetterbox.duration - gLetterbox.timer) * 255 / gLetterbox.duration;
        gLetterbox.top.color &= 0xFFFFFF;
        gLetterbox.top.color |= (a & 0xFF) << 24;
        gLetterbox.bottom.color = gLetterbox.top.color;
        break;
    }
}

/* Sets rectangle r's corners: (x0, y0) top left and (x1, y1) bottom right, in screen dots (pixels). The black bars of
   a cutscene are two such rectangles (Letterbox_SetBars). Name: worked out from what it does.

   match: kept as a helper, as the original, so the code builds the same bytes.

   Called by Letterbox_SetBars.
   Games: Both games.
   Versions: Japanese. */
static inline void SetRect(Rect2D *r, s32 x0, s32 y0, s32 x1, s32 y1) {
    r->y1 = y1;
    r->y0 = y0;
    r->x0 = x0;
    r->x1 = x1;
}

/* Sets the size of the two black bars a cutscene puts across the top and the bottom of the picture. `top` and
   `bottom` are the bars' heights in screen dots; the screen is 640 dots wide and 448 high, so the bottom bar starts at
   448 less its height. Nothing is drawn here: the bars are drawn each frame from these sizes.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Letterbox_SetBars(s32 top, s32 bottom) {
    SetRect(&gLetterbox.top, 0, 0, 640, top);
    SetRect(&gLetterbox.bottom, 0, 448 - bottom, 640, 448);
}

/* Starts the bars: with out 0 they fade in over `frames` (30 a second); with any other out they fade out. Runs when a
   message scene begins or ends (Msg_BeginNext, MsgPlay_End) and when a game ends and the results show
   (GamePhase_ShowResults, GamePhase_LeaveGame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Letterbox_Start(s32 frames, s32 out) {
    gLetterbox.timer = frames;
    gLetterbox.duration = frames;
    gLetterbox.top.color = 0;
    gLetterbox.bottom.color = 0;
    gLetterbox.mode = out == 0 ? 1 : 2;
}

/* Task: each frame moves the level fade's level by its step, toward 1.0 (mode 1) or 0.0 (mode 2). On arriving it sets
   LEVEL_FADE_DONE (at 1.0 the cover stays up until it is cleared; at 0.0 it goes idle). On its first run it only
   clears the state and sets the rectangle to the screen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void LevelFade_Update(Task *t) {
    /* The first run: set the fade up. */
    if (t->step == 0) {
        t->step = 1;
        memset(&gLevelFade, 0, sizeof(LevelFade));
        gLevelFade.rect.x0 = 0;
        gLevelFade.rect.x1 = 640;
        gLevelFade.rect.y1 = 480;
        gLevelFade.rect.y0 = 0;
        return;
    }
    switch (gLevelFade.mode) {
    case 0:
        break;
    case 1:
        /* Mode 1: the level rises toward 1.0 (the cover grows); at 1.0 it is done. */
        gLevelFade.level += gLevelFade.step;
        if (!(gLevelFade.level <= 1.0f)) {
            gLevelFade.level = 1.0f;
            gLevelFade.mode = LEVEL_FADE_DONE;
            gLevelFade.wait = LEVEL_FADE_DONE;
        }
        break;
    case 2:
        /* Mode 2: the level falls toward 0.0 (the cover goes); at 0.0 it is done. */
        gLevelFade.level += gLevelFade.step;
        if (gLevelFade.level < 0.0f) {
            gLevelFade.level = 0.0f;
            gLevelFade.wait = LEVEL_FADE_DONE;
            gLevelFade.mode = 0;
        }
        break;
    default:
        if (gLevelFade.wait == 0) {
            gLevelFade.mode = 0;
        }
        break;
    }
}

/* Fades the picture out to the colour: the level rises from 0 to 1 over `frames`, so the cover grows. The count is in
   60ths of a second: in normal play (gOptions.halfRate 1, 30 frames a second) it is halved into frames; at 60 frames a
   second (the COLLECTION only) it is used as it is. The rooms call it when leaving, and message scenes when they start.
   A fade already running goes on from its level.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 LevelFade_ToColour(s16 frames, u32 color) {
    LevelFade *f = &gLevelFade;

    if (gLevelFade.mode != 2 && gLevelFade.mode != 1) {
        f->level = 0.0f;
    }
    frames = frames >> gOptions.halfRate;
    if (frames == 0) {
        frames = 1;
    }
    f->color = color;
    f->step = 1.0f / frames;
    gLevelFade.mode = 1;
    gLevelFade.wait = 1;
    return 1;
}

/* Fades the picture in from the colour: the level falls from 1 to 0 over `frames`, so the cover goes. The count is in
   60ths of a second: in normal play (gOptions.halfRate 1, 30 frames a second) it is halved into frames; at 60 frames a
   second (the COLLECTION only) it is used as it is. The rooms call it after loading. A fade already running goes on
   from its level.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 LevelFade_FromColour(s16 frames, u32 color) {
    LevelFade *f = &gLevelFade;

    if (gLevelFade.mode != 2 && gLevelFade.mode != 1) {
        f->level = 1.0f;
    }
    f->color = color;
    frames = frames >> gOptions.halfRate;
    if (frames == 0) {
        frames = 1;
    }
    f->step = -1.0f / frames;
    gLevelFade.mode = 2;
    gLevelFade.wait = 2;
    return 1;
}

/* Stops the level fade at once and clears its wait. Runs when a game starts or ends and when a scene's memory is let go
   (GameTask_Init, GamePhase_LeaveGame, release_scene_subsystems and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void LevelFade_Stop(void) {
    gLevelFade.mode = 0;
    gLevelFade.wait = 0;
}

/* Whether the level fade has reached its end (its wait is LEVEL_FADE_DONE).
   Called every frame while the game waits for a room change or a message to fade.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 LevelFade_IsDone(void) {
    return gLevelFade.wait == LEVEL_FADE_DONE;
}

/* Drawing the fades. */

/* Remembers a message action of kind 2 (a colour key) as the one the backdrop's colour starts from; other kinds are
   ignored.
   Called while a message scene plays its actions.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Backdrop_RememberColourKey(MsgAction *e) {
    if (e->kind == 2) {
        gBackdropColourKey = e;
    }
}

/* The backdrop's colour. A message scene is a list of timed actions; an action of kind 2 is a colour key (a colour the
   backdrop should have at that time). The colour is blended from the current key toward the next key by the time
   between them; it is the key's own colour when the next key has no time (0xFFFF) or does not come later. The colour is
   kept in the action's bits[] numbers (alpha, red, green, blue). Runs every frame while a message scene plays
   (Msg_RunFrame).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Backdrop_UpdateColour(void) {
    MsgAction *k = gBackdropColourKey;
    MsgAction *n;
    MsgAction *next;
    s32 i;
    s32 d;
    s32 t0;
    f32 f;

    if (k == NULL) {
        return;
    }
    i = 1;
    do {
        n = &k[i];
        if (n->kind == 2) {
            if (n->time != 0xFFFF && k->time < n->time) {
                next = n;
            } else {
                next = NULL;
            }
            goto found;
        }
    } while (++i <= 32);
#ifdef VERSION_F2
    next = NULL; /* File 2 uses the key's own colour when no next key follows; File 1 keeps the last colour */
#else
    return;
#endif
found:
    if (next == NULL) {
        gBackdropRect.color = (k->bits[3] << 24) | (k->bits[0] << 16) | (k->bits[1] << 8) | k->bits[2];
        return;
    }
    t0 = k->time / 2;
    d = next->time / 2 - t0;
    if (d == 0) {
        f = 1.0f;
    } else {
        f = (f32)(gMsgWork.frames / 2 - t0) / (f32)d;
    }
    gBackdropRect.color = ((s32)(k->bits[3] + f * (next->bits[3] - (f32)k->bits[3])) << 24) |
                          ((s32)(k->bits[0] + f * (next->bits[0] - (f32)k->bits[0])) << 16) |
                          ((s32)(k->bits[1] + f * (next->bits[1] - (f32)k->bits[1])) << 8) |
                          (s32)(k->bits[2] + f * (next->bits[2] - (f32)k->bits[2]));
}

/* Clears the backdrop and sets it up as a 640 by 480 screen-dot rectangle of this colour with no colour key. It does
   not set the byte that lets it be drawn (D_0048BF88: see Backdrop_DrawBarsAndFade). Runs when a game ends and the
   results show.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Backdrop_Init(u32 color) {
    memset(gBackdrop, 0, sizeof(gBackdrop));
    gBackdropRect.color = color;
    gBackdropColourKey = NULL;
    gBackdropRect.x1 = 640;
    gBackdropRect.y1 = 480;
    gBackdropRect.x0 = 0;
    gBackdropRect.y0 = 0;
}

#ifdef VERSION_F2
/* Draws the backdrop rectangle (when the game is running, a message scene is playing, so the byte D_0048BF88 is set,
   and its colour is not fully clear), the letterbox bars (when they are up), then the level fade. Runs every frame in
   play (Ingame_RenderFrameF2), on message screens and at start-up. The test of feature 0x58
   (disabled_feature_query_zero) always answers 0 in the released game, so it never stops the drawing. File 2 sets the
   blend family too, and draws its own level fade.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Backdrop_DrawBarsAndFade(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (gOptions.inGame != 0 && *(s8 *)D_48BF88 != 0 && (gBackdropRect.color & 0xFF000000)) {
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&gBackdropRect);
    }
    if (gLetterbox.mode != 0) {
        flSetRenderState(RS_BLEND_OP, 0);
        flSetRenderState(RS_ALPHA_TEST, RS_CMP_NOTEQUAL);
        flSetRenderState(RS_ALPHA_REF, 0);
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        Sprite2D_DrawRectScreen(&gLetterbox.top);
        Sprite2D_DrawRectScreen(&gLetterbox.bottom);
    }
    draw_fade_overlay();
}
#else
/* Draws the backdrop rectangle (when the game is running, a message scene is playing, so the byte at 0x48BF88,
   D_0048BF88, is set, and its colour is not fully clear), the letterbox bars (when they are up), then the level fade.
   Runs every frame in play (Ingame_RenderFrame), on message screens and at start-up. The test of feature 0x58
   (disabled_feature_query_zero) always answers 0 in the released game, so it never stops the drawing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Backdrop_DrawBarsAndFade(void) {
    if (disabled_feature_query_zero(0x58) != 0) {
        return;
    }
    if (gOptions.inGame != 0 && *(s8 *)PS2_RAM(0x48BF88) != 0 && (gBackdropRect.color & 0xFF000000)) {
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        Sprite2D_DrawRectScreen(&gBackdropRect);
    }
    if (gLetterbox.mode != 0) {
        flSetRenderState(RS_ZWRITE, 0);
        set_blend_mode(4, 5);
        flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
        Sprite2D_DrawRectScreen(&gLetterbox.top);
        Sprite2D_DrawRectScreen(&gLetterbox.bottom);
    }
    LevelFade_Draw();
}
#endif

/* Draws the level fade's cover over the screen in its colour, with the level as the alpha (see-through level: 0 clear,
   1.0 solid, times 255), while the fade is in use (its wait is not 0) and the level is not zero. Runs every frame the
   backdrop's bars and fade are drawn, and when a save starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void LevelFade_Draw(void) {
    LevelFade *f = &gLevelFade;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && gLevelFade.wait != 0) {
        a = 255.0f * f->level;
        if (a != 0) {
            flSetRenderState(RS_ZWRITE, 0);
            f->rect.color = (f->color & 0xFFFFFF) | ((a & 0xFF) << 24);
            set_blend_mode(4, 5);
            flSetRenderState(RS_BLEND, RS_BLEND_ALPHA);
            Sprite2D_DrawRectScreen(&gLevelFade.rect);
        }
    }
}

/* Starts the full-screen fade over `frames` steps (one a frame, 30 a second) in `color`. With toColour 0 the cover
   starts solid and fades away, so the picture appears; with any other toColour the cover starts clear and the picture
   fades to the colour. unk8 (not named yet) is set to frames + 1. Called by the network screens' fades
   (Net_fade_execute).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FullFade_Start(s32 toColour, u32 color, s32 frames) {
    Fade *f = &gFullscreenFade;

    if (toColour == 0) {
        f->state = 1;
        f->toColour = toColour;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0xFF;
        f->level = 1.0f;
        f->speed = 1.0f / (f32)frames;
    } else {
        f->state = 1;
        f->toColour = toColour;
        f->color = color;
        f->unk8 = frames + 1;
        f->alpha = 0;
        f->level = 0.0f;
        f->speed = 1.0f / (f32)frames;
    }
}
