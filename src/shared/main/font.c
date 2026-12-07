/* Text: a font file (DATA\ROM\FONT\*), glyphs uploaded to GS memory as they're used, one sprite per
   character. Strings are Shift-JIS with two tags: <c n> picks a colour, <p n> centres the line. */
#ifdef VERSION_F2   /* File 2's name */
#define draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate func_001B7130
#endif
#include "mh2/ee_stdarg.h"
#include "system.h"
#include "sce.h"
#include "drawlist.h"
#include "options.h"
#include "game.h"

void deactivate_all_queued_messages_matching_text_candidate(u8 *t);

s32 strlen(const char *s);
void func_001B4390();

u32 *append_gs_host_to_local_image_upload_dma_reference_packet_candidate(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

typedef struct {
    s32 encoding;
    s32 glyphSize;
    s32 packed;
    s32 unk14;
    s32 uploadBytes;
    u8 *clutData;       /* 0x14: 2 bytes per entry */
    s32 cluts;
    s32 glyphs;
    s32 glyphBytes;
    s32 fontSize;       /* 0x24 */
    s32 pad[3];
} FontInfo;             /* 0x34 */

extern FontInfo D_00216A80[];
extern u32 D_00239F78[2];       /* DMA addresses of the two packet buffers */
extern u8 D_002C0FC0[0x24170];
extern u8 D_0029CE40[0x24170];
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern char *D_00216C20[]; /* font file names */
extern s32 D_0023BB30;
extern void (*D_0029B0D0[8])(void);

/* Debug text lines */
typedef struct {
    s16 used; /* 0x00 */
    s16 x;
    s16 y;
    s16 timer; /* 0x06: frames left */
    u8 size; /* 0x08 */
    s8 fade; /* 0x09: 1 fading in, 2 fading out at the end */
    u8 color; /* 0x0A: alpha */
    u8 prio; /* 0x0B */
    u8 text[0x80]; /* 0x0C */
} TextLine; /* 0x8C */

typedef struct {
    u8 unk0[0x10];
    TextLine line[32]; /* 0x10 */
} TextLines;

extern TextLines D_002F7440;
void draw_admitted_queued_messages_after_priority_suppression_candidate(void);
s32 func_001A8AD0(s32 id, s32 slot);
s32 func_006AC490(void); /* GAME.BIN */
void draw_text_runs_with_inline_palette_and_centering_tags_candidate(s32 x, s32 y, s32 size, u8 *text, u8 color);
extern u8 D_48C024[]; /* (SUBMAIN.BIN) */
void clear_resident_text_queue_work_only_candidate(void);
void func_006AE930(void); /* GAME.BIN */
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) < 0xA0) || ((c) >= 0xE0 && (c) < 0x100))
extern char D_00231CB8[]; /* "<p >" */
extern char D_00231CC0[]; /* "<c >" */
/* utf82unicode: the library copy at lib/sf3/.../knjsub_scan.c (flfntGetUTF8 in Auto Modellista): the character at
   *str, moving str on; -1 for a bad sequence. */
s32 utf82unicode(const u8 **str);
extern u32 D_00216980[]; /* colours for <c n> */
extern u32 D_0021699C[]; /* default colour */
void func_001B43C0(u8 *s);
s32 ascii2sjis_sce(u32 c);
u32 sjis2jis_nec(u32 sj);
s32 Font_SjisToJis(u32 sjis);
s32 return_disabled_resident_feature_query_zero_candidate(s32 id);
s32 vsprintf(char *buf, const char *fmt, va_list ap);
void draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(char *s);
s32 func_001B4030(s32 a, s32 b, s32 c, s32 d);
extern u16 D_003065E4[];
extern u8 D_003065BA[];

/* Sets the font up over the VRAM block D_003065E4 holds, 0 when there is none. */
s32 func_001B4290(s32 a, s32 b) {
    if (D_003065E4[0] == 0) {
        D_003065BA[0] = 0;
        return 0;
    }
    return func_001B4030(a, b, 0x80, D_003065E4[0]);
}

/* Text attributes of the list text currently goes to */
void set_active_font_line_and_glyph_advance_size_candidate(s32 size) {
    D_00239F80->size = size;
    D_00239F80->height = size;
}

void set_active_font_cursor_xy_candidate(s32 x, s32 y) {
    D_00239F80->x = x;
    D_00239F80->y = y;
}

void set_active_font_draw_order_word78_candidate(s32 z) {
    D_00239F80->z = z;
}

void set_active_font_shadow_suppression_word_candidate(s32 v) {
    D_00239F80->unkA4 = v;
}

void set_active_font_control_word_a0_candidate(s32 v) {
    D_00239F80->unkA0 = v;
}

void set_active_font_palette_index_word_candidate(s32 clut) {
    D_00239F80->clutIndex = clut;
}

void set_active_font_packed_rgba_candidate(u32 color) {
    D_00239F80->color = color;
}

