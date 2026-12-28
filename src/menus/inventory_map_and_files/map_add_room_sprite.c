// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > map_add_room_sprite.c */
/* A room's picture on the map screen.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "map_add_room_sprite.h"

/* Adds the drawing commands (a packet) for one room's picture on the map: the sprite set up in map (its place, size,
   depth and colour, and where the picture lies in the texture), widened by the screen's width over 640 and halved in
   height when the screen draws half its lines. Answers where the packet ends. Runs for each room of the shown floor
   while the map is drawn.
   Name: worked out from what it does.
   match: the width of the screen is read a second time for its left edge.

   Games: Both games.
   Versions: Japanese. */
u8 *Map_AddRoomSprite(MapState *map, u8 *packet) {
    u32 *p = (u32 *)packet;
    s32 offsetY;
    s32 x0;
    s32 screenX;
    s32 screenY;
    s32 offsetX;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 u0;
    s32 screenWidth;
    u32 u1;
    u32 width;
    u32 v0;
    u32 height;
    u32 v1;
    f32 scale;
    u32 texWidth;
    u32 texHeight;
    u32 cbp;
    f32 spriteX;
    f32 spriteWidth;

    /* the corners, in sixteenths of a dot; the screen lies in the middle of the chip's 4096-dot area */
    offsetY = map->spriteY << 4;
    v0 = map->v << 4;
    u0 = map->u << 4;
    screenWidth = D_00281DBC[0];
    screenX = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    screenY = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = map->spriteH << 4;
    texHeight = map->vh << 4;
    texWidth = map->uw << 4;
    scale = (f32)screenWidth / 640.0f;
    spriteX = (f32)map->spriteX * scale;
    spriteWidth = (f32)map->spriteW * scale;
    offsetX = (s32)(16.0f * spriteX);
    width = (u32)(16.0f * spriteWidth);
    if (D_00281DB4[0] == 0) {
        offsetY >>= 1;
        height = height >> 1;
        texHeight >>= 1;
    }
    x0 = screenX + offsetX;
    x1 = x0 + width;
    y0 = screenY + offsetY;
    y1 = y0 + height;
    v1 = v0 + texHeight;
    u1 = u0 + texWidth;
    /* half a dot off each picture point (never below 0), then on again: together at least half a dot from 0 */
    if (u0 >= 8) {
        u0 -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v0 >= 8) {
        v0 -= 8;
    }
    if (v1 >= 8) {
        v1 = v1 - 8;
    }
    v1 += 8;
    u1 += 8;
    u0 += 8;
    v0 += 8;
    cbp = map->tbp2 + map->palette;
    /* DMA tag and VIF DIRECT code */
    p[0] = 0x10000008;
    p[2] = p[1] = 0;
    p[3] = 0x51000008;
    /* GIF tag, then three settings: the texture memory's flush, the texture (4 bits a dot), its smoothing */
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = (u32)map->tbp | ((u64)(map->width >> 6) << 14) | 0x1400000 | ((u64)map->tw << 26) |
                    ((u64)map->th << 30) | ((u64)4 << 32) | ((u64)cbp << 37) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    /* GIF tag, then one sprite: its colour, and a picture point and a screen point for each of two corners */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = map->rgba;
    ((u64 *)p)[14] = u0 | ((u64)v0 << 16);
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)map->spriteZ << 32);
    ((u64 *)p)[16] = u1 | ((u64)v1 << 16);
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)map->spriteZ << 32);
    return (u8 *)(p + 36);
}
