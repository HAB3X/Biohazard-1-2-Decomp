#include "common.h"

u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 *func_006B8780(u8 *o, u32 *p);
u32 *func_006B8810(u8 *o, u32 *p);

/* Appends upload packets for an item icon's palettes, one 16 by 16 block each, and returns the next packet. */
u32 *func_006B8780(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0x3C);

    for (; i < *(u32 *)(o + 0x14); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0x1C) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

/* Appends upload packets for a file's palettes, one 16 by 16 block each, and returns the next packet. */
u32 *func_006B8810(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0xC8);

    for (; i < *(u32 *)(o + 0xA0); i++) {
        p = append_gs_image_upload_dma_packet(p, *(u32 *)(o + 0xA8) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}