#ifdef NON_MATCHING   /* not matching: register use or instruction order differ; same calls, offsets and constants */
/* GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp. */
u32 *append_gs_host_to_local_image_upload_dma_reference_packet_candidate(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    s32 nibbles;
    u32 n;
    u32 qwc;

    nibbles = 8;
    if ((psm & 7) == 1) {
        nibbles = 6;
    }
    if ((psm & 7) == 2) {
        nibbles = 4;
    }
    if ((psm & 7) == 3) {
        nibbles = 2;
    }
    if ((psm & 7) == 4) {
        nibbles = 1;
    }
    n = nibbles * (w * h);
    qwc = n >> 5;
    if (n & 0x1F) {
        qwc++;
    }
    p[0] = 0x10000007;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000007;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)psm << 56);
    ((u64 *)p)[7] = 0x50;   /* BITBLTBUF */
    ((u64 *)p)[8] = ((u64)(u32)dx << 32) | ((u64)(u32)dy << 48);
    ((u64 *)p)[9] = 0x51;   /* TRXPOS */
    ((u64 *)p)[10] = (u32)w | ((u64)(u32)h << 32);
    ((u64 *)p)[11] = 0x52;  /* TRXREG */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x53;  /* TRXDIR */
    ((u64 *)p)[14] = (s64)(s32)qwc | 0x8000 | ((u64)0x08000000 << 32);
    ((u64 *)p)[15] = 0;
    p[32] = qwc | 0x30000000;
    p[33] = src;
    p[34] = 0;
    p[35] = qwc | 0x51000000;
    return p + 36;
}
#endif

/* GS packet: TEXFLUSH and friends at the start of a list */
u32 *append_font_gs_mode_packet40bytes_candidate(u32 *p, s32 size) {
    s32 m = size - 1;

    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000003;
    ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = ((s64)m << 14) | 0xA | ((s64)m << 34);
    ((u64 *)p)[7] = 8;
    return p + 16;
}

/* The same as append_font_gs_mode_packet40bytes_candidate's packet, then the Z buffer register with writes masked. */
u32 *append_font_gs_mode_and_frame_state_packet50bytes_candidate(u32 *p, s32 size) {
    u32 zbp = flPs2State.zbp >> 5;
    u32 zpsm = flPs2State.zPsm;
    s64 m = size - 1;

    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000004;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = (m << 14) | 0xA | (m << 34);
    ((u64 *)p)[7] = 8;
    ((u64 *)p)[8] = (u64)zbp | ((u64)zpsm << 24) | ((u64)1 << 32);
    ((u64 *)p)[9] = 0x4E;
    return p + 20;
}

/* Upload the palettes */
u32 *append_font_palette_upload_references_for_declared_palette_count_candidate(DrawList *dl, u32 *p) {
    u32 i = 0;

    for (; i < (u32)dl->cluts; i++) {
        p = append_gs_host_to_local_image_upload_dma_reference_packet_candidate(p, (u32)((u8 *)dl->clut + (i << 6)), dl->cbp + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
/* Set up the main list for font `mode` loaded at `font`. */
void func_001B3B20(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    FontInfo *f;
    u32 next;
    u32 *c;
    u8 *src;
    u32 i;
    s32 j;
    s32 b;

    memset(&D_0029CD80, 0, sizeof(DrawList) - 8);
    memset(D_002C0FC0, 0, sizeof(D_002C0FC0));
    memset(D_0029CE40, 0, sizeof(D_0029CE40));
    D_0029CD80.mode = mode;
    D_0029CD80.unk9C = 0x24170;
    f = &D_00216A80[D_0029CD80.mode];
    D_0029CD80.encoding = f->encoding;
    D_0029CD80.glyphSize = f->glyphSize;
    D_0029CD80.packed = f->packed;
    D_0029CD80.unk14 = f->unk14;
    D_0029CD80.uploadBytes = f->uploadBytes;
    D_0029CD80.glyphs = f->glyphs;
    D_0029CD80.glyphBytes = f->glyphBytes;
    D_0029CD80.cluts = f->cluts;
    D_0029CD80.maxGlyphs = maxGlyphs;
    D_0029CD80.font = font;
    next = ((u32)font + f->fontSize + 0x3F) & ~0x3F;
    for (b = 0; b < 2; b++) {
        D_0029CD80.glyphBuf[b] = (u8 *)next;
        next = (next + D_0029CD80.uploadBytes * D_0029CD80.maxGlyphs + 0x3F) & ~0x3F;
    }
    D_0029CD80.clut = (u32 *)next;
    src = f->clutData;
    c = D_0029CD80.clut;
    for (i = 0; i < (u32)D_0029CD80.cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = src[0];
            ((u8 *)c)[2] = src[1];
            ((u8 *)c)[1] = src[1];
            ((u8 *)c)[0] = src[1];
            src += 2;
            c++;
        }
    }
    D_0029CD80.tbp = tbp;
    D_0029CD80.cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        D_0029CD80.head[b] = D_00239F78[b];
        D_0029CD80.buf[b] = append_font_palette_upload_references_for_declared_palette_count_candidate(&D_0029CD80, append_font_gs_mode_packet40bytes_candidate((u32 *)D_00239F78[b], D_0029CD80.glyphSize));
    }
    D_0029CD80.cur = 0;
    D_0029CD80.ptr = D_0029CD80.buf[0];
    D_0029CD80.unk5C = (next + (D_0029CD80.cluts << 6)) - (u32)D_0029CD80.font;
    D_0029CD80.size = D_0029CD80.glyphSize;
    D_0029CD80.x = 0;
    D_0029CD80.y = 0;
    D_0029CD80.z = -2;
    D_0029CD80.clutIndex = 0;
    D_0029CD80.color = 0x80808080;
    D_0029CD80.unk88 = 0;
    func_001B4390(0, D_0029CD80.glyphSize);
}
#endif

#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
/* Load font `mode` (top bit: already loaded) and start the text list. */
void func_001B39B0(u32 mode) {
    u8 *buf;
    u32 m;

    D_00306590.unk16 = 0;
    buf = D_00306590.fontBuf;
    m = mode & 0x7FFFFFFF;
    if (D_00306590.unk2B == 1 && m == D_0029CD80.mode) {
        goto ready;
    }
    if (mode & 0x80000000) {
        return;
    }
    if (gfx_decode_image_dispatch(D_00216C20[m], buf, 1, 0) > 0) {
        D_00306590.unk2B = 1;
    }
ready:
    func_001B3B20(m, buf, 0x200, D_00306590.fontTbp);
    D_00306590.unk16 = 1;
    set_active_font_control_word_a0_candidate(0);
}
#endif

/* Per-frame callbacks */
void register_unique_render_callback_up_to_eight(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < D_0023BB30; i++) {
        if (D_0029B0D0[i] == fn) {
            return;
        }
    }
    if (D_0023BB30 != 8) {
        D_0029B0D0[D_0023BB30] = fn;
        D_0023BB30++;
    }
}

