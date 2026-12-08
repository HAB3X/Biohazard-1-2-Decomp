/* GAME.BIN: one UI marker sprite drawn from the position table. */

#include "common.h"

/* A 2D sprite (12 bytes): its picture, or (kind not 0) a plain box. */
typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Sprite2;

extern s16 D_006FEDA0[][2];

void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(Sprite2 *s, s32 n, u32 color);

/* Draws a 40 by 16 sprite at the position the table gives for entry n. */
void func_006B5440(s32 n) {
    Sprite2 s;

    s.id = 0x12;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDA0[n][0];
    s.y = D_006FEDA0[n][1];
    s.w = 0x28;
    s.h = 0x10;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
}
