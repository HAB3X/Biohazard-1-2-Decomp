/* More of File 2's own functions of the engine section (no File 1 twin). Names marked as guesses in the symbol list;
   the rest keep their address names until someone works out what they do. */
#include "common.h"
#include "mcjob.h"

void func_001B43C0(char *s);
char *func_001C1980(s32 n);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_line_and_advance_size(s32 n);
void set_active_font_packed_rgba(s32 rgba);

extern u8 *D_0024AE14;

/* Draws each of the entries of a list, one under the other, in a font with a line size of 0x14. */
void draw_list_entries_in_column(void) {
    u8 *base = D_0024AE14;
    s32 x;
    s32 y;
    s32 *p;

    set_font_line_and_advance_size(0x14);
    set_active_font_packed_rgba(0x80808080);
    y = *(s32 *)(base + 0xD8) + 0x50;
    x = *(s32 *)(base + 0xD4);
    p = (s32 *)func_001C1980(0x48);
    while (*p != 0) {
        set_active_font_cursor_xy(x, y);
        func_001B43C0((char *)*p);
        y += 0x14;
        p++;
    }
}

/* Walks a tree of nodes (a child at 0xD0, a sibling at 0xCC), copying three groups of three floats to another place
   in each node whose id (0xC6) is the one given. Always 1. */
/* match: K&R definition; the call on the first child passes only the node, as the original does */
s32 func_00193000(node, id)
u8 *node;
s32 id;
{
    u8 *next;

    if (*(u16 *)(node + 0xC6) == (u16)id) {
        *(f32 *)(node + 0x12C) = *(f32 *)(node + 0x104);
        *(f32 *)(node + 0x130) = *(f32 *)(node + 0x108);
        *(f32 *)(node + 0x134) = *(f32 *)(node + 0x10C);
        *(f32 *)(node + 0x144) = *(f32 *)(node + 0x70);
        *(f32 *)(node + 0x148) = *(f32 *)(node + 0x74);
        *(f32 *)(node + 0x14C) = *(f32 *)(node + 0x78);
        *(f32 *)(node + 0x138) = *(f32 *)(node + 0x40);
        *(f32 *)(node + 0x13C) = *(f32 *)(node + 0x44);
        *(f32 *)(node + 0x140) = *(f32 *)(node + 0x48);
        *(f32 *)(node + 0x150) = *(f32 *)(node + 0x50);
        *(f32 *)(node + 0x154) = *(f32 *)(node + 0x54);
        *(f32 *)(node + 0x158) = *(f32 *)(node + 0x58);
        next = *(u8 **)(node + 0xD0);
        if (next != NULL) {
            func_00193000(next);
        }
    }
    next = *(u8 **)(node + 0xCC);
    if (next != NULL) {
        func_00193000(next, id);
    }
    return 1;
}

void flSndAllStop(void);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 event);
void f2_func_001AD420(s32 a, s32 b, s32 c);
void func_001B9C10(s32 id, s32 n);

extern u8 *D_564900[];

/* Stops the sound on the channels, then plays what entry b of table a says: a bank sound (1), a stream (3), or one of
   eight others (4 to 11) that need the matching bank loaded first. A negative table only stops. Always 0. */
s32 play_sound_table_entry(s32 a, s32 b) {
    u8 *entry;
    s16 kind;
    u8 cur;

    if (a < 0) {
        flSndAllStop();
        stop_three_stream_channels();
        return 0;
    }
    entry = D_564900[a] + b * 4;
    flSndAllStop();
    stop_three_stream_channels();
    kind = *(s16 *)entry;
    switch (kind) {
    case 1:
        request_bank_twelve_sound_by_event(*(s16 *)(entry + 2));
        break;
    case 3:
        f2_func_001AD420(0, *(s16 *)(entry + 2), 0);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        cur = *(u8 *)0x491341;
        if (cur == 0 || cur != kind - 3) {
            func_001B9C10(0, kind - 4);
        }
        f2_func_001AD420(1, *(s16 *)(entry + 2), 5);
        break;
    }
    return 0;
}

