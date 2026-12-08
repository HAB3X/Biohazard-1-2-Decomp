/* GAME.BIN (File 1 only): the files screen background's sprite drawer and the GS packet builders it calls. In the
   original the four builders are file-local functions above the drawer, which is what lets it keep its values in
   registers across their calls. */

#include "common.h"
#include "ver.h"

#ifdef NON_MATCHING /* func_006A9E20: 14 words differ (load order of the first three loads, the add operand order, the
                       store order of the picture box); 14 attempts. Needs the four builders moved here as statics. */
/* What the sprite drawn before it left behind. */
typedef struct {
    u8 pad0[0x1E];
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
} FileBgPrev;

/* The files screen background as the sprite drawer sees it (the FileBg block of mapdata.c). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;         /* 0x30 */
    u64 *cursor;        /* 0x34: the next free packet position */
    s32 tbp;            /* 0x38 */
    s32 cbp;            /* 0x3C */
    u8 pad40[0x84 - 0x40];
    s32 frame;          /* 0x84 */
    FileBgPrev prev;    /* 0x88 */
} FileBgDraw;

/* A sprite of the background: its screen box, its picture box and how it is blended. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 y;              /* 0x02 */
    s16 w;              /* 0x04 */
    s16 h;              /* 0x06 */
    s16 u;              /* 0x08 */
    s16 v;              /* 0x0A */
    u16 tw;             /* 0x0C */
    u16 th;             /* 0x0E */
    s32 color;          /* 0x10 */
    s32 depth;          /* 0x14 */
    s8 part;            /* 0x18 */
    s8 clut;            /* 0x19 */
    u8 flipU;           /* 0x1A */
    u8 pad1B[2];
    u8 flush;           /* 0x1D */
    u8 blend;           /* 0x1E */
    u8 mode;            /* 0x1F */
    void **uvSlots;     /* 0x20 */
} FileBgSprite;

typedef struct {
    s32 ofs;
    s32 w;
    s32 h;
    s32 tbp;
} FileBgPart;

extern FileBgDraw *D_0023BFD4;
extern FileBgPart D_006FF7C0[];
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];

static void patch_guest_dma_and_direct_qword_count_header(u32 *p, u32 n);

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register value. */
static u64 *append_item_message_alpha_mode_state_packet_candidate(u64 *p, u32 blend, s32 mode) {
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
static u64 *append_item_message_texture_and_clut_registers_candidate(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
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

static u64 *append_item_message_sprite_geometry_and_optional_uv_pointer_candidate(u64 *p, s32 *s, void **uv) {
    p[0] = 0x8001 | ((u64)0x64000000 << 32);
    p[1] = 0x535310;
    p[2] = 0x156;
    p[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 4;
    }
    p[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    p[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    p[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    p[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 8;
}

static void patch_guest_dma_and_direct_qword_count_header(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

void func_006A9E20(FileBgSprite *spr) {
    FileBgDraw *bg;
    FileBgPart *part;
    FileBgPrev *prev;
    u64 *body;
    u64 *tag;
    u64 *end;
    s32 tbp;
    s32 cbp;
    s32 w;
    s32 h;
    u64 *p;
    s32 mode;
    s32 box[10];
    f32 scale;
    s32 offX;
    s32 offY;
    void **uv;

    bg = D_0023BFD4;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = part->tbp + bg->tbp;
    w = part->w;
    h = part->h;
    p = bg->cursor;
    cbp = bg->cbp + spr->clut;
    if (bg->frame == 0) {
        prev->blend = spr->blend;
        prev->mode = 0;
        body = (tag = append_item_message_alpha_mode_state_packet_candidate(p, spr->blend, 0)) + 2;
        end = append_item_message_texture_and_clut_registers_candidate(body, tbp, cbp, w, h, spr->flush, 0);
    } else {
        if (prev->mode == spr->mode) {
            mode = 1;
        } else if (spr->mode == 0) {
            mode = 3;
        } else {
            mode = 2;
        }
        prev->blend = spr->blend;
        prev->mode = spr->mode;
        body = (tag = append_item_message_alpha_mode_state_packet_candidate(p, spr->blend, mode)) + 2;
        end = append_item_message_texture_and_clut_registers_candidate(body, tbp, cbp, w, h, spr->flush, 1);
    }
    scale = (f32)D_00281DBC[0] / 640.0f;
    offX = (0x1000 - D_00281DBC[0]) / 2;
    offY = (0x1000 - D_00281DC0[0]) / 2;
    box[0] = offX * 16 + (s32)(16.0f * ((f32)spr->x * scale));
    box[1] = (offY + spr->y) * 16;
    box[2] = box[0] + (s32)(16.0f * ((f32)spr->w * scale));
    box[3] = box[1] + spr->h * 16;
    box[4] = spr->u * 16;
    box[5] = spr->v * 16;
    box[7] = box[5] + spr->th * 16;
    box[6] = box[4] + (spr->tw - 1) * 16;
    box[8] = spr->color;
    box[9] = spr->depth;
    if (spr->flipU != 0) {
        s32 t = box[4];
        box[4] = box[6];
        box[6] = t;
    }
    uv = spr->uvSlots;
    if (uv != NULL) {
        uv += bg->uvSlot;
    }
    end = append_item_message_sprite_geometry_and_optional_uv_pointer_candidate(end, box, uv);
    patch_guest_dma_and_direct_qword_count_header((u32 *)tag, (u32)((u8 *)end - (u8 *)body) >> 4);
    bg->cursor = end;
    bg->frame++;
}
#endif
