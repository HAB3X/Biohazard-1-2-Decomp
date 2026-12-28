// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > files_background_f1.c */
/* File 1's menu background: how a sprite of it is put in the drawing packet, the strip of tabs, the panels of the item
   page, and the virus picture with its drifting sparks. File 2's copy is files_background_f2.c. */

#include "files_background_f1.h"

/* Sets the alpha blend for the item message: mode selects the clamp/test setup, blend (0 to 5) the ALPHA register
   value.
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_blend_state(u64 *p, u32 blend, s32 mode) {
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
   palette at cbp, optionally preceded by a texture flush; the log2 sizes are worked out from w and h.
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_texture_setup(u64 *p, s32 tbp, s32 cbp, s32 w, s32 h, s32 flush, s32 filter) {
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
    p[0] = ((u64)cbp << 37) |
           (((u64)(th + 1) << 30) | (((u64)tw << 26) | (((u64)tbp | ((u64)tbw << 14)) | 0x1400000)) | ((u64)4 << 32)) |
           ((u64)0x20000000 << 32);
    p[1] = 6;
    p[2] = ((u64)filter << 5) | ((u64)filter << 6);
    p[3] = 0x14;
    return p + 4;
}

/* Writes the drawing packet of an item message sprite from its geometry and returns the end of the packet.
   Games: File 1 only.
   Versions: Japanese. */
static u64 *append_sprite_geometry(u64 *p, s32 *s, void **uv) {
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

/* write_dma_tag: write DMA copy tag.
   Fills in a DMA header for n quadwords: a cnt tag and a DIRECT command.
   Games: File 1 only.
   Versions: Japanese. */
static void write_dma_tag(u32 *p, u32 n) {
    p[0] = n | 0x10000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = n | 0x51000000;
}

/* Appends one sprite of the files background to its draw packet: the alpha mode, the texture setup and the textured
   quad, scaled to the screen width.
   Games: File 1 only.
   Versions: Japanese. */
static void append_background_sprite(FileBgSprite *spr) {
    FilesBackground *bg;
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

    bg = gFilesBackground;
    p = (u64 *)bg->unk34;
    part = &D_006FF7C0[spr->part];
    prev = &bg->prev;
    tbp = bg->tbp + part->tbp;
    w = part->w;
    h = part->h;
    cbp = bg->tbp2 + spr->clut;
    if (bg->spriteCount == 0) {
        prev->blend = spr->blend;
        prev->mode = 0;
        body = (tag = append_sprite_blend_state(p, spr->blend, 0)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 0);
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
        body = (tag = append_sprite_blend_state(p, spr->blend, mode)) + 2;
        end = append_sprite_texture_setup(body, tbp, cbp, w, h, spr->flush, 1);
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
    box[6] = box[4] + (spr->tw - 1) * 16;
    box[7] = box[5] + spr->th * 16;
    box[8] = spr->depth;
    box[9] = spr->color;
    if (spr->flipU != 0) {
        s32 t = box[4];
        box[4] = box[6];
        box[6] = t;
    }
    uv = spr->uvSlots;
    if (uv != NULL) {
        uv += bg->uvSlot;
    }
    end = append_sprite_geometry(end, box, uv);
    write_dma_tag((u32 *)tag, (u32)((u8 *)end - (u8 *)body) >> 4);
    bg->unk34 = (u8 *)end;
    bg->spriteCount++;
}

/* Writes the scrolling texture coordinates of the item message background.
   Games: File 1 only.
   Versions: Japanese. */
static void write_background_scroll_uv(FilesBackground *t, s64 *out) {
    s32 u;
    s32 u2;
    s32 a;
    s32 b;

    u = t->scrollU;
    a = 0;
    b = 0x200;
    u2 = u + 0x200;
    if (D_00281DB4[0] == 0) {
        a >>= 1;
        b >>= 1;
    }
    out[0] = (s64)u | ((s64)a << 16);
    out[2] = (s64)u2 | ((s64)b << 16);
}

/* Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the
   background's scrolling picture.
   Games: File 1 only.
   Versions: Japanese. */
void draw_screen_tab_strip(void) {
    FileBgSprite spr;
    s32 i;
    FilesBackground *bg = gFilesBackground;

    spr = *(FileBgSprite *)D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        append_background_sprite(&spr);
    }
    spr = *(FileBgSprite *)D_006FFAC8;
    spr.uvSlots = (void **)bg->tabUv;
    spr.x = D_0023B208[D_00723F9E[0]] + 7;
    spr.y = 0x1C;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);
}

