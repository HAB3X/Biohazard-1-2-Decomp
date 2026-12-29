// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > init_files_background_f2.c */
/* What is behind File 2's file screen. */

#include "common.h"
#include "init_files_background_f2.h"

/* Sets up the moving background of the file screen in the memory at `img`: its colours, the lists that load its
   pictures, and 32 sparks that drift. Returns where the free memory starts.
   File 2 only. */
u8 *init_files_background(s32 unused, u8 *img, s32 count, s32 tbp, s32 size) {
    s32 k;
    s32 vtbp;
    u8 *vsrc;
    u8 *alpha;
    u8 *p;
    u8 *q;
    u32 *c;
    FilesBackground *bg = gFilesBackground;
    FileBgPart *e;
    s32 i;
    u32 x;
    s32 bw;
    s32 ofs;
    s32 w;
    u32 *src;
    s32 h;
    s32 at;

    if (bg == NULL) {
        return img;
    }
    bg->nclut = 16;
    bg->count = count;
    bg->src = D_0076A6E4[0];
    bg->clut = (u32 *)img;
    c = bg->clut;
    memset(c, 0, 4);
    src = D_00740490;
    for (k = 0; k <= 2; k++) {
        for (i = 0; i < 16; i++) {
            *c++ = *src++;
        }
    }
    for (; k <= 12; k++) {
        *c++ = src[0];
        for (i = 1; i < 16; i++) {
            *c++ = src[1];
        }
        src += 2;
    }
    alpha = D_007405A0;
    for (; k <= 13; k++) {
        for (i = 0; i < 16; i++) {
            *c++ = (*alpha++ << 24) | 0xFFFFFF;
        }
    }
    for (; k <= 15; k++) {
        for (i = 0; i < 16; i++) {
            *c++ = *alpha++ << 24;
        }
    }
    bg->tbp = tbp;
    bg->tbp2 = tbp + 0x140;
    p = (u8 *)c;
    for (i = 0; i < 2; i++) {
        q = p;
        bg->pkt[i] = p;
        p += 0x8000;
        q = append_palette_uploads(bg, q);
        vtbp = bg->tbp;
        vsrc = bg->src;
        e = D_006FF7C0;
        while (*(u32 *)&e->w != 0) {
            w = e->w;
            ofs = e->ofs;
            h = e->h;
            at = e->tbp;
            e++;
            if ((bw = w / 64) == 0) {
                bw = 1;
            }
            q = (u8 *)append_gs_image_upload_dma_packet((u32 *)q, vsrc + ofs, vtbp + at, bw, 0x14, 0, 0, w, h);
        }
        bg->pktEnd[i] = q;
    }
    set_files_background_draw_list();
    bg->uvSlot = 0;
    bg->cursor = bg->pktEnd[0];
    bg->used = (p - bg->src + 0x612) & ~0x3F;
    bg->unk68[0] = 0x7F0;
    bg->unk68[1] = 0x3F0;
    bg->unk68[2] = 0x9D0;
    bg->unk68[3] = 0x5A0;
    bg->scrollU = 0x1F0;
    bg->unk7C = -0x40;
    for (i = 0; i < 32; i++) {
        bg->ang[i] = (u16)((random_number(1) & 0xFFFF) % 16 << 12);
        bg->unk42C[i] = 0;
        bg->unk4AC[i] = 0;
        bg->step[i].x = 0;
        bg->step[i].y = 0;
        bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
        bg->vel[i].x = 0.5f * flSin(D_0024928C * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        bg->vel[i].y = 0.5f * flCos(D_0024928C * (f32)(random_number(1) & 0xFFFF) / 65536.0f);
        x = (s32)(16.0f * flSin(D_0024928C * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) + 4;
        bg->ofs[i][0] = x;
        x = (s32)(16.0f * flCos(D_0024928C * (f32)(random_number(1) & 0xFFFF) / 65536.0f)) - 8;
        bg->ofs[i][1] = x;
        x = 0x21E;
        bg->pos[i].x = (f32)x + bg->ofs[i][0];
        bg->pos[i].y = 368.0f + bg->ofs[i][1];
    }
    return (u8 *)(((u32)p + 0x3F) & ~0x3F);
}