extern s32 D_00316094[];
extern s32 D_0031607C[];
extern s32 D_003160A4[];
extern char D_00308DC4[];
extern char D_00232370[];
extern char D_00316010[];

/* Starts the save of file n of the chosen layout: names it, notes its size, and marks the files after the first as not
   yet written. With clear set, the save's buffer is wiped. */
void start_save_of_file_n(s32 n, s32 clear) {
    SaveDesc *d;
    s32 idx = n + 4;
    McJob *m = &MemcardWork;
    s32 i;

    d = mc_file_tbl[D_00316094[0]];
    sprintf(D_00308DC4, D_00232370, D_00316010, d->files[idx].name);
    D_0031607C[0] = d->files[idx].size;
    D_003160A4[0] = 0;
    i = 4;
    do {
        if (idx != i) {
            m->f2_unkE4 |= 1 << i;
        }
        i++;
    } while (i < 7);
    if (clear != 0) {
        /* match: the cast makes the size load before the buffer */
        memset((void *)m->buf, 0, (u32)m->size);
    }
}

typedef struct F2FadeRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u32 color;
} F2FadeRect;

typedef struct F2FadeState {
    s32 unk0;
    s32 unk4;
    u32 unk8;
    f32 alpha;
    char pad10[4];
    F2FadeRect rect;
} F2FadeState;

extern F2FadeState D_002F8890;
extern F2FadeRect D_002F88A4;
extern s32 D_002F8894[];
s32 disabled_feature_query_zero(s32 id);
void flSetRenderState(s32 state, s32 value);
void publish_combined_render_mode(s32 a, s32 b);
void net_flps0004(F2FadeRect *r);

/* Draws the fade overlay over the whole screen with the fade's alpha. */
void draw_fade_overlay(void) {
    F2FadeState *f = &D_002F8890;
    u32 a;

    if (disabled_feature_query_zero(0x58) == 0 && D_002F8894[0] != 0) {
        a = (u32)(255.0f * f->alpha);
        if (a != 0) {
            flSetRenderState(0x6C, 0);
            flSetRenderState(0xD, 0);
            flSetRenderState(0x5F, 5);
            flSetRenderState(0x60, 0);
            f->rect.color = (f->unk8 & 0xFFFFFF) | ((a & 0xFF) << 24);
            publish_combined_render_mode(4, 5);
            net_flps0004(&D_002F88A4);
        }
    }
}

extern u8 D_003065C0[];

/* Draws a full-screen rectangle (640 x 448) over the picture from the level in D_003065C0; 0x80 draws nothing. Above it
   the rectangle is white with alpha level - 0x80, below it black with alpha (0x80 - level) * 2. */
void draw_screen_fade_rectangle(void) {
    F2FadeRect r;
    u32 v = D_003065C0[0];
    s32 c;

    if (v != 0x80) {
        if (v > 0x80) {
            publish_combined_render_mode(4, 1);
            v -= 0x80;
            c = 0xFF;
        } else {
            publish_combined_render_mode(4, 5);
            c = 0;
            v = 0x80 - v;
            v *= 2;
        }
        r.w = 0x280;
        r.y = 0;
        r.h = 0x1C0;
        r.x = 0;
        r.color = c | ((c << 8) | ((v << 24) | (c << 16)));
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x6C, 0);
        publish_combined_render_mode(4, 5);
        net_flps0004(&r);
    }
}

typedef struct F2PicSize {
    char pad0[4];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} F2PicSize;

typedef struct F2PicState {
    char pad0[4];
    s16 unk4;
    char pad6[6];
    u32 unkC;
    char pad10[4];
    F2PicSize *unk14;
} F2PicState;

