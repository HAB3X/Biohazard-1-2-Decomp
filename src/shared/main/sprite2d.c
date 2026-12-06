// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* Capcom's fl 2D primitives (lines, sprites and triangles as GS packets built on the scratchpad), and the
   flat rectangles the fades and the screen clear draw. */
#include "system.h"
#include "ps2mem.h"
#include "sprite2d.h"
#include "fltex.h"
#include "vu0.h"

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

void copy_quadwords_forward_nonzero_count(u128 *src, u128 *dst, s32 n);   /* copy n quadwords (assembly) */

extern u32 D_00216460[];    /* sprite packet: tags, PRIM, RGBAQ, XYZ2 x2 */
extern u64 D_00213520[];    /* full-screen packet */
extern s32 flHeight;
extern s32 flWidth;
extern u32 D_00216410[];    /* textured sprite packet: tags, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
extern u32 D_00216510[]; /* textured triangle packet: tags, PRIM, RGBAQ, (UV, XYZ2) x3 */
extern s32 D_00282154[]; /* the screen's x offset */
extern s32 D_00282158[]; /* and y */
extern f32 gSysZMax[]; /* (an array: read absolutely) */

/* GS packet templates (DMA tag, GIF tag, PRIM), one per primitive. */
extern u128 D_002123C0[], D_00212400[], D_00212450[], D_002124A0[], D_00212500[], D_00212540[], D_00212590[],
    D_002125E0[], D_00212620[], D_00212670[];
extern u16 D_0023BAA8;      /* the current texture */
extern f32 D_002771E0[];    /* the third of the three matrices a 3D point goes through */

s32 flPS2psAddQueue(u32 *pkt);
u32 convert_packed_color_components_to_guest_half_intensity_range_candidate(u32 c, s32 alphaOnly);
s16 flPS2ConvScreenX(s16 x);
s16 flPS2ConvScreenY(s16 y);
f32 flPS2ConvScreenFX(f32 x);
f32 flPS2ConvScreenFY(f32 y);
f32 flPS2ConvScreenFZ(f32 z);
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

/* Queue a GS packet (DMA tag, VIF codes, GIF data) built in place: copied to the frame's packet buffer
   and sent through VIF1 DIRECT. */
// src: MH1 0x00175120
s32 flPS2psAddQueue(u32 *pkt) {
    s32 n = (pkt[0] & 0x7FFF) + 1;
    u32 dst = flPS2GetSystemTmpBuff(n * 16, 16);

    pkt[0] |= 0x80000000;
    pkt[2] = 0x13000000;            /* FLUSHA */
    pkt[3] = (n - 1) | 0x51000000;  /* DIRECT n - 1 */
    copy_quadwords_forward_nonzero_count((u128 *)pkt, (u128 *)dst, n);
    DmaQueue_AddChain(0, (dst & 0x0FFFFFFF) | 0x40000000, (u32 *)dst, &flPs2VIF1Control);
    return 1;
}