/* Removes a per-frame callback. */
void unregister_first_render_callback_and_compact(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < D_0023BB30; i++) {
        if (D_0029B0D0[i] == fn) {
            D_0029B0D0[i] = NULL;
            break;
        }
    }
    if (i >= D_0023BB30) {
        return;
    }
    for (; i < D_0023BB30 - 1; i++) {
        D_0029B0D0[i] = D_0029B0D0[i + 1];
    }
    D_0029B0D0[i] = NULL;
    D_0023BB30--;
}

/* 1 if a line of size at y doesn't cross one above prio and a line is free. */
static s32 admit_text_priority_y_span_only_if_unblocked_and_slot_available_candidate(s32 prio, s32 x, s32 y, s32 size) {
    TextLines *t = &D_002F7440;
    TextLine *l;
    s32 i;
    s32 bottom = y + size;

    for (l = D_002F7440.line, i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->prio < prio && l->y < bottom && y < l->y + l->size) {
            return 0;
        }
    }
    for (l = t->line, i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            return 1;
        }
    }
    return 0;
}

/* 0 if text is shown at y already. */
s32 reject_duplicate_active_message_at_same_y_and_text_candidate(s32 x, s32 y, u8 *text) {
    TextLine *l = D_002F7440.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->y == y && strcmp((char *)l->text, (char *)text) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way;
   its alpha, or NULL. */
u8 *create_queued_text_record_and_return_alpha_cell_candidate(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text, s32 fade) {
    TextLines *t = &D_002F7440;
    TextLine *l;
    s32 i;

    if (admit_text_priority_y_span_only_if_unblocked_and_slot_available_candidate(prio, x, y, size) == 0) {
        return NULL;
    }
    if (reject_duplicate_active_message_at_same_y_and_text_candidate(x, y, text) == 0) {
        return NULL;
    }
    for (i = 0, l = t->line; i < 32; i++, l++) {
        if (l->used == 0) {
            break;
        }
    }
    if (i == 32) {
        return NULL;
    }
    l->used = 1;
    l->prio = prio;
    l->x = x & 0xFFFE;
    l->y = y & 0xFFFE;
    strcpy((char *)l->text, (char *)text);
    l->timer = timer;
    l->size = size;
    if (fade == 0) {
        l->color = 0x80;
    } else {
        l->color = 0;
    }
    l->fade = (s16)fade;
    return &l->color;
}

/* Shows text (no fade), unless it is busy (func_001A8AD0) online and func_006AC490 says the game shows it (prio < 6). */
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text) {
    if (func_001A8AD0(2, 0) && D_00306590.unk0 != 0 && prio < 6 && func_006AC490()) {
        return;
    }
    create_queued_text_record_and_return_alpha_cell_candidate(prio, x, y, timer, size, text, 0);
}

/* Shows text at x, y for timer frames (prio 1, no fade) at alpha. */
void create_priority_one_text_message_and_override_initial_alpha_candidate(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha) {
    u8 *a = create_queued_text_record_and_return_alpha_cell_candidate(1, x, y, timer, size, text, 0);

    if (a != NULL) {
        *a = alpha;
    }
}



/* Drops the text of every line in use that is timed and has a priority. */
void remove_nonzero_lifetime_nonzero_priority_messages_by_shared_text_key_candidate(void) {
    TextLine *l = D_002F7440.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->timer != 0 && l->prio != 0) {
            deactivate_all_queued_messages_matching_text_candidate(l->text);
        }
    }
}

/* Takes away the lines showing text t. */
void deactivate_all_queued_messages_matching_text_candidate(u8 *t) {
    TextLine *l = D_002F7440.line;
    s32 i = 0;

    do {
        if (l->used != 0 && strcmp((char *)l->text, (char *)t) == 0) {
            l->used = 0;
        }
        i++;
        l++;
    } while (i < 32);
}

