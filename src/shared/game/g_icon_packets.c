/* GAME.BIN: the GS packet builder for the file icon of the in-game menus: it queues the icon's texture upload and
   draws it as one sprite, centred on the screen and scaled to its width. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* A file icon: the 128 by 128 texture of a save slot. */
typedef struct {
    u8 padC4[0xC4];
    u32 tbp;            /* 0xC4: GS address of the texture */
    s32 cbp;            /* 0xC8: GS address of the first palette */
} FileIcon;

extern s32 D_00281DBC[];    /* screen width */
extern s32 D_00281DC0[];    /* screen height */
extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */

/* match: declared without a prototype, as the original callers see it (the arguments are passed as plain ints). */
u32 *append_gs_host_to_local_image_upload_dma_reference_packet_candidate();

/* Builds the packet that uploads a file icon's 128 by 128 texture and draws it; clutIndex picks the palette. */
u32 *build_file_icon_packet(FileIcon *icon, u32 *p, u32 src, s32 clutIndex) {
    s32 i;
    s32 offsetY;
    s32 x;
    s32 y;
    s32 offsetX;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 cbp;
    s32 screenWidth;
    u32 height;
    u32 width;
    f32 scale;
    f32 sprX;
    f32 sprW;

    p = append_gs_host_to_local_image_upload_dma_reference_packet_candidate(p, src, icon->tbp, 2, 0x13, 0, 0, 0x80, 0x80);
    screenWidth = D_00281DBC[0];
    offsetY = VER(0xB80, 0x980);
    x = ((0x1000 - screenWidth) / 2) << 4;
    y = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    height = 0x800;
    scale = (f32)screenWidth / 640.0f;
    sprX = 256.0f * scale;
    sprW = 128.0f * scale;
    offsetX = (s32)(16.0f * sprX);
    width = (u32)(16.0f * sprW);
    if (D_00281DB4[0] == 0) {
        offsetY >>= 1;
        height >>= 1;
    }
    cbp = icon->cbp;
    x0 = x + offsetX;
    y0 = y + offsetY;
    x1 = x0 + width;
    y1 = y0 + height;
    for (i = 0; i < clutIndex; i++, cbp += 4) {
    }
    /* DMA tag and VIF DIRECT code */
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    /* GIF tag: three A+D writes (TEXFLUSH, TEX0_1, TEX1_1) */
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((icon->tbp | ((((u64)0xDD30 << 16) | 0x8000) | ((u64)5 << 32))) | ((u64)(u32)cbp << 37)) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6;
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14;
    /* GIF tag: one sprite given as PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156;
    ((u64 *)p)[13] = ((u64)0x8040 << 16) | 0x4040;
    ((u64 *)p)[14] = 0;
    ((u64 *)p)[15] = ((u64)x0 | ((u64)y0 << 16)) | ((u64)-16 << 32);
    ((u64 *)p)[16] = 0x07F807F8;
    ((u64 *)p)[17] = ((u64)x1 | ((u64)y1 << 16)) | ((u64)-16 << 32);
    return p + 36;
}
