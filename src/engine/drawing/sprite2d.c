// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | engine > drawing > sprite2d.c */
/* Capcom's fl 2D drawing pieces: flat and textured rectangles, sprites (rectangles that always face the screen),
   triangles and 3D lines, each sent to the GS (the PlayStation 2's graphics chip) as a packet, a short list of commands
   built in the scratchpad (a small fast memory beside the processor), and the flat rectangles the fades and the screen
   clear draw. Words used here:
     - textured: filled with a picture (the current texture) instead of one colour; u, v (or s, t) are the place in
       the picture each corner shows.
     - Gouraud shading: the colour blends smoothly from each corner's colour to the others'.
     - the matrices turn a point in the 3D world into a point on the screen: the world and view (where the camera
       is), then the projection (nearer things bigger).
     - the GS takes colours 0 to 128 (128 full), not 0 to 255.
   Most come in pairs: the "Game" ones take the game's pixel coordinates (through flPS2ConvScreenX and Y), the "Screen"
   ones a fixed 640 by 448 screen (scaled to the display's width here).
   Games: Both games.
   Versions: Japanese. */
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"
#include "fltex.h"
#include "vu0.h"
#include "engine_memory_decls.h"
#include "engine_drawing_decls.h"
#include "sprite2d_decls.h"


/* flPs2State.zMax read straight from its address (not through the structure's base), as the screen
   primitives below do. */
#define ZMAX_ABS (*(f32 *)&flPs2State.zMax)