/* Clears every line. */
void clear_resident_text_queue_work_only_candidate(void) {
    memset(&D_002F7440, 0, sizeof(TextLines));
}

void clear_ui_render_state_and_register_callback_candidate(void) {
    memset(&D_002F7440, 0, sizeof(TextLines));
    register_unique_render_callback_up_to_eight(draw_admitted_queued_messages_after_priority_suppression_candidate);
}

/* (empty: debug output, gone from the release) */
void func_001B2C70(void) {
}

void func_001B2C80(void) {
}

void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void) {
    func_001B39B0(6);
    clear_ui_render_state_and_register_callback_candidate();
}

/* The text is cleared and its drawing taken off the frame's jobs. */
void clear_text_queue_and_unregister_message_draw_callback_candidate(void) {
    clear_resident_text_queue_work_only_candidate();
    unregister_first_render_callback_and_compact(draw_admitted_queued_messages_after_priority_suppression_candidate);
    if (D_00306590.unk2A == 1) {
        return;
    }
}

/* Hide lines covered by a higher-priority line */
/* match: b is set between y and end, and prio declared before them: the original's registers. */
void suppress_lower_priority_text_records_on_vertical_overlap_candidate(void) {
    TextLines *t = &D_002F7440;
    TextLine *a = D_002F7440.line;
    TextLine *b;
    s32 i;
    s32 j;
    s32 prio;
    s32 y;
    s32 end;

    for (i = 0; i < 32; i++, a++) {
        if (a->used == 0) {
            continue;
        }
        y = a->y;
        b = t->line;
        end = y + a->size;
        prio = a->prio;
        for (j = 0; j < 32; j++, b++) {
            if (b->used != 0 && b->prio < prio && b->y < end && y < b->y + b->size) {
                a->used = 0;
                break;
            }
        }
    }
}

void draw_admitted_queued_messages_after_priority_suppression_candidate(void) {
    TextLine *l;
    s32 i;

    if (D_00306590.unk16 != 0 && D_48C024[0] == 0) {
        suppress_lower_priority_text_records_on_vertical_overlap_candidate();
        l = D_002F7440.line;
        set_active_font_draw_order_word78_candidate(-2);
        i = 0;
        do {
            if (l->used != 0) {
                draw_text_runs_with_inline_palette_and_centering_tags_candidate(l->x, l->y, l->size, l->text, l->color);
            }
            i++;
            l++;
        } while (i < 32);
    }
}