/* Whether (x, y, z), after the screen offset, is on the 4096x4096 drawing area and in depth. */
static s32 test_offset_xy_in_gs_coordinate_range_and_depth_bounds_candidate(f32 x, f32 y, f32 z) {
    s32 lim = 0xFFF;

    x += (f32)D_00282154[0];
    y += (f32)D_00282158[0];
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

/* A line, dropped when an end is off the drawing area. */
/* likely: flps0002 (high; mh1-xbox's line handler, our clip test; packet PRIM is a line) */
// src: mh1-xbox flps0.c flps0002
s32 emit_colored_two_vertex_packet_from_signed_halfword_rectangle_candidate(Rect2D *r) {
    u32 c;
    s32 x;
    s32 y;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_002123C0, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(r->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, 1);
    x = flPS2ConvScreenX(r->x0);
    y = flPS2ConvScreenY(r->y0);
    if (!test_offset_xy_in_gs_coordinate_range_and_depth_bounds_candidate((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(r->x1);
    y = flPS2ConvScreenY(r->y1);
    if (!test_offset_xy_in_gs_coordinate_range_and_depth_bounds_candidate((s16)x, (s16)y, 1.0f)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A textured sprite. */
/* likely: flps0008 (medium; mh1-xbox's, without its UV clamp; packet PRIM is a textured sprite) */
// src: mh1-xbox flps0.c flps0008
s32 emit_textured_rectangle_from_signed_position_extent_and_uv_descriptor_candidate(Sprite2D *s) {
    u32 c;
    s32 x;
    s32 y;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212400, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, 1);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 << 4) | ((s64)(s->v0 << 4) << 16);
    x = flPS2ConvScreenX(s->x);
    y = flPS2ConvScreenY(s->y);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZ(x, y);
    *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 << 4) | ((s64)(s->v1 << 4) << 16);
    x = flPS2ConvScreenX(s->x + s->w);
    y = flPS2ConvScreenY(s->y + s->h);
    *(u64 *)PS2_SPR(0x70000048) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A flat triangle. */
/* likely: flps0009 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps0009
s32 emit_three_vertex_screen_triangle_with_shared_color_candidate(FlatTri2D *t) {
    u32 c;
    s32 x;
    s32 y;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212450, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(t->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, 1);
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    *(u64 *)PS2_SPR(0x70000030) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZ(x, y);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    *(u64 *)PS2_SPR(0x70000040) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A textured triangle of the current texture, its UVs kept inside it. */
/* likely: flps000C (high; mh1-xbox's, with a fixed colour) */
// src: mh1-xbox flps0.c flps000C
s32 emit_textured_screen_triangle_with_texture_limited_uv_pairs_candidate(TexTri2D *t) {
    FlTexture *tex;
    s32 x;
    s32 y;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_002124A0, (u128 *)PS2_SPR(0x70000000), 3);
    tex = &flTexture[D_0023BAA8 - 1];
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(0x80808080, 1);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u0, (u16 *)&t->v0);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(t->u0 << 4) | ((s64)(t->v0 << 4) << 16);
    x = flPS2ConvScreenX(t->x0);
    y = flPS2ConvScreenY(t->y0);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u1, (u16 *)&t->v1);
    *(u64 *)PS2_SPR(0x70000040) = (s64)(t->u1 << 4) | ((s64)(t->v1 << 4) << 16);
    x = flPS2ConvScreenX(t->x1);
    y = flPS2ConvScreenY(t->y1);
    *(u64 *)PS2_SPR(0x70000048) = PRIM_XYZ(x, y);
    flPS2CheckUV((s16 *)tex, (u16 *)&t->u2, (u16 *)&t->v2);
    *(u64 *)PS2_SPR(0x70000050) = (s64)(t->u2 << 4) | ((s64)(t->v2 << 4) << 16);
    x = flPS2ConvScreenX(t->x2);
    y = flPS2ConvScreenY(t->y2);
    *(u64 *)PS2_SPR(0x70000058) = PRIM_XYZ(x, y);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A sprite at screen-space float corners. */
/* likely: flps0D00 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps0D00
s32 emit_float_screen_sprite_with_shared_rgbq_candidate(Sprite3D *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212500, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(l->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&l->q0);
    x = flPS2ConvScreenFX(l->x0);
    y = flPS2ConvScreenFY(l->y0);
    z = flPS2ConvScreenFZ(l->z0);
    *(u64 *)PS2_SPR(0x70000030) = PRIM_XYZF(x, y, z);
    x = flPS2ConvScreenFX(l->x1);
    y = flPS2ConvScreenFY(l->y1);
    z = flPS2ConvScreenFZ(l->z1);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A textured sprite at float corners, taken to GS screen space by hand. */
/* likely: flps0F00 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps0F00
s32 emit_float_textured_screen_sprite_with_endpoint_st_products_candidate(TexSprite3D *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212540, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(s->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&s->q0);
    st = s->s0 * s->q0;
    tt = s->t0 * s->q0;
    *(u64 *)PS2_SPR(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = s->x0 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y0 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y0 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z0 - 1.0f) * flPs2State.zMax;
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZF(x, y, z);
    st = s->s1 * s->q1;
    tt = s->t1 * s->q1;
    *(u64 *)PS2_SPR(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = s->x1 - (f32)flPs2State.unk3AC;
    if (flPs2State.field == 0) {
        y = 0.5f * (s->y1 - (f32)flPs2State.unk3B0);
    } else {
        y = s->y1 - (f32)flPs2State.unk3B0;
    }
    z = -0.5f * (s->z1 - 1.0f) * flPs2State.zMax;
    *(u64 *)PS2_SPR(0x70000048) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A 3D line through the world, view and projection matrices, dropped when an end is clipped. */
/* likely: flps1300 (low; mh1-xbox's sprite handler, with a clip test and a line packet) */
// src: mh1-xbox flps0.c flps1300
s32 project_two_colored_points_and_emit_admitted_gouraud_line_candidate(WorldLine *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212590, (u128 *)PS2_SPR(0x70000000), 3);
    Mtx_Mul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    Mtx_Mul(m, m, D_002771E0);
    flvecApplyMatTrans(v, l->v0, m);
    v[3] = 1.0f / v[3];
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(l->color[0], 1);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_coordinate_range_and_depth_bounds_candidate(x, y, z)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000030) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(l->color[1], 1);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    if (!test_offset_xy_in_gs_coordinate_range_and_depth_bounds_candidate(x, y, z)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000040) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A 3D sprite through the matrices. */
/* likely: flps1300 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps1300
s32 project_two_points_and_emit_shared_color_sprite_candidate(WorldSprite *l) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 v[4];
    f32 m[16];

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_002125E0, (u128 *)PS2_SPR(0x70000000), 3);
    Mtx_Mul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    Mtx_Mul(m, m, D_002771E0);
    flvecApplyMatTrans(v, l->v0, m);
    v[3] = 1.0f / v[3];
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(l->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000030) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, l->v1, m);
    v[3] = 1.0f / v[3];
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A textured 3D sprite through the matrices. */
/* likely: flps1400 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps1400
s32 project_textured_sprite_endpoints_and_pack_reciprocal_weighted_st_candidate(TexWorldSprite *s) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212620, (u128 *)PS2_SPR(0x70000000), 3);
    Mtx_Mul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    Mtx_Mul(m, m, D_002771E0);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(s->color, 0);
    flvecApplyMatTrans(v, s->v0, m);
    v[3] = 1.0f / v[3];
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = s->s0 * v[3];
    tt = s->t0 * v[3];
    *(u64 *)PS2_SPR(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZF(x, y, z);
    flvecApplyMatTrans(v, s->v1, m);
    v[3] = 1.0f / v[3];
    st = s->s1 * v[3];
    tt = s->t1 * v[3];
    *(u64 *)PS2_SPR(0x70000040) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000048) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* A Gouraud-shaded, textured 3D triangle through the matrices. */
/* likely: flps1600 (high; mh1-xbox's matched C builds this code) */
// src: mh1-xbox flps0.c flps1600
s32 project_three_colored_textured_vertices_to_triangle_packet_candidate(WorldTri *t) {
    u32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 st;
    f32 tt;
    f32 v[4];
    f32 m[16];

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    copy_quadwords_forward_nonzero_count(D_00212670, (u128 *)PS2_SPR(0x70000000), 3);
    Mtx_Mul(m, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    Mtx_Mul(m, m, D_002771E0);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(t->color[0], 0);
    flvecApplyMatTrans(v, t->v0, m);
    v[3] = 1.0f / v[3];
    *(u64 *)PS2_SPR(0x70000028) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[0][0] * v[3];
    tt = t->st[0][1] * v[3];
    *(u64 *)PS2_SPR(0x70000030) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000038) = PRIM_XYZF(x, y, z);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(t->color[1], 0);
    flvecApplyMatTrans(v, t->v1, m);
    v[3] = 1.0f / v[3];
    *(u64 *)PS2_SPR(0x70000040) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[1][0] * v[3];
    tt = t->st[1][1] * v[3];
    *(u64 *)PS2_SPR(0x70000048) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000050) = PRIM_XYZF(x, y, z);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(t->color[2], 0);
    flvecApplyMatTrans(v, t->v2, m);
    v[3] = 1.0f / v[3];
    *(u64 *)PS2_SPR(0x70000058) = PRIM_RGBAQ(c, *(u32 *)&v[3]);
    st = t->st[2][0] * v[3];
    tt = t->st[2][1] * v[3];
    *(u64 *)PS2_SPR(0x70000060) = PRIM_ST(*(u32 *)&st, *(u32 *)&tt);
    x = flPS2ConvScreenFX(v[0]);
    y = flPS2ConvScreenFY(v[1]);
    z = flPS2ConvScreenFZ(v[2]);
    *(u64 *)PS2_SPR(0x70000068) = PRIM_XYZF(x, y, z);
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}

