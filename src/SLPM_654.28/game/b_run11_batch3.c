/* GAME.BIN (File 1 only): the item message's GS packet builders (run 11). Each writes a DMA tag, a GIF tag and
   A+D register pairs (TEX0, TEX1, ALPHA...) at p and returns the next free position. */

#include "common.h"
#include "ver.h"
#include "thing.h"

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value. */
u64 *append_item_message_alpha_mode_state_packet_candidate(u64 *p, u32 blend, s32 mode) {
    switch (mode) {
    case 0:
        ((u32 *)p)[0] = 0x10000004;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000004;
        p[2] = 3 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    case 1:
        ((u32 *)p)[0] = 0x10000002;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000002;
        p[2] = 1 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p += 4;
        break;
    case 2:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3400F;
        p[5] = 0x47;
        p += 6;
        break;
    case 3:
        ((u32 *)p)[0] = 0x10000003;
        ((u32 *)p)[1] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x51000003;
        p[2] = 2 | ((u64)0x10000000 << 32);
        p[3] = 0xE;
        p[4] = 0x3000F;
        p[5] = 0x47;
        p += 6;
        break;
    }
    switch (blend) {
    case 0:
        p[0] = 0xA1 | ((u64)0x80 << 32);
        p++;
        break;
    case 1:
        p[0] = 0x68 | ((u64)0x80 << 32);
        p++;
        break;
    case 2:
        p[0] = 0x58;
        p++;
        break;
    case 3:
        p[0] = 0x44;
        p++;
        break;
    case 4:
        p[0] = 0x54;
        p++;
        break;
    case 5:
        p[0] = 0x54;
        p++;
        break;
    }
    p[0] = 0x42;
    p++;
    if (mode == 0) {
        p[0] = 0;
        p[1] = 8;
        p += 2;
    }
    return p;
}

/* Writes the TEX0 and TEX1 registers for a picture of width w and height h at texture base tbp, with its
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h. */
u64 *append_item_message_texture_and_clut_registers_candidate(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
    s32 tw;
    s32 th;
    s32 tbw;

    th = 0;
    tw = 0;
    if (w > 0x200) {
        tw = 10;
    } else {
        s32 t = w;
        for (;;) {
            t = t >> 1;
            if (t <= 1) {
                break;
            }
            tw++;
        }
        tw++;
    }
    for (;;) {
        h = h >> 1;
        if (h <= 1) {
            break;
        }
        th++;
    }
    if (flush == 1) {
        p[0] = 3 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p[2] = 0;
        p[3] = 0x3F;
        p += 4;
    } else {
        p[0] = 2 | ((u64)0x10000000 << 32);
        p[1] = 0xE;
        p += 2;
    }
    tbw = w / 64;
    p[0] = ((u64)cbp << 37) | (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) | ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}