/* Once a frame: the lines' timers and fades. */
void advance_queued_text_lifetimes_fades_and_gameplay_ui_gate_candidate(void) {
    TextLine *l;
    s32 i;
    s32 busy;
    s32 a;

    if (D_0048BF60.unkC4 != 0) {
        return;
    }
    if (D_00306590.unk0 != 0) {
        D_0048BF60.unkBC = 1;
    }
    if (D_00306590.unk2B == 0) {
        clear_resident_text_queue_work_only_candidate();
        unregister_first_render_callback_and_compact(draw_admitted_queued_messages_after_priority_suppression_candidate);
        return;
    }
    busy = func_001A8AD0(2, 0);
    l = D_002F7440.line;
    for (i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            continue;
        }
        l->timer--;
        if (l->timer == 0) {
            l->used = 0;
            continue;
        }
        if (busy != 0 && D_00306590.unk0 != 0 && l->prio == 0) {
            func_006AE930();
            D_0048BF60.unkBC = 0;
        }
        switch (l->fade) {
        case 0:
            break;
        case 1:
            if (l->color < 100) {
                l->color += 5;
            } else {
                l->color += 3;
            }
            if (l->color >= 0x80) {
                l->color = 0x80;
                l->fade = 2;
            }
            break;
        case 2:
            if (l->timer < 0x1F && l->color != 0) {
                a = l->color - 4;
                if (a < 0) {
                    a = 0;
                }
                l->color = a;
            }
            break;
        }
    }
}

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
/* Width of a line in half-width units (tags don't count) */
s32 measure_first_text_line_half_width_units_ignoring_p_and_c_tags_candidate(u8 *s) {
    u8 tag[8];
    s32 n = 0;
    s32 i;
    u8 c;

    while ((c = *s++) != 0) {
        if (c == '\n') {
            break;
        }
        if (SJIS_LEAD(c)) {
            n++;
            if (*s++ == 0) {
                break;
            }
            n++;
            continue;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4 && s[i - 1] != 0; i++) {
                if (SJIS_LEAD(c)) {
                    break;
                }
                tag[i] = s[i - 1];
            }
            tag[i] = 0;
            if (tag[2] != 0) {
                tag[2] = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                s += 3;
                continue;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                s += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}
#endif

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
/* Draw a string at (x, y); \\n starts a new line at x. */
void draw_text_runs_with_inline_palette_and_centering_tags_candidate(s32 x, s32 y, s32 size, u8 *text, u8 alpha) {
    u8 tag[8];
    u8 buf[0x200];
    u8 *o;
    u32 a;
    s32 colorIndex;
    s32 centre;
    s32 half;
    s32 done;
    s32 cx;
    s32 w;
    s32 i;
    u8 c;
    u8 c2;
    u8 arg;

    if (text == NULL) {
        return;
    }
    set_active_font_line_and_glyph_advance_size_candidate(size);
    set_active_font_palette_index_word_candidate(0);
    colorIndex = 7;
    cx = x;
    buf[0] = 0;
    o = buf;
    centre = 0;
    set_active_font_line_and_glyph_advance_size_candidate(size);
    set_active_font_palette_index_word_candidate(0);
    a = (alpha & 0xFF) << 24;
    set_active_font_packed_rgba_candidate(a | (D_0021699C[0] & 0xFFFFFF));
    set_active_font_cursor_xy_candidate(x, y);
    done = 0;
    half = size / 2;
    for (;;) {
        if (done == 0 && centre != 0) {
            w = measure_first_text_line_half_width_units_ignoring_p_and_c_tags_candidate(text);
            if (w != 0) {
                cx = (640 - w * half) / 2;
                set_active_font_cursor_xy_candidate(cx, y);
                done = 1;
            }
        }
        c = *text++;
        if (c == 0 || c == '\r') {
            break;
        }
        if (c == '\n') {
            cx = x;
            y += size;
            done = 0;
            goto flush;
        }
        if (SJIS_LEAD(c)) {
            *o++ = c;
            c2 = *text++;
            if (c2 == 0) {
                break;
            }
            *o++ = c2;
            cx += size >> 0;
            continue;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4 && text[i - 1] != 0; i++) {
                arg = text[i - 1];
                if (SJIS_LEAD(c)) {
                    break;
                }
                tag[i] = arg;
            }
            tag[i] = 0;
            if (tag[2] != 0) {
                arg = tag[2];
                tag[2] = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                text += 3;
                centre = arg - '0';
                goto flush;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                text += 3;
                colorIndex = arg - '0';
                goto flush;
            }
        }
        *o++ = c;
        cx += size >> 1;
        continue;
    flush:
        *o = 0;
        if (strlen((char *)buf) != 0) {
            func_001B43C0(buf);
            buf[0] = 0;
            o = buf;
        }
        set_active_font_packed_rgba_candidate(a | (D_00216980[colorIndex] & 0xFFFFFF));
        set_active_font_cursor_xy_candidate(cx, y);
    }
    *o = 0;
    if (strlen((char *)buf) != 0) {
        func_001B43C0(buf);
    }
}
#endif

/* Half-width (ASCII, katakana) to the full-width Shift-JIS character (matched in the sf3 library, knjsub.c) */
s32 remap_single_byte_into_alternate_font_extended_pair_candidate(s32 c) {
    c &= 0xFF;
    if (c < 0x60) {
        return c + 0x7FFF + 0x520;
    }
    if (c < 0x80) {
        return c + 0x7FFF + 0x521;
    }
    if (c == 0xA5) {
        return 0x85A3;
    }
    return c + 0x7FFF + 0x4FF;
}

s32 dispatch_single_byte_font_code_remap_by_format_candidate(u32 c, s32 encoding) {
    if (encoding == 0) {
        return ascii2sjis_sce(c);
    }
    return remap_single_byte_into_alternate_font_extended_pair_candidate(c);
}

/* Glyph number of a character's JIS code: its cell within the row */
static inline s32 JisCell(u32 v) {
    return (v & 0xFF) - 0x21;
}

/* The character's glyph number in the font: row * 94 + cell of its JIS code. */
u32 map_font_character_pair_to_94_column_glyph_index_candidate(u32 c, s32 encoding) {
    u32 r;

    if (encoding == 0) {
        c = Font_SjisToJis(c);
        r = ((c >> 8) - 0x21) * 94 + JisCell(c);
    } else {
        c = sjis2jis_nec(c);
        r = (c & 0xFF) - 0x21 + (((c >> 8) & 0xFF) - 0x21) * 94;
    }
    return r;
}

/* The glyph's pixels, expanded into this frame's upload buffer when the font is packed */
u8 *func_001B4960(DrawList *dl, s32 glyph) {
    u8 *src = dl->font + glyph * dl->glyphBytes;
    u8 *dst;
    s32 i;
    s32 n;
    u8 *start;
    u8 b;

    if (dl->packed == 0 && dl->unk14 == 1) {
        return src;
    }
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    if (dl->packed == 0) {
        memcpy(dst, src, dl->glyphBytes);
        return dst;
    }
    start = dst;
    n = (u32)(dl->glyphSize * ((dl->glyphSize + 3) & ~3)) >> 2;
    for (i = 0; i < n; i++) {
        b = *src++;
        *(u16 *)dst = ((b & 0xC0) >> 6) | (b & 0x30) | ((b & 0xC) << 6) | ((b & 3) << 12);
        dst += 2;
    }
    return start;
}

#ifdef NON_MATCHING   /* register use and the order of the set-up differ */
/* Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when unk84 is set; returns the end. */
u8 *func_001B4A60(DrawList *dl, u32 g, u8 *dst) {
    u8 pix[20][20];
    u8 rot[20][20];
    s32 n;
    u8 *src;
    u16 *out;
    s32 i;
    s32 x;
    u8 c;

    out = (u16 *)dst;
    src = D_0029CD80.font + g * D_0029CD80.glyphBytes;
    n = (u32)(D_0029CD80.glyphSize * ((D_0029CD80.glyphSize + 3) & ~3)) >> 2;
    if (dl->unk84 == 0) {
        for (i = 0; i < n; i++) {
            c = *src++;
            *out++ = ((c & 0xC0) >> 6) | (c & 0x30) | ((c & 0xC) << 6) | ((c & 3) << 12);
        }
    } else {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                c = *src++;
                pix[i][x] = (c & 0xC0) >> 6;
                pix[i][x + 1] = (c & 0x30) >> 4;
                pix[i][x + 2] = (c & 0xC) >> 2;
                pix[i][x + 3] = c & 3;
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 19; x >= 0; x--) {
                rot[x][19 - i] = pix[i][x];
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                *out++ = rot[i][x] | (rot[i][x + 1] << 4) | (rot[i][x + 2] << 8) | (rot[i][x + 3] << 12);
            }
        }
    }
    return dst + D_0029CD80.uploadBytes;
}
#endif