extern F2PicState D_002F8820;
extern s32 D_0024AD78;
extern u8 D_00306590[];
void Loading_Request();
void set_alpha_render_state_two();
void func_00195970();
void draw_fullscreen_fade_rect(void);
void emit_full_viewport_color_packet();

/* Draws the black fill behind a picture: the black full-screen rectangle once (D_0024AD78 remembers it), then the
   picture's own rectangle, or the whole screen (640 x 448) when there is no picture. */
void draw_picture_black_backdrop(void) {
    F2FadeRect r;
    F2PicState *p = &D_002F8820;

    D_0024AD78 = 0;
    set_alpha_render_state_two();
    Loading_Request();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    publish_combined_render_mode(4, 5);
    if (D_0024AD78 == 0) {
        func_00195970(0x6C, 1);
        emit_full_viewport_color_packet(0, 0);
        func_00195970(0x6C, 0);
        D_0024AD78 = 1;
    }
    if (D_00306590[0] == 0) {
        draw_fullscreen_fade_rect();
    }
    if (disabled_feature_query_zero(0x58) == 0) {
        if (p->unk4 == 0) {
            r.x = 0;
            r.w = 0x280;
            r.y = 0;
            r.h = 0x1C0;
            r.color = 0;
        } else {
            r.x = p->unk14->x;
            r.y = p->unk14->y;
            r.w = r.x + p->unk14->w;
            r.h = r.y + p->unk14->h;
            r.color = p->unkC;
        }
        net_flps0004(&r);
    }
}

extern char D_00243830[];
extern char D_00243838[];
extern u8 D_003137A3[];

/* Draws a heading and two lines of text. The first line is in a second colour when field 0x38 of D_0024AE14 is 0, the
   second when it is 1. */
void draw_heading_and_two_lines(void) {
    u8 *base = D_0024AE14;
    s32 *text;

    if (*(s32 *)(base + 0x30) != 0) {
        text = (s32 *)func_001C1980(1);
        set_font_line_and_advance_size(0x14);
        if (D_003137A3[0] == 2) {
            func_001B43C0(D_00243830);
        } else {
            func_001B43C0(D_00243838);
        }
        if (*(s32 *)(base + 0x38) == 0) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        func_001B43C0((char *)text[4]);
        set_active_font_packed_rgba(0x80808080);
        func_001B43C0((char *)text[6]);
        if (*(s32 *)(base + 0x38) == 1) {
            set_active_font_packed_rgba(0x80000080);
        } else {
            set_active_font_packed_rgba(0x80808080);
        }
        func_001B43C0((char *)text[5]);
    }
}

void decode_ff_xor_message_string(s32 src, char *dst);

typedef struct F2MenuEntry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} F2MenuEntry;

typedef struct F2MenuText {
    s32 unk0;
    s32 unk4;
    s32 *unk8;
    F2MenuEntry *unkC;
    s32 unk10;
    s32 unk14;
    char unk18[0x100];
    char unk118[0x100];
    s32 unk218;
    s32 unk21C;
} F2MenuText;

/* Loads the next entry of a menu's list: its two numbers, and up to two of its message strings. The lines' offsets
   depend on how many strings it has. */
void load_menu_list_entry(F2MenuText *m) {
    s32 n;

    m->unk10 = m->unkC->unk0;
    m->unk14 = m->unkC->unk4;
    m->unk18[0] = 0;
    m->unk118[0] = 0;
    n = 0;
    if (m->unkC->unk8 != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unk8], m->unk18);
        n++;
    }
    if (m->unkC->unkC != -1) {
        decode_ff_xor_message_string(m->unk8[m->unkC->unkC], m->unk118);
        n++;
    }
    m->unkC++;
    switch (n) {
    case 0:
        m->unk21C = 0;
        m->unk218 = 0;
        break;
    case 1:
        m->unk218 = 0x176;
        m->unk21C = 0;
        break;
    case 2:
        m->unk218 = 0x176;
        m->unk21C = m->unk218 + 0x18;
        break;
    }
}

