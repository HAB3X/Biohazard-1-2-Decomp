// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > game flow > room change > room_change.c */
/* The results screen's sprite drawer, which draws its pictures and plain boxes.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "task.h"
#include "game.h"
#include "object.h"
#include "message.h"
#include "gamedecl.h"
#include "room_change_decls.h"
#include "shared_types.h"
#include "src/game/game_flow/room_change/game_phases.h"


/* A 2D sprite (12 bytes): its picture (D_006D8F80), or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

typedef struct {
    s32 tex;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
} SpritePicW;          /* a picture: its texture (in gResultWork's table) and where in it */


typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;


/* gResultWork's work as ResultScreen_CountEntries reads it. */
typedef struct {
    u8 unk0[0x31C];
    u16 unk31C;         /* 0x31C: counts 0 to 0x1F, a step per sprite drawn */
    u8 unk31E[0x525 - 0x31E];
    u8 unk525;          /* 0x525: a bit per entry */
    s8 unk526;          /* 0x526: how many entries count */
    u8 unk527[0x530 - 0x527];
    s32 unk530[3];      /* 0x530: per entry (2: does not count) */
} Work23BEA4;


void Sprite2D_DrawTexRectScreen(SpriteQuad *q);
void Sprite2D_DrawRectScreen(SpriteBox *b);


#ifdef VERSION_F2
#endif


#pragma push

#pragma optimize_for_size off

/* Draws n sprites of the results screen in colour color, once a frame while it shows (the cursor and picture-cursor
   draws in screen_pictures.c call it): a sprite of kind 0 is a rectangle cut from one of the results pictures
   (mirrored when flip is set), any other kind a plain box. opaque 1 draws the pictures without see-through. Every
   picture sprite takes its picture and its rectangle from the same entry d (only the sprites move on, not d).
   Name: worked out from what it does. The "RoomChange" in it is older than what we know now: it draws the results
   screen's sprites (the results code sits in the room-change folder).
   Games: Both games.
   Versions: Japanese. */
void RoomChange_DrawSprites(Sprite2 *s, SpritePicW *d, s32 n, u32 color, s32 opaque) {
    /* Code note: match: built with the "optimize for size" setting off, and the loop written with jumps (goto), as
       in ScreenSprites_Draw and the original; a plain loop builds to different code. */
    u32 tex;
    SpriteBox b;
    SpriteQuad q;
    SpriteQuad *qp;
    s32 i;

    i = 0;
    goto test;
loop: {
    if (s->kind == 0) {
        tex = gResultWork[d->tex + 3];
        qp = &q;
        if (tex != 0) {
            if (opaque == 0) {
                set_blend_mode(4, 5);
            } else {
                set_blend_mode(4, 1);
            }
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            flReloadTexture(1, &tex);
            flSetRenderState(4, tex);
            qp->x = s->x;
            qp->y = s->y;
            qp->w = s->w;
            qp->h = s->h;
            qp->color = color;
            if (s->flip) {
                qp->u0 = d->u + d->w - 1;
                qp->u1 = d->u;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            } else {
                qp->u0 = d->u;
                qp->u1 = d->u + d->w - 1;
                qp->v0 = d->v;
                qp->v1 = d->v + d->h - 1;
            }
            Sprite2D_DrawTexRectScreen(qp);
        }
    } else {
        set_blend_mode(4, 5);
        b.x0 = s->x;
        b.y0 = s->y;
        b.x1 = b.x0 + s->w;
        b.y1 = b.y0 + s->h;
        b.color = color;
        Sprite2D_DrawRectScreen(&b);
    }
    i++;
    s++;
}
test:
    if (i < n) {
        goto loop;
    }
}

#pragma pop


#ifdef VERSION_F2
#endif