#ifdef NON_MATCHING /* not matching, and not checked instruction by instruction: some offsets, constants or calls read
   differently from the original */
/* GS packet: upload the glyph and draw it as a sprite at the list's position */
u32 *append_font_texture_reference_and_textured_glyph_packet_candidate(DrawList *dl, u32 *p, u8 *glyph, s32 half) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 h;
    f32 sx;
    u32 adv;
    u32 w;
    u32 tw;

    p = append_gs_host_to_local_image_upload_dma_reference_packet_candidate(p, (u32)glyph, dl->tbp, 1, 20, 0, 0, dl->glyphSize, dl->glyphSize);
    ox = (0x1000 - flPs2State.width) / 2;
    oy = (0x1000 - flPs2State.dispHeight) / 2;
    adv = dl->size >> half;
    y = dl->y * 16;
    sx = flPs2State.width / 640.0f;
    h = dl->height * 16;
    w = (u32)(16.0f * (adv * sx));
    x = ox * 16 + (s32)(16.0f * (dl->x * sx));
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    y = oy * 16 + y;
    tw = dl->glyphSize * 16;
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F; /* TEXFLUSH */
    ((u64 *)p)[6] = (u32)dl->tbp | 0x55404000 | ((u64)5 << 32) | ((u64)(u32)(dl->cbp + dl->clutIndex) << 37) |
                    ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6; /* TEX0_1 */
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14; /* TEX1_1 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156; /* PRIM: sprite, textured, blended, UV */
    ((u64 *)p)[13] = dl->color;
    ((u64 *)p)[14] = 0x80008;
    ((u64 *)p)[15] = ((u64)(u32)dl->z << 32) | ((s64)x | ((s64)y << 16));
    ((u64 *)p)[16] = (u32)((tw >> half) + 8) | ((u64)(u32)(tw + 8) << 16);
    ((u64 *)p)[17] = ((u64)(u32)dl->z << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
    return p + 36;
}
#endif

#ifdef NON_MATCHING /* not matching: register use or instruction order differ; same calls, offsets and constants */
/* Add a string's characters to the list (with a black shadow unless turned off). */
void func_001B43C0(u8 *s) {
    s32 sy;
    u32 c;
    u32 g;
    s32 sz;
    u32 *p;
    s32 ch;
    s32 half;
    s32 x0;
    s32 sx;
    DrawList *dl = &D_0029CD80;
    u8 c2;
    u32 scol;
    u8 *glyph;

    if (D_00306590.unk16 == 0 && D_00306590.unk2A == 0) {
        return;
    }
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        c = *s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            ch = (c << 8) | c2;
        } else {
            ch = dispatch_single_byte_font_code_remap_by_format_candidate((u8)c, dl->encoding);
            half = 1;
        }
        g = map_font_character_pair_to_94_column_glyph_index_candidate(ch, dl->encoding);
        if (g < (u32)dl->glyphs) {
            glyph = func_001B4960(dl, g);
            if (dl->unkA4 == 0 && D_00306590.online != 3 && return_disabled_resident_feature_query_zero_candidate(0x50) == 0) {
                sx = dl->x;
                scol = dl->color;
                sy = dl->y;
                sz = dl->z;
                dl->color = scol & 0xFF000000;
                dl->x += 2;
                dl->y += 2;
                dl->z--;
                p = append_font_texture_reference_and_textured_glyph_packet_candidate(dl, p, glyph, half);
                dl->color = scol;
                dl->x = sx;
                dl->y = sy;
                dl->z = sz;
                if (++dl->count >= dl->maxGlyphs) {
                    goto next;
                }
            }
            p = append_font_texture_reference_and_textured_glyph_packet_candidate(dl, p, glyph, half);
            dl->count++;
        }
    next:
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}
#endif

extern u8 D_003065BB[];
u8 *func_001B4A60(DrawList *dl, u32 glyph, u8 *dst);

/* Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end. Dashes and
   brackets are turned a quarter (unk84). */