extern u8 D_00306590[];
void PlComebackCameraRequest();
void func_001C2A50(s32 a, s32 b);
void request_card_confirm_sound();

/* Runs a yes/no question of the memory card menu (message 0x37, or 0x35 in the other mode); the choice is moved
   with left and right and the action runs on yes. */
s32 card_confirm_msg37(u8 *m) {
    u16 pad;

    switch (*(s8 *)(m + 2)) {
    case 0:
        if (D_00306590[0] == 0) {
            *(s32 *)(m + 0x2C) = 0x37;
        } else {
            *(s32 *)(m + 0x2C) = 0x35;
        }
        *(s32 *)(m + 0x30) = 1;
        *(s32 *)(m + 0x38) = 1;
        *(s32 *)(m + 0x10) = 5;
        *(s8 *)(m + 2) += 1;
        /* fallthrough */
    case 1:
        pad = *(u16 *)(m + 0xA);
        if (pad & 0x20) {
            request_card_confirm_sound();
            *(s32 *)(m + 0x30) = 0;
            if (*(s32 *)(m + 0x38) == 1) {
                func_001C2A50(*(s32 *)(m + 0x20), 1);
                return 1;
            }
            return 0;
        }
        if (*(s32 *)(m + 0x10) != 0) {
            *(s32 *)(m + 0x10) -= 1;
        } else if (((pad & 8) && *(s32 *)(m + 0x38) == 0) || ((pad & 4) && *(s32 *)(m + 0x38) == 1)) {
            PlComebackCameraRequest();
            *(s32 *)(m + 0x38) ^= 1;
            *(s32 *)(m + 0x10) = 5;
        }
    }
    return 1;
}

/* Runs a yes/no question of the memory card menu (message 0x37, or 0x35 in the other mode) that acts when the
   player answers. */
s32 card_confirm_msg37_twin(u8 *m) {
    u16 pad;

    switch (*(s8 *)(m + 2)) {
    case 0:
        if (D_00306590[0] == 0) {
            *(s32 *)(m + 0x2C) = 0x37;
        } else {
            *(s32 *)(m + 0x2C) = 0x35;
        }
        *(s32 *)(m + 0x30) = 1;
        *(s32 *)(m + 0x38) = 1;
        *(s32 *)(m + 0x10) = 5;
        *(s8 *)(m + 2) += 1;
        /* fallthrough */
    case 1:
        pad = *(u16 *)(m + 0xA);
        if (pad & 0x20) {
            request_card_confirm_sound();
            *(s32 *)(m + 0x30) = 0;
            if (*(s32 *)(m + 0x38) == 1) {
                func_001C2A50(*(s32 *)(m + 0x20), 1);
                return 1;
            }
            return 0;
        }
        if (*(s32 *)(m + 0x10) != 0) {
            *(s32 *)(m + 0x10) -= 1;
        } else if (((pad & 8) && *(s32 *)(m + 0x38) == 0) || ((pad & 4) && *(s32 *)(m + 0x38) == 1)) {
            PlComebackCameraRequest();
            *(s32 *)(m + 0x38) ^= 1;
            *(s32 *)(m + 0x10) = 5;
        }
    }
    return 1;
}