/* Queues the inventory screen's background sprites: the ECG scrolling strip tinted for the local player's health
   level, the four player pocket backdrops, the selected slot cursor, any open action menu strip, and the frame.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_DrawItemPagePanels(s32 onlySpark) {
    FileBgSprite spr;
    FileBgSprite *t = D_006FF8F0;
    s32 slot;
    s32 i;
    FilesBackground *bg;
    s32 level;
    s32 k;
    s16 *py;
    s16 *ph;
    s32 player;
    s16 cx;
    s16 cy;
    s16 *colx;
    u8 *list;
    void ***puv;
    s32 rx;
    s32 ry;

    bg = gFilesBackground;
    level = gMenuPlayerHealth[gGamePlayerNo[0]];
    if (level > 3) {
        return;
    }
    bg->unk7C += 24;
    if (bg->unk7C >= 640) {
        bg->unk7C = -48;
    }
    for (i = 0; i < 7; i++, t++) {
        spr = *t;
        if (i == 1) {
            spr.v = (s16)level << 6;
        }
        if (i == 2) {
            u32 *clut = bg->clut;
            clut += 0xF1;
            for (k = 1; k < 16; k++, clut++) {
                *clut = (*clut & 0xFF000000) | (D_006FF850[level] & 0x00FFFFFF);
            }
            spr.x = bg->unk7C;
        }
        if (i >= 4) {
            spr.color = D_006FF840[level];
        }
        append_background_sprite(&spr);
    }

    slot = 0;
    spr = D_006FF9F0[0];
    py = &spr.y;
    spr.x += D_006FEBB0[0][0];
    *py += D_006FEBB0[0][1];
    if (gItemSelecting[0] == 1) {
        spr.color = 0x19003000;
    } else {
        spr.color = 0x19300000;
    }
    append_background_sprite(&spr);
    slot++;
    ph = &spr.h;

    while (slot < 4) {
        player = gUiScreen->players[slot];
        if (player != 0xFF) {
            spr = D_006FF9F0[0];
            spr.x += D_006FEBB0[slot][0];
            *py += D_006FEBB0[slot][1];
            if (gUiScreen->itemCursor[player] == 8) {
                if (gItemSelection[player + 0x55] == 1) {
                    *ph <<= 1;
                }
            }
            spr.color = 0x19300000;
            append_background_sprite(&spr);
            if (player != gGamePlayerNo[0] && gItemSelection[player + 0x55] == 0 && gPlayers[player].character == 6) {
                *py += 0x62;
                spr.color = 0x19003000;
                append_background_sprite(&spr);
            }
        }
        slot++;
    }

    if (gItemSelecting[0] == 0) {
        append_background_sprite(&D_006FF9F0[1]);
    }

    for (slot = 0; slot < 4; slot++) {
        if (gUiScreen->players[slot] == gUiScreen->sel) {
            break;
        }
    }
    colx = &D_006FF150[slot][0];
    if (gItemPagePart[0] == 1 && gItemMessageShown[0] == 0) {
        goto special_slot;
    }
    if (gItemMessageShown[0] != 0) {
        goto check_b92;
    }
    if (gBoxPickEnded[0] != 0) {
        if (gUiScreen->sel == gGamePlayerNo[0] && gItemRequestRow[0] == 4) {
            goto special_slot;
        }
        if ((s32)gItemRequestRow[0] % 2 != 0) {
            colx++;
        }
        cy = D_0023B210[gItemRequestRow[0] / 2];
        cx = *colx;
        goto draw_cur;
    }
    if (gItemMessageShown[0] == 0) {
        goto skip_cursor;
    }
check_b92:
    if (gBoxTargetRow[0] != 4) {
        if ((s32)gBoxTargetRow[0] % 2 != 0) {
            colx++;
        }
        cy = D_0023B210[gBoxTargetRow[0] / 2];
        cx = *colx;
    } else {
special_slot:
        cx = D_0023B218;
        cy = D_0023B21A;
    }
draw_cur:
    spr = D_006FF9F0[2];
    spr.uvSlots = (void **)bg->tabUv;
    spr.x = cx;
    *py = cy;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);

skip_cursor:
    if (gItemPopupOpen[0] != 0) {
        list = gItemActionLists[gItemPopupKind[0]];
        if (list != NULL) {
            spr = D_006FF9F0[3];
            for (k = 0, puv = &spr.uvSlots; *list != 0xFF; list++, k++) {
                ry = D_006FED50[k][1] + 3;
                rx = D_006FED50[k][0] + 7;
                spr.x = rx;
                *py = ry;
                append_background_sprite(&spr);
                if (gItemChoice[0] == k) {
                    spr = *(FileBgSprite *)D_006FFA80;
                    *puv = (void **)bg->tabUv;
                    spr.x = rx;
                    *py = ry;
                    append_background_sprite(&spr);
                    write_background_scroll_uv(bg, bg->tabUv[bg->uvSlot]);
                    spr = D_006FF9F0[3];
                }
            }
        }
    }

    append_background_sprite(&D_006FFAEC);
    append_background_sprite(&D_006FFB10);
}

/* Keeps spark i of the files background inside its box, x 522 to 580 and y 334 to 392: a spark that reaches an edge is
   put back on it and turns round on that axis.
   Games: File 1 only.
   Versions: Japanese. */