u8 *func_001B4600(char *s, u8 *p) {
    DrawList *dl = &D_0029CCD0;
    u32 c;
    u32 g;
    u8 c2;

    if (D_003065BB[0] == 0) {
        return p;
    }
    for (;;) {
        dl->unk84 = 0;
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            c = (c << 8) | c2;
            if (c == 0x815B || c == 0x815C || c == 0x8160 || c == 0x8175 || c == 0x8176) {
                dl->unk84 = 1;
            }
        } else {
            c = dispatch_single_byte_font_code_remap_by_format_candidate((u8)c, dl->encoding);
        }
        g = map_font_character_pair_to_94_column_glyph_index_candidate(c, dl->encoding);
        if (g < dl->glyphs) {
            p = func_001B4A60(dl, g, p);
        }
    }
    return p;
}

u32 *append_font_gs_mode_packet40bytes_candidate(u32 *p, s32 size);
u32 *append_font_palette_upload_references_for_declared_palette_count_candidate(DrawList *dl, u32 *p);
u32 *append_font_texture_reference_and_textured_glyph_packet_candidate(DrawList *dl, u32 *p, u8 *glyph, s32 half);
u32 *end_font_packet_segment_and_link_into_dma_chain_candidate(u32 *p, u32 n);
u8 *func_001B4960(DrawList *dl, s32 glyph);

/* Draws s at the main list's pen without a shadow, if its buffer has room. A newline goes back to the starting x;
   single-byte characters advance half a cell. */
void func_001B47A0(char *s) {
    u32 *p;
    s32 x0;
    s32 half;
    DrawList *dl;
    u32 *head;
    u32 c;
    u32 g;
    u8 c2;

    dl = &D_0029CD80;
    if ((u32)D_0029CD80.unk50 < 0x170) {
        return;
    }
    p = dl->ptr;
    p = end_font_packet_segment_and_link_into_dma_chain_candidate(append_font_palette_upload_references_for_declared_palette_count_candidate(dl, append_font_gs_mode_packet40bytes_candidate(p, dl->glyphSize)), (u32)p);
    head = p;
    dl->unk50 -= 0x170;
    x0 = dl->x;
    for (;;) {
        if ((u32)dl->unk50 < 0x130) {
            return;
        }
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = dispatch_single_byte_font_code_remap_by_format_candidate((u8)c, dl->encoding);
            half = 1;
        }
        g = map_font_character_pair_to_94_column_glyph_index_candidate(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            p = append_font_texture_reference_and_textured_glyph_packet_candidate(dl, p, func_001B4960(dl, g), half);
            dl->unk50 -= 0x120;
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment_and_link_into_dma_chain_candidate(p, (u32)head);
    dl->unk50 -= 0x10;
    dl->ptr = p;
}

/* The glyph for a Unicode character: a 256-entry page table at the start of the font, then
   pages of 256 u16 glyph numbers (+1, 0 = none). Missing ones become '?' when the font has
   all of Unicode. */
s32 lookup_font_codepoint_in_two_level_byte_page_map_with_optional_question_fallback_candidate(DrawList *dl, u32 c) {
    u8 *font = dl->font;
    u8 page = font[(c >> 8) & 0xFF];
    u16 g;

    if (page != 0) {
        g = ((u16 (*)[0x100])(font - 0x100))[page][c & 0xFF];
        if (g != 0) {
            return g - 1;
        }
    }
    if (dl->unicode == 0) {
        return 0;
    }
    return lookup_font_codepoint_in_two_level_byte_page_map_with_optional_question_fallback_candidate(dl, '?');
}

s32 func_001B5440(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Bytes in the character at s, | 0x10 when the font has no glyph for it (0 at the end). */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c KnjCheckCode
/* likely: KnjCheckCode (medium; SF3's function of the same shape in its kanji drawing) */
s32 classify_next_font_character_byte_span_and_full_width_flag_candidate(u8 *s) {
    s32 n;
    DrawList *dl = &D_0029CD80;
    u32 c = *s;
    u32 u;

    if (c == 0) {
        return 0;
    }
    if (dl->encoding != 2) {
        if (((c >= 0x80) && (c <= 0xBF)) || ((c >= 0xE0) && (c < 0x100))) {
            return 0x12;
        }
        return 1;
    }
    if (c < 0x80) {
        n = 1;
    } else if ((c >= 0xC0) && (c < 0xE0)) {
        n = 2;
    } else if ((c >= 0xE0) && (c < 0xF0)) {
        n = 3;
    } else {
        return 1;
    }
    u = utf82unicode((const u8 **)&s);
    if (dl->unicode == 0) {
        if (u < 0x10) {
            n |= 0x10;
            return n;
        }
        if (u < 0x80) {
            return n;
        }
    }
    if (func_001B5440(dl, lookup_font_codepoint_in_two_level_byte_page_map_with_optional_question_fallback_candidate(dl, u)) == 0) {
        n |= 0x10;
    }
    return n;
}

/* Empty hooks (the first answers 1). */
s32 func_001B5ED0(void) {
    return 1;
}

void func_001B5EE0(void) {
}

void func_001B5EF0(void) {
}

void func_001B5F00(void) {
}

void func_001B5F10(void) {
}

void func_001B5F20(void) {
}

void func_001B5F30(void) {
}

/* The text attributes again (a second set of setters, set_active_font_line_and_glyph_advance_size_candidate's family) */
void set_active_font_horizontal_and_vertical_glyph_sizes_candidate(u32 size, u32 height) {
    D_00239F80->size = size;
    D_00239F80->height = height;
}

void set_active_font_cursor_xy_second_entry_candidate(s32 x, s32 y) {
    D_00239F80->x = x;
    D_00239F80->y = y;
}

void set_active_font_draw_order_second_entry_candidate(s32 z) {
    D_00239F80->z = z;
}

void func_001B5F90(s32 clut) {
    D_00239F80->clutIndex = clut;
}

void flSndOutputMode(u32 color) {
    D_00239F80->color = color;
}

/* Draws s at the main list's pen: with a shadow when the list is drawn straight (unk0), else glyph by glyph
   while there is room. */
void draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(char *s) {
    s32 x0;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 c;
    u32 g;
    u8 c2;

    dl = &D_0029CD80;
    if (D_00306590.unk16 == 0 && D_00306590.unk2A == 0) {
        return;
    }
    if (dl->unk0 != 0) {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(0x6C, 1);
        } else {
            flSetRenderState(0x6C, 0);
        }
        func_001B47A0(s);
        return;
    }
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = dispatch_single_byte_font_code_remap_by_format_candidate((u8)c, dl->encoding);
            half = 1;
        }
        g = map_font_character_pair_to_94_column_glyph_index_candidate(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            if (dl->count >= dl->maxGlyphs) {
                break;
            }
            p = append_font_texture_reference_and_textured_glyph_packet_candidate(dl, p, func_001B4960(dl, g), half);
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}

/* printf through draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate. */
void format_variadic_text_into_stack_buffer_then_draw_default_font_candidate(const char *fmt, ...) {
    char buf[0x200];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_default_font_text_through_buffer_mode_or_direct_glyph_loop_candidate(buf);
}

/* Starts the draw list again from its first buffer. */
void reset_default_font_state_and_two_saved_resource_cursors_candidate(void) {
    D_0029CD80.unk0 = 1;
    D_0029CD80.ptr = (u32 *)D_0029CD80.head[0];
    D_0029CD80.unk50 = D_0029CD80.unk9C;
}

/* Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes. */
u32 *end_font_packet_segment_and_link_into_dma_chain_candidate(u32 *p, u32 n) {
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, p, flPs2VIF1Control);
    return p + 4;
}