/* Runs a yes/no question of the memory card menu (message 0x38). */
s32 card_confirm_msg38(u8 *m) {
    u16 pad;

    switch (*(s8 *)(m + 2)) {
    case 0:
        *(s32 *)(m + 0x2C) = 0x38;
        *(s32 *)(m + 0x30) = 1;
        *(s32 *)(m + 0x38) = 1;
        *(s32 *)(m + 0x10) = 5;
        *(s8 *)(m + 2) += 1;
        /* fallthrough */
    case 1:
        pad = *(u16 *)(m + 0xA);
        if (pad & 0x20) {
            request_card_confirm_sound();
            *(s32 *)(m + 0x30) = 0;
            if (*(s32 *)(m + 0x38) == 1) {
                func_001C2A50(*(s32 *)(m + 0x20), 2);
                return 1;
            }
            return 0;
        }
        if (*(s32 *)(m + 0x10) != 0) {
            *(s32 *)(m + 0x10) -= 1;
        } else if (((pad & 8) && *(s32 *)(m + 0x38) == 0) || ((pad & 4) && *(s32 *)(m + 0x38) == 1)) {
            PlComebackCameraRequest();
            *(s32 *)(m + 0x38) ^= 1;
            *(s32 *)(m + 0x10) = 5;
        }
    }
    return 1;
}

/* Runs a yes/no question of the memory card menu (message 0x38) that acts when the player answers. */
s32 card_confirm_msg38_twin(u8 *m) {
    u16 pad;

    switch (*(s8 *)(m + 2)) {
    case 0:
        *(s32 *)(m + 0x2C) = 0x38;
        *(s32 *)(m + 0x30) = 1;
        *(s32 *)(m + 0x38) = 1;
        *(s32 *)(m + 0x10) = 5;
        *(s8 *)(m + 2) += 1;
        /* fallthrough */
    case 1:
        pad = *(u16 *)(m + 0xA);
        if (pad & 0x20) {
            request_card_confirm_sound();
            *(s32 *)(m + 0x30) = 0;
            if (*(s32 *)(m + 0x38) == 1) {
                func_001C2A50(*(s32 *)(m + 0x20), 2);
                return 1;
            }
            return 0;
        }
        if (*(s32 *)(m + 0x10) != 0) {
            *(s32 *)(m + 0x10) -= 1;
        } else if (((pad & 8) && *(s32 *)(m + 0x38) == 0) || ((pad & 4) && *(s32 *)(m + 0x38) == 1)) {
            PlComebackCameraRequest();
            *(s32 *)(m + 0x38) ^= 1;
            *(s32 *)(m + 0x10) = 5;
        }
    }
    return 1;
}

s32 get_session_mode_byte();
void register_unique_render_callback_up();
void unregister_render_callback();
void draw_list_entries_in_column(void);

/* Runs a yes/no question of the memory card menu (message 0x47) with the list column drawn beside it. */
s32 card_confirm_msg47_with_list(u8 *m) {
    u16 pad;

    switch (*(s8 *)(m + 2)) {
    case 0:
        *(s32 *)(m + 0x2C) = 0x47;
        *(s32 *)(m + 0x30) = 1;
        *(s32 *)(m + 0x38) = 1;
        *(s32 *)(m + 0x10) = 5;
        if (get_session_mode_byte(1) == 0) {
            register_unique_render_callback_up(draw_list_entries_in_column);
        }
        *(s8 *)(m + 2) += 1;
        /* fallthrough */
    case 1:
        pad = *(u16 *)(m + 0xA);
        if (pad & 0x20) {
            *(s32 *)(m + 0x2C) = 0;
            request_card_confirm_sound();
            if (get_session_mode_byte() == 0) {
                unregister_render_callback(draw_list_entries_in_column);
            }
            *(s32 *)(m + 0x30) = 0;
            if (*(s32 *)(m + 0x38) == 0) {
                func_001C2A50(*(s32 *)(m + 0x20), 1);
                return 1;
            }
            return 0;
        }
        if (*(s32 *)(m + 0x10) != 0) {
            *(s32 *)(m + 0x10) -= 1;
        } else if (((pad & 8) && *(s32 *)(m + 0x38) == 0) || ((pad & 4) && *(s32 *)(m + 0x38) == 1)) {
            PlComebackCameraRequest();
            *(s32 *)(m + 0x38) ^= 1;
            *(s32 *)(m + 0x10) = 5;
        }
    }
    return 1;
}