static void bounce_spark_in_box(s32 i) {
    FilesBackground *bg = gFilesBackground;

    if (bg->pos[i].x <= 522.0f) {
        bg->pos[i].x = 522.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (bg->pos[i].y <= 334.0f) {
        bg->pos[i].y = 334.0f;
        bg->vel[i].y *= -1.0f;
    }
    if (!(bg->pos[i].x < 580.0f)) {
        bg->pos[i].x = 580.0f;
        bg->vel[i].x *= -1.0f;
    }
    if (!(bg->pos[i].y < 392.0f)) {
        bg->pos[i].y = 392.0f;
        bg->vel[i].y *= -1.0f;
    }
}

/* Steps the 32 sparks of the files background unless the local player is busy in D_00477974: turns and rescales each
   spark's step every 16 frames, picks a new drift direction every 64 frames, and bounces each spark inside its box.
   Games: File 1 only.
   Versions: Japanese. */
static void Menu_MoveVirusSparks(void) {
    s32 i;
    FilesBackground *bg = gFilesBackground;
    f32 s;

    if (bg == NULL) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].unk12 != 0 || D_00477974[gGamePlayerNo[0]].unk14 != 0 ||
        D_00477974[gGamePlayerNo[0]].unk16 != 0) {
        return;
    }
    for (i = 0; i < 32; i++) {
        bg->unk42C[i] = (bg->unk42C[i] + 1) & 0x3F;
        bg->unk4AC[i] = (bg->unk4AC[i] + 1) & 0xF;
        if (bg->unk4AC[i] == 0) {
            if ((u8)bg->unk56C[i] != 0) {
                bg->ang[i] = (bg->ang[i] + 0x1000) & 0xFFFF;
            } else {
                bg->ang[i] = (bg->ang[i] - 0x1000) & 0xFFFF;
            }
            s = flSin(D_00239D30 * (f32)(bg->ang[i] & 0xFFFF) / 65536.0f);
            bg->step[i].x = s * bg->vel[i].x;
            bg->step[i].y = s * bg->vel[i].y;
        }
        if (bg->unk42C[i] == 0) {
            bg->unk56C[i] = (random_number(1) & 0xFFFF) % 2;
            bg->vel[i].x = 0.5f * flSin(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
            bg->vel[i].y = 0.5f * flCos(D_00239D30 * (random_number(1) & 0xFFFF) / 65536.0f);
        }
        bg->pos[i].x += bg->step[i].x;
        bg->pos[i].y += bg->step[i].y;
        bounce_spark_in_box(i);
    }
}

/* Queues the files screen's four background sprites (D_006FFB70) after Menu_MoveVirusSparks, unless
   D_0048C00E is clear or this player's flag 0x1000 is set: the second with the picture for the virus level
   (D_006FFC10), the third once at each of the first tintSteps sparks, the others as they are.
   Games: File 1 only.
   Versions: Japanese. */
void Menu_DrawVirusPicture(void) {
    FileBgSprite spr;
    FileBgSprite *t;
    s32 i;
    s32 j;
    FilesBackground *bg = gFilesBackground;

    if (D_0048C00E[0] == 0) {
        return;
    }
    if (D_00477974[gGamePlayerNo[0]].flags & 0x1000) {
        return;
    }
    Menu_MoveVirusSparks();
    for (i = 0, t = D_006FFB70; i < 4; i++, t++) {
        switch (i) {
        case 1:
            spr = *t;
            spr.color = D_006FFC10[bg->virusLevel];
            append_background_sprite(&spr);
            break;
        case 2:
            spr = *t;
            for (j = 0; j < bg->tintSteps; j++) {
                spr.x = bg->pos[j].x;
                spr.y = bg->pos[j].y;
                append_background_sprite(&spr);
            }
            break;
        default:
            append_background_sprite(t);
            break;
        }
    }
}