/* The debug text printer: cell size, cursor, the sprite's depth and colour, and the packet. */
typedef struct {
    u32 cw;             /* 0x00 */
    u32 ch;             /* 0x04 */
    u32 col;            /* 0x08 */
    u32 row;            /* 0x0C */
    u32 z;              /* 0x10 */
    u32 color;          /* 0x14 */
    s32 keepColumn;     /* 0x18: new lines return to the string's first column, else to 0 */
    u8 unk1C[0x44 - 0x1C];
    u64 *packet;        /* 0x44 */
    u32 max;            /* 0x48: glyphs the packet holds */
    u32 count;          /* 0x4C */
} DebugFont;

extern DebugFont D_0029CC80;

u64 *append_single_eight_pixel_atlas_glyph_sprite_data_and_return_next_cursor(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h);

/* Prints a string at the cursor, wrapping at 640 and stopping below 448. */
void append_debug_ascii_glyph_packets_with_wrap_newline_and_budget(const char *str) {
    const char *s;
    u64 *p;
    u32 left;
    u32 x;
    u32 y;
    DebugFont *f = &D_0029CC80;
    s32 c;

    if (D_003065E4[0] == 0) {
        return;
    }
    p = f->packet;
    if (p == NULL) {
        return;
    }
    x = f->col * f->cw;
    y = f->row * f->ch;
    left = x;
    s = str;
    while ((c = *s++) != 0) {
        if (c == '\n') {
            x = left;
            if (!f->keepColumn) {
                x = 0;
            }
            y += f->ch;
        } else {
            if (x >= 640) {
                y += f->ch;
                x = 0;
                if (y >= 448) {
                    break;
                }
            }
            if (f->count < f->max && c >= 0x10 && c != ' ') {
                p = append_single_eight_pixel_atlas_glyph_sprite_data_and_return_next_cursor(p, c, f->color, x, y, f->z, f->cw, f->ch);
                f->count++;
            }
            x += f->cw;
        }
    }
    f->col = x / f->cw;
    f->row = y / f->ch;
    f->packet = p;
}

/* A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two
   corners' UV and XYZ. Returns the next packet slot. */
u64 *append_single_eight_pixel_atlas_glyph_sprite_data_and_return_next_cursor(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 u = (code % 16) * 8;
    s32 v = (code / 16) * 8;
    s32 x0 = (x << 4) + 0x6C00;
    s32 y0 = (y << 4) + 0x7200;
    s32 x1 = ((x + w) << 4) + 0x6C00;
    s32 y1 = ((y + h) << 4) + 0x7200;

    p[1] = color | ((u64)0x3F800000 << 32);
    p[2] = (u << 4) | ((u64)(v << 4) << 16);
    p[3] = (s64)x0 | ((s64)y0 << 16) | ((s64)z << 32);
    p[4] = ((u + 8) << 4) | ((u64)((v + 8) << 4) << 16);
    p[5] = (s64)x1 | ((s64)y1 << 16) | ((s64)z << 32);
    return p + 6;
}