/* PS2 alpha (0-128) from 0-255: the alpha only, or (all 0) every channel. */
u32 convert_packed_color_components_to_guest_half_intensity_range_candidate(u32 c, s32 alphaOnly) {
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

#ifdef NON_MATCHING   /* register allocation, one instruction more */
/* Draw a rectangle given in 640x448 screen coordinates. */
s32 net_flps0004(Rect2D *r) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    y0 = r->y0 * 16;
    x0 = 16.0f * (r->x0 * sx);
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
    copy_quadwords_forward_nonzero_count((u128 *)D_00216460, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(r->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x0 | ((s64)y0 << 16));
    *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x1 | ((s64)y1 << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

/* Clear the screen to a colour: mode 0 with Z test, 1 without. */
s32 emit_full_viewport_colored_primitive_packet_candidate(u8 mode, u32 c) {
    switch (mode) {
    case 0:
        D_00213520[4] = 0x3200F;
        break;
    case 1:
        D_00213520[4] = 0x30003;
        break;
    default:
        return 0;
    }
    D_00213520[8] =
        ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16)) | ((u64)1 << 32);
    D_00213520[10] = (flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 16);
    D_00213520[12] = ((flPs2State.offsetX + flWidth) << 4) | ((u64)((flPs2State.offsetY + flHeight) << 4) << 16);
    D_00213520[14] = flPs2State.test[0];
    flPS2psAddQueue((u32 *)D_00213520);
    return 0;
}

/* A textured rectangle (the current texture) in 640x448 screen coordinates. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
s32 emit_textured_sprite_from_signed_halfword_descriptor_candidate(Sprite2D *s) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 == 0) {
        ox = (0x1000 - flPs2State.width) / 2;
        oy = (0x1000 - flPs2State.dispHeight) / 2;
        y = s->y * 16;
        sx = flPs2State.width / 640.0f;
        x = 16.0f * (s->x * sx);
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (flPs2State.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox * 16;
        y += oy * 16;
        copy_quadwords_forward_nonzero_count((u128 *)D_00216410, (u128 *)PS2_SPR(0x70000000), 3);
        c = convert_packed_color_components_to_guest_half_intensity_range_candidate(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) |
                                      ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}
#endif

/* A textured triangle (the current texture) in 640x448 screen coordinates. */
#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
s32 emit_textured_screen_triangle_with_three_uv_pairs_and_single_color(Tri2D *t) {
    s32 ox;
    s32 oy;
    s32 x0, x1, x2;
    s32 y0, y1, y2;
    f32 sx;
    u32 c;

    if (flPs2State.unk3F4 != 0) {
        return 1;
    }
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    sx = flPs2State.width / 640.0f;
    y0 = t->y0 * 16;
    y1 = t->y1 * 16;
    y2 = t->y2 * 16;
    x0 = 16.0f * (t->x0 * sx);
    x1 = 16.0f * (t->x1 * sx);
    x2 = 16.0f * (t->x2 * sx);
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
    copy_quadwords_forward_nonzero_count((u128 *)D_00216510, (u128 *)PS2_SPR(0x70000000), 3);
    c = convert_packed_color_components_to_guest_half_intensity_range_candidate(t->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16) |
                                   ((u64)((c >> 24) & 0xFF) << 24)) |
                                  ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(t->u0 * 16 + 8) | ((s64)(t->v0 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x0 | ((s64)y0 << 16));
    *(u64 *)PS2_SPR(0x70000040) = (s64)(t->u1 * 16 + 8) | ((s64)(t->v1 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x1 | ((s64)y1 << 16));
    *(u64 *)PS2_SPR(0x70000050) = (s64)(t->u2 * 16 + 8) | ((s64)(t->v2 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000058) = ((u64)(u32)flPs2State.zMax << 32) | ((s64)x2 | ((s64)y2 << 16));
    flPS2psAddQueue((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif
