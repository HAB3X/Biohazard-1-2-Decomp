// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > append_item_icon_sprite_f2.c */
/* The picture of an item in File 2's menus. */

#include "common.h"
#include "append_item_icon_sprite_f2.h"

/* Adds the picture of an item to the drawing list: loads it, then draws it at its place, half as wide for shift 1.
   File 2 only. */
u32 *append_item_icon_sprite(ItemIconPicture *icon, u32 *p, u32 src, s32 shift) {
    s32 x0;
    s32 i;
    s32 offY;
    s32 offX;
    u32 height;
    s32 x;
    s32 y;
    u32 width;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 cbp;
    u32 texW;
    u32 texSw;
    u64 xy0;
    u64 uv;
    u64 xy1;
    f32 scale;

    p = append_gs_image_upload_dma_packet(p, src, icon->tbp, 1, 0x13, 0, 0, icon->texW, icon->texW);
    offY = icon->sprY << 4;
    x = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = icon->sprW << 4;
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (s32)((f32)(icon->sprX << 4) * scale);
    width = height >> shift;
    width = (u32)((f32)width * scale);
    if (D_00281DB4[0] == 0) {
        offY >>= 1;
        height >>= 1;
    }
    x0 = x + offX;
    y0 = y + offY;
    x1 = x0 + width;
    y1 = y0 + height;
    cbp = icon->cbp;
    texW = icon->texW << 4;
    texSw = texW >> shift;
    for (i = 0; i < icon->clutIndex; i++, cbp += 4) {
    }
    xy0 = (u64)x0 | ((u64)y0 << 16);
    uv = (u64)(u32)(texSw - 8) | ((u64)(u32)(texW - 8) << 16);
    xy1 = (u64)x1 | ((u64)y1 << 16);
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0x9930 << 16) | 0x4000) | ((u64)5 << 32))) | ((u64)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = icon->color;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)icon->depth << 32) | xy0;
    ((u64 *)p)[16] = uv;
    ((u64 *)p)[17] = ((u64)icon->depth << 32) | xy1;
    return p + 36;
}
