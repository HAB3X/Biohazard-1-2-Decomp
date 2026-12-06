#include "common.h"

u32 *append_gs_host_to_local_image_upload_dma_reference_packet_candidate(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 *func_006B8780(u8 *o, u32 *p);
u32 *func_006B8810(u8 *o, u32 *p);

u32 *func_006B8780(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0x3C);

    for (; i < *(u32 *)(o + 0x14); i++) {
        p = append_gs_host_to_local_image_upload_dma_reference_packet_candidate(p, *(u32 *)(o + 0x1C) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}

u32 *func_006B8810(u8 *o, u32 *p) {
    u32 i = 0;
    s32 dbp = *(s32 *)(o + 0xC8);

    for (; i < *(u32 *)(o + 0xA0); i++) {
        p = append_gs_host_to_local_image_upload_dma_reference_packet_candidate(p, *(u32 *)(o + 0xA8) + (i << 10), dbp, 1, 0, 0, 0, 16, 16);
        dbp += 4;
    }
    return p;
}