/* GS packet templates (DMA tag, GIF tag, PRIM), one per primitive. */
u32 gFlatRectPacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000041U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gTexturedRectPacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gFlatTrianglePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x54000000U, 0x00055510U, 0x00000000U,
    0x0000004BU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gTexturedTrianglePacket[24] = {
    0x70000005U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x84000000U, 0x53535310U, 0x00000000U,
    0x00000153U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gFloatSpritePacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gFloatTexturedSpritePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00525210U, 0x00000000U,
    0x00000056U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gWorldLinePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x54000000U, 0x00051510U, 0x00000000U,
    0x00000049U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gWorldSpritePacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gWorldTexturedSpritePacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00525210U, 0x00000000U,
    0x00000056U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gWorldTexturedTrianglePacket[28] = {
    0x70000006U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0xA4000000U, 0x15215210U, 0x00000052U,
    0x0000005BU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u64 gScreenClearPacket[16] = {
    0x70000007ULL, 0x0ULL, 0x1000000000008006ULL, 0xEULL,
    0x0ULL, 0x47ULL, 0x6ULL, 0x0ULL,
    0x0ULL, 0x1ULL, 0x0ULL, 0x5ULL,
    0x0ULL, 0x5ULL, 0x0ULL, 0x47ULL,
};

u32 gScreenTexturedRectPacket[20] = {
    0x70000004U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x64000000U, 0x00535310U, 0x00000000U,
    0x00000156U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gScreenRectPacket[16] = {
    0x70000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x44000000U, 0x00005510U, 0x00000000U,
    0x00000046U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gScreenGradientRectPacket[28] = {
    0x70000006U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x94000000U, 0x15151510U, 0x00000005U,
    0x0000004CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 gScreenTexturedTrianglePacket[24] = {
    0x70000005U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00008001U, 0x84000000U, 0x53535310U, 0x00000000U,
    0x00000153U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s32 flPS2psAddQueue(u32 *pkt);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
s16 flPS2ConvScreenY(s16 y);
void flPS2CheckUV(s16 *t, u16 *u, u16 *v);

/* RGBAQ from a 0xAARRGGBB colour and Q's bits. */
#define PRIM_RGBAQ(c, q)                                                                                               \
    ((u64)(((c) >> 16) & 0xFF) | ((u64)(((c) >> 8) & 0xFF) << 8) | ((u64)((c) & 0xFF) << 16) |                         \
     ((u64)(((c) >> 24) & 0xFF) << 24) | ((u64)(q) << 32))
/* XYZ2 from screen coordinates, at the far end of the depth range. */
#define PRIM_XYZ(x, y)                                                                                                 \
    (((u64)(u32)flPs2State.zMax << 32) |                                                                               \
     (((flPs2State.offsetX + (s16)(x)) << 4) | ((u64)((flPs2State.offsetY + (s16)(y)) << 4) << 16)))
#define PRIM_XYZF(x, y, z)                                                                                             \
    (((u64)(u32)(z) << 32) | (((s32)((f32)flPs2State.offsetX + (x)) << 4) |                                            \
                              ((u64)((s32)((f32)flPs2State.offsetY + (y)) << 4) << 16)))
#define PRIM_ST(s, t) ((u64)(s) | ((u64)(t) << 32))
#ifdef VERSION_F2_PAL
#define PACKET_POINTER u64 *word;
#define PACKET_START() word = (u64 *)PS2_SPR(0x70000028)
#define PACKET_WORD(address) *word++
#else
#define PACKET_POINTER
#define PACKET_START()
#define PACKET_WORD(address) *(u64 *)PS2_SPR(address)
#endif

/* Sends a packet (a short list of drawing commands) built in the scratchpad (the console's small fast memory) to the
   graphics chip (the GS). It finishes the packet's headings: one asking the chip to finish what it is drawing first
   (FLUSHA), and one passing the next n - 1 16-byte units straight to the chip (DIRECT). Then it copies the packet to
   the frame's temporary memory and queues it for the copier that feeds the chip (DMA). Returns 1. Every flat rectangle,
   triangle, sprite and line of the menus, map and effects goes out through it (Prim_Sprite, Browser_EmitSolidRect and
   the drawing functions below), many times a frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00175120
s32 flPS2psAddQueue(u32 *pkt) {
    s32 n = (pkt[0] & 0x7FFF) + 1;
    u32 dst = flPS2GetSystemTmpBuff(n * 16, 16);

    pkt[0] |= 0x80000000;
    pkt[2] = 0x13000000;            /* FLUSHA */
    pkt[3] = (n - 1) | 0x51000000;  /* DIRECT n - 1 */
    flPS2_Mem_move16_16A((u128 *)pkt, (u128 *)dst, n);
    DmaQueue_AddChain(0, (dst & 0x0FFFFFFF) | 0x40000000, (u32 *)dst, &flPs2VIF1Control);
    return 1;
}

/* Answers 1 when a point (x, y, z), after the screen's offset, is inside the graphics chip's 4096 by 4096 drawing area
   and its depth range (0 to gSysZMax, the depth record's top), else 0 (the point would wrap round and draw in the wrong
   place). Asked by Sprite2D_DrawRectGame and project_and_emit_gouraud_line for each corner.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
static s32 test_offset_xy_in_gs_range(f32 x, f32 y, f32 z) {
    s32 lim = 0xFFF;

    x += (f32)gScreenOffsetX[0];
    y += (f32)gScreenOffsetY[0];
    if ((f32)lim < x) {
        return 0;
    }
    if (!(0.0f <= x)) {
        return 0;
    }
    if ((f32)lim < y) {
        return 0;
    }
    if (!(0.0f <= y)) {
        return 0;
    }
    if (z < 0.0f) {
        return 0;
    }
    return !(gSysZMax[0] < z);
}

/* Draws a flat rectangle of one colour between two corners (x0, y0) and (x1, y1) in game pixels (the dots of the game's
   own screen, before flPS2ConvScreenX and Y turn them into the chip's). Returns 0 when a corner is outside the chip's
   drawing area, else 1 (also when drawing is off). Used for the map screen, the item lists and the title's colour grid.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps0002
s32 Sprite2D_DrawRectGame(Rect2D *r) {
    u32 c;
    s32 x;
    s32 y;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gFlatRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(r->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot (<< 4 multiplies by 16). */
    x = flPS2ConvScreenX(r->x0);
    y = flPS2ConvScreenY(r->y0);
    if (!test_offset_xy_in_gs_range((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    PACKET_WORD(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(r->x1);
    y = flPS2ConvScreenY(r->y1);
    if (!test_offset_xy_in_gs_range((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a rectangle filled with part of the current picture, in game pixels, from a sprite record: the picture's
   corners (u0, v0) top left and (u1, v1) bottom right, laid over the box at x, y of size w by h. The picture's corners
   are not kept inside the picture. Used for the online screens' overlay boxes (draw_overlay_rectangles).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps0008
s32 Sprite2D_DrawTexRectGame(Sprite2D *s) {
    u32 c;
    s32 x;
    s32 y;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gTexturedRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    /* The picture's corner (u across, v down, in the picture's dots), in sixteenths of a dot (<< 4). */
    PACKET_WORD(0x70000030) = (s64)(s->u0 << 4) | ((s64)(s->v0 << 4) << 16);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot (<< 4 multiplies by 16). */
    x = flPS2ConvScreenX(s->x);
    y = flPS2ConvScreenY(s->y);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    PACKET_WORD(0x70000040) = (s64)(s->u1 << 4) | ((s64)(s->v1 << 4) << 16);
    x = flPS2ConvScreenX(s->x + s->w);
    y = flPS2ConvScreenY(s->y + s->h);
    PACKET_WORD(0x70000048) = PRIM_XYZ(x, y);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a single-colour triangle from three points in game pixels. Used for the doors on the map screen
   (Map_DrawDoors).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps0009
s32 emit_flat_screen_triangle(FlatTri2D *t) {
    u32 c;
    s32 x;
    s32 y;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gFlatTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(t->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot (<< 4 multiplies by 16). */
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    PACKET_WORD(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    PACKET_WORD(0x70000040) = PRIM_XYZ(x, y);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a triangle filled with the current picture from three points in game pixels, each with its place in the picture
   (u across, v down) kept inside the picture (flPS2CheckUV). Used by the map screen (Map_DrawScreen).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps000C
s32 Sprite2D_DrawTexTriGame(TexTri2D *t) {
    FlTexture *tex;
    s32 x;
    s32 y;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    tex = &flTexture[gCurrentTexture - 1];
    PACKET_START();
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(0x80808080, 1);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u0, (u16 *)&t->v0);
    /* The picture's corner (u across, v down, in the picture's dots), in sixteenths of a dot (<< 4). */
    PACKET_WORD(0x70000030) = (s64)(t->u0 << 4) | ((s64)(t->v0 << 4) << 16);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot (<< 4 multiplies by 16). */
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    PACKET_WORD(0x70000038) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u1, (u16 *)&t->v1);
    PACKET_WORD(0x70000040) = (s64)(t->u1 << 4) | ((s64)(t->v1 << 4) << 16);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    PACKET_WORD(0x70000048) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u2, (u16 *)&t->v2);
    PACKET_WORD(0x70000050) = (s64)(t->u2 << 4) | ((s64)(t->v2 << 4) << 16);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    PACKET_WORD(0x70000058) = PRIM_XYZ(x, y);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a flat sprite (a rectangle of one colour that faces the screen) between two corners given as numbers with a
   decimal point (floats) in game pixels, with a depth each. q0, the colour's Q value (1 over the distance), goes in
   with the colour. Used for effects' flat pictures (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps0D00
s32 emit_float_screen_sprite(Sprite3D *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gFloatSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(l->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&l->q0);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot, with its depth. */
    x = flPS2ConvScreenFX(l->x0);
    y = flPS2ConvScreenFY(l->y0);
    z = flPS2ConvScreenFZ(l->z0);
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    x = flPS2ConvScreenFX(l->x1);
    y = flPS2ConvScreenFY(l->y1);
    z = flPS2ConvScreenFZ(l->z1);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a sprite filled with a picture between two corners given as numbers with a decimal point (floats) in game
   pixels, with a depth each. They are moved into the chip's screen places here, not by flPS2ConvScreenFX/FY. Used for
   effects' flat pictures (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps0F00
s32 emit_float_textured_sprite(TexSprite3D *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gFloatTexturedSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&s->q0);
    st = s->s0 * s->q0;
    tt = s->t0 * s->q0;
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    /* Each corner: the picture's place (s and t, its share of the picture's width and height) times q, then the screen
       place less the screen's offset (flPs2State.unk3AC across, unk3B0 down; not named yet), the height halved for one
       field at a time, and the depth turned from the lens's -1 to 1 into the chip's 0 to zMax (z = -0.5 x (z - 1) x
       zMax). */
    x = s->x0 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y0 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y0 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z0 - 1.0f) * flPs2State.zMax;
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    st = s->s1 * s->q1;
    tt = s->t1 * s->q1;
    PACKET_WORD(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = s->x1 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y1 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y1 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z1 - 1.0f) * flPs2State.zMax;
    PACKET_WORD(0x70000048) = PRIM_XYZF(x, y, z);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a line between two points of the 3D world, its colour blending from one end's to the other's. Returns 0 when an
   end is off the drawing area (nothing is drawn), else 1 (also when drawing is off). Used by the debug drawing of a
   model's axes (draw_unit_axes); players do not see it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps1300
s32 project_and_emit_gouraud_line(WorldLine *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];

    /* Drawing off: nothing to do. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy the packet's template to the scratchpad and make the matrix that takes a world point to the screen. */
    flPS2_Mem_move16_16A((u128 *)gWorldLinePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The matrix that takes a world point to the screen: the thing's own place (scratchpad slot 0, at 0x70003700), the
       camera's view (slot 0x21, at 0x70003F40), then the lens and screen (gProjViewportMatrix). */
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    /* The first end: its place on screen, depth and colour. */
    PACKET_START();
    flvecApplyMatTrans(v, l->v0, m);
    /* 1 over the point's distance (the perspective divide: far points come out smaller); the chip uses it to lay the
       colour and picture on in step with the distance. */
    v[3] = 1.0f / v[3];
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    c = convert_color_to_half_intensity(l->color[0], 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot, with its depth. */
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_range(x, y, z)) {
        return 0;
    }
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    /* The second end. */
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    c = convert_color_to_half_intensity(l->color[1], 1);
    PACKET_WORD(0x70000038) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_range(x, y, z)) {
        return 0;
    }
    PACKET_WORD(0x70000040) = PRIM_XYZF(x, y, z);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a sprite of one colour in the 3D world, between two corner points (v0 and v1), put on the screen through the
   matrices. Used for effects' flat pictures in the world (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps1300
s32 project_and_emit_flat_sprite(WorldSprite *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gWorldSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The matrix that takes a world point to the screen: the thing's own place (scratchpad slot 0, at 0x70003700), the
       camera's view (slot 0x21, at 0x70003F40), then the lens and screen (gProjViewportMatrix). */
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    PACKET_START();
    flvecApplyMatTrans(v, l->v0, m);
    /* 1 over the point's distance (the perspective divide: far points come out smaller); the chip uses it to lay the
       colour and picture on in step with the distance. */
    v[3] = 1.0f / v[3];
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    c = convert_color_to_half_intensity(l->color, 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot, with its depth. */
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000030) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a sprite filled with a picture in the 3D world, between two corner points (v0 and v1), put on the screen
   through the matrices. Used for effects' pictures in the world (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps1400
s32 project_and_emit_textured_sprite(TexWorldSprite *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gWorldTexturedSpritePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The matrix that takes a world point to the screen: the thing's own place (scratchpad slot 0, at 0x70003700), the
       camera's view (slot 0x21, at 0x70003F40), then the lens and screen (gProjViewportMatrix). */
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    flvecApplyMatTrans(v, s->v0, m);
    /* 1 over the point's distance (the perspective divide: far points come out smaller); the chip uses it to lay the
       colour and picture on in step with the distance. */
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = s->s0 * v[3];
    tt = s->t0 * v[3];
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot, with its depth. */
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, s->v1, m);
    v[3] = 1.0f / v[3];
    st = s->s1 * v[3];
    tt = s->t1 * v[3];
    PACKET_WORD(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000048) = PRIM_XYZF(x, y, z);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a triangle filled with a picture in the 3D world, its colours blending between its corners (Gouraud shading).
   Returns 1. Used for effects' pictures in the world (draw_picture_with_texture, Points_RotateAboutCenter).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: mh1-xbox flps0.c flps1600
s32 project_textured_triangle_packet(WorldTri *t) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];

    /* Drawing off: nothing to do. */
    PACKET_POINTER
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy the packet's template to the scratchpad and make the matrix that takes a world point to the screen. */
    flPS2_Mem_move16_16A((u128 *)gWorldTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The matrix that takes a world point to the screen: the thing's own place (scratchpad slot 0, at 0x70003700), the
       camera's view (slot 0x21, at 0x70003F40), then the lens and screen (gProjViewportMatrix). */
    flmatMul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    flmatMul(m, m, gProjViewportMatrix);
    /* Each corner in turn: its colour, its place in the texture (divided by its depth, so the picture is not bent) and
       its place on screen. */
    PACKET_START();
    c = convert_color_to_half_intensity(t->color[0], 0);
    flvecApplyMatTrans(v, t->v0, m);
    /* 1 over the point's distance (the perspective divide: far points come out smaller); the chip uses it to lay the
       colour and picture on in step with the distance. */
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[0][0] * v[3];
    tt = t->st[0][1] * v[3];
    PACKET_WORD(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    /* Each corner: turned into the chip's screen place, then written in sixteenths of a dot, with its depth. */
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000038) = PRIM_XYZF(x, y, z);
    c = convert_color_to_half_intensity(t->color[1], 0);
    flvecApplyMatTrans(v, t->v1, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000040) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[1][0] * v[3];
    tt = t->st[1][1] * v[3];
    PACKET_WORD(0x70000048) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000050) = PRIM_XYZF(x, y, z);
    c = convert_color_to_half_intensity(t->color[2], 0);
    flvecApplyMatTrans(v, t->v2, m);
    v[3] = 1.0f / v[3];
    PACKET_WORD(0x70000058) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[2][0] * v[3];
    tt = t->st[2][1] * v[3];
    PACKET_WORD(0x70000060) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    PACKET_WORD(0x70000068) = PRIM_XYZF(x, y, z);
    /* Send it. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Turns a colour (0xAARRGGBB, each part 0 to 255) into the graphics chip's 0 to 128 (the chip counts 128 as full
   strength, and above 128 brightens): 255 becomes 128, others are halved and a part that is not 0 stays at least 1.
   Only the alpha (how see-through) when alphaOnly is not 0, every part when 0. Used by every flat drawing that takes a
   colour (Prim_Sprite, Browser_EmitSolidRect, the drawings in this file and others).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly) {
    u8 b[4];
    s32 i;

    b[0] = c >> 16;
    b[1] = c >> 8;
    b[2] = c;
    b[3] = c >> 24;
    if (alphaOnly == 0) {
        for (i = 0; i < 4; i++) {
            if (b[i] == 0xFF) {
                b[i] = 0x80;
            } else if (b[i] != 0) {
                b[i] >>= 1;
                if (b[i] == 0) {
                    b[i] = 1;
                }
            }
        }
    } else {
        if (b[3] == 0xFF) {
            b[3] = 0x80;
        } else if (b[3] != 0) {
            b[3] >>= 1;
            if (b[3] == 0) {
                b[3] = 1;
            }
        }
    }
    return b[2] | ((b[1] << 8) | ((b[3] << 24) | (b[0] << 16)));
}
#ifdef VERSION_F2_PAL
#define DRAWN_WIDTH flWidth
#define DRAWN_HEIGHT flHeight
#else
#define DRAWN_WIDTH flPs2State.width
#define DRAWN_HEIGHT flPs2State.dispHeight
#endif

/* Draws a flat rectangle of one colour given in 640 by 448 screen units, its x scaled to the display's width. The
   fades, the brightness tint, the backdrop and many menu boxes use it (28 callers), every frame they show.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Sprite2D_DrawRectScreen(Rect2D *r) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    f32 sx;
    u32 c;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* The chip's drawing space is 4096 (0x1000) dots each way and the picture sits in its middle: ox and oy are the
       picture's top-left corner there, in sixteenths of a dot (the chip's unit). Screen units are 640 by 448: x is
       scaled to the display's real width (sx), and with one field (every other line) at a time the heights are halved.
       */
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x0 = 16.0f * (r->x0 * sx);
    y0 = r->y0 * 16;
    x1 = 16.0f * (r->x1 * sx);
    y1 = r->y1 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
    }
    x0 += ox;
    x1 += ox;
    y0 += oy;
    y1 += oy;
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gScreenRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(r->color, 1);
    /* Packed as the chip wants it: red, green, blue, the see-through level, then 1.0 (its Q value) in the top half. */
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    /* The two corners, at the far end of the depth range (ZMAX_ABS). */
    PACKET_WORD(0x70000030) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x0 | ((s64)y0 << 16));
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x1 | ((s64)y1 << 16));
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Fills the whole screen with a rectangle of colour c, with its own test setting for the graphics chip (TEST), then
   puts back the one saved. The packet's alpha is 0. Mode 0 (test setting 0x3200F) lets no dot through the alpha test,
   and a dot that fails still writes its depth, so this clears only the depth (how far away each dot is). Mode 1 (test
   setting 0x30003) lets every dot through, so it clears the colour too. Used when the screen is cleared before the
   fades and menus draw (FullFade_ClearAndDraw and others). Any other mode does nothing. Returns 0 (its siblings return
   1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Sprite2D_FillScreenRect(u8 mode, u32 c) {
    switch (mode) {
    case 0:
        gScreenClearPacket[4] = 0x3200F;
        break;
    case 1:
        gScreenClearPacket[4] = 0x30003;
        break;
    default:
        return 0;
    }
    /* The colour; then the corners, from the screen's top-left (offsetX, offsetY) to its bottom-right (plus flWidth,
       flHeight), in sixteenths of a dot (<< 4); then the saved test setting to put back. */
    gScreenClearPacket[8] =
        ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16)) | ((u64)1 << 32);
    gScreenClearPacket[10] = (flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 16);
    gScreenClearPacket[12] =
        ((flPs2State.offsetX + flWidth) << 4) | ((u64)((flPs2State.offsetY + flHeight) << 4) << 16);
    gScreenClearPacket[14] = flPs2State.test[0];
    flPS2psAddQueue((u32 *)gScreenClearPacket);
    return 0;
}

/* Draws a rectangle filled with the current picture in 640 by 448 screen units; the picture's corners (u, v) are not
   kept inside the picture. Most of the menus' pictures are drawn with it (34 callers: the start-up notices, the
   COLLECTION, the lobby).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Sprite2D_DrawTexRectScreen(Sprite2D *s) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* The chip's drawing space is 4096 (0x1000) dots each way and the picture sits in its middle: ox and oy are the
       picture's top-left corner there, in sixteenths of a dot (the chip's unit). Screen units are 640 by 448: x is
       scaled to the display's real width (sx), and with one field (every other line) at a time the heights are halved.
       */
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x = 16.0f * (s->x * sx);
    y = s->y * 16;
    w = 16.0f * (s->w * sx);
    h = s->h * 16;
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x += ox;
    y += oy;
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gScreenTexturedRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(s->color, 0);
    /* Packed as the chip wants it: red, green, blue, the see-through level, then 1.0 (its Q value) in the top half. */
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    /* The picture's corners in sixteenths of a dot (* 16), plus 8 (half a dot), so the chip takes each dot's middle. */
    PACKET_WORD(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x | ((s64)y << 16));
    PACKET_WORD(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
    PACKET_WORD(0x70000048) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* Draws a triangle filled with the current picture in 640 by 448 screen units; the picture's corners (u, v) are not
   kept inside the picture. Used for the pictures of the network and title choice screens (NetSelect_DrawPictures,
   draw_select_pictures).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Sprite2D_DrawTexTriScreen(Tri2D *t) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    f32 sx;
    u32 c;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* The chip's drawing space is 4096 (0x1000) dots each way and the picture sits in its middle: ox and oy are the
       picture's top-left corner there, in sixteenths of a dot (the chip's unit). Screen units are 640 by 448: x is
       scaled to the display's real width (sx), and with one field (every other line) at a time the heights are halved.
       */
    ox = (0x1000 - DRAWN_WIDTH) / 2 * 16;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 * 16;
    sx = DRAWN_WIDTH / 640.0f;
    x0 = 16.0f * (t->x0 * sx);
    y0 = t->y0 * 16;
    x1 = 16.0f * (t->x1 * sx);
    y1 = t->y1 * 16;
    x2 = 16.0f * (t->x2 * sx);
    y2 = t->y2 * 16;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    x2 += ox;
    y1 += oy;
    y2 += oy;
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gScreenTexturedTrianglePacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(t->color, 0);
    /* Packed as the chip wants it: red, green, blue, the see-through level, then 1.0 (its Q value) in the top half. */
    PACKET_WORD(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    /* The picture's corners in sixteenths of a dot (* 16), plus 8 (half a dot), so the chip takes each dot's middle. */
    PACKET_WORD(0x70000030) = (s64)(t->u0 * 16 + 8) | ((s64)(t->v0 * 16 + 8) << 16);
    PACKET_WORD(0x70000038) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x0 | ((s64)y0 << 16));
    PACKET_WORD(0x70000040) = (s64)(t->u1 * 16 + 8) | ((s64)(t->v1 * 16 + 8) << 16);
    PACKET_WORD(0x70000048) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x1 | ((s64)y1 << 16));
    PACKET_WORD(0x70000050) = (s64)(t->u2 * 16 + 8) | ((s64)(t->v2 * 16 + 8) << 16);
    PACKET_WORD(0x70000058) = ((u64)(u32)ZMAX_ABS << 32) | ((s64)x2 | ((s64)y2 << 16));
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}


typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color[4];       /* 0x08: top left, top right, bottom left, bottom right */
} GradientRect2D;

/* XYZ2 from coordinates already in the GS's 1/16 pixels, at the far end of the depth range. */
#define PRIM_XYZ_FIXED(x, y) (((u64)(u32)ZMAX_ABS << 32) | ((s64)(x) | ((s64)(y) << 16)))

/* Draws a screen rectangle (640 by 448 screen units) shaded between four corner colours. Used for the menus' shaded
   boxes (MenuText_DrawGradientBoxes, draw_shaded_boxes).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Sprite2D_DrawGradientRect(GradientRect2D *r) {
    PACKET_POINTER
    s32 ox;
    s32 oy;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    f32 scale;
    u32 c;

    /* Drawing switched off (flPs2State.drawOff): draw nothing, but answer 1. */
    if (flPs2State.drawOff != 0) {
        return 1;
    }
    /* Copy this shape's ready-made packet (its headings and settings for the graphics chip) into the scratchpad (the
       console's small fast memory, at 0x70000000), then fill in its colour and corners at fixed places in it, 8 bytes
       each from 0x70000028. */
    flPS2_Mem_move16_16A((u128 *)gScreenGradientRectPacket, (u128 *)PS2_SPR(0x70000000), 3);
    /* The chip's drawing space is 4096 (0x1000) dots each way and the picture sits in its middle: ox and oy are the
       picture's top-left corner there, in sixteenths of a dot (the chip's unit). Screen units are 640 by 448: x is
       scaled to the display's real width (sx), and with one field (every other line) at a time the heights are halved.
       */
    ox = (0x1000 - DRAWN_WIDTH) / 2 << 4;
    oy = (0x1000 - DRAWN_HEIGHT) / 2 << 4;
    scale = (f32)DRAWN_WIDTH / 640.0f;
    /* match: each corner's x before its y, as the original. */
    x0 = (s32)(16.0f * (r->x0 * scale));
    y0 = r->y0 << 4;
    x1 = (s32)(16.0f * (r->x1 * scale));
    y1 = r->y1 << 4;
    if (flPs2State.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
    }
    x0 += ox;
    x1 += ox;
    y0 += oy;
    y1 += oy;
    /* The colour, in the chip's 0 to 128 range (128 full strength). */
    PACKET_START();
    c = convert_color_to_half_intensity(r->color[0], 1);
    PACKET_WORD(0x70000028) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000030) = PRIM_XYZ_FIXED(x0, y0);
    c = convert_color_to_half_intensity(r->color[1], 1);
    PACKET_WORD(0x70000038) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000040) = PRIM_XYZ_FIXED(x1, y0);
    c = convert_color_to_half_intensity(r->color[2], 1);
    PACKET_WORD(0x70000048) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000050) = PRIM_XYZ_FIXED(x0, y1);
    c = convert_color_to_half_intensity(r->color[3], 1);
    PACKET_WORD(0x70000058) = PRIM_RGBAQ(c, 1);
    PACKET_WORD(0x70000060) = PRIM_XYZ_FIXED(x1, y1);
    /* Send the finished packet to the chip's queue. */
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
