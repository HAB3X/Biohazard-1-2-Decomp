// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "syssave.h"
#include "demopages.h"

/* File 1's demo menus: text items drawn with draw_collection_layout_sprites. */

typedef struct {
    s16 id;             /* 0x0: the picture (font entry) */
    s8 kind;            /* 0x2: 0 a picture, else a filled box */
    s8 flip;            /* 0x3: mirrored */
    s16 x;              /* 0x4 */
    s16 y;              /* 0x6 */
    s16 w;              /* 0x8 */
    s16 h;              /* 0xA */
} MenuText;             /* 0xC */

typedef struct {
    s32 tex;            /* 0x0: its texture (rescache id - 0x2600) */
    u16 u, v, w, h;     /* 0x4 */
} MenuFont;             /* 0xC */

typedef struct {
    s16 x, y, w, h;
    u32 color;
    s16 u0, v0, u1, v1;
} Sprite2D;

typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[1];
} Box2D;

void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color);
s32 rescache_lookup_current(s32 id);
void publish_combined_render_mode(s32 a, s32 b);
void flSetRenderState(s32 cmd, u32 arg);
void admit_texture_palette_residency(s32 n, s32 *handles);
s32 emit_textured_sprite_from_desc(Sprite2D *s);
void net_flps0004(Box2D *b);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 b, s32 c, const char *text);

extern MenuFont D_0055CA80[];
extern MenuText D_0055CE00[];     /* the menus' texts */
extern char *D_0055FAA0[];

/* Draws the collection menu's background sprites and its heading text. */
void draw_collection_background_and_heading(void *m) {
    draw_collection_layout_sprites(&D_0055CE00[1], D_0055CA80, 5, -1);
    create_text_message_unless_suppressed(0, 0x140, 0x2A, 1, 0x18, D_0055FAA0[0]);
}

/* A menu cursor's reset: state 2, step 2, frame 0. */
void return_collection_to_interactive(u8 *c) {
    c[1] = 2;
    c[2] = 2;
    c[3] = 0;
}

typedef struct {
    u8 unk0[0xC];
    s32 value;          /* 0xC */
} MenuNum;

/* value as decimal digits (strings 0x15 on), right to left from D_0055CF08's place. */
void draw_collection_reward_points_decimal(MenuNum *m) {
    MenuText t = D_0055CE00[22];
    s32 v;
    s16 *x = &t.x;

    v = m->value;
    if (v < 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

/* Draws n menu items: pictures from font, or boxes, in color. */
void draw_collection_layout_sprites(MenuText *t, MenuFont *font, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            sp = &s;
            f = &font[t->id];
            tex = rescache_lookup_current(f->tex + 0x2600);
            if (tex == 0) {
                continue;
            }
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            emit_textured_sprite_from_desc(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
        }
    }
}

extern void *D_0023BE40;        /* the demo work */
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);

/* Clears the music stream pointer and stops the three stream channels. */
void func_0054BFE0(void) {
    D_0023BE40 = NULL;
    stop_three_stream_channels();
}

/* A menu cursor moved by up (4) or down (8) step at a time within 0..max-1; a sound when it moves. */
s32 func_0054A700(u16 keys, s32 cur, s32 max, s32 step) {
    s32 old = cur;

    if ((keys & 4) && cur - step >= 0) {
        cur -= step;
    }
    if ((keys & 8) && cur + step < max) {
        cur += step;
    }
    if (cur != old) {
        request_bank_twelve_sound_by_event(2);
    }
    return cur;
}

/* A menu's per-frame step: state D_005A4420[0] 0 runs dispatch_collection_state on it, 1 advances c[1]. */
extern u8 D_005A4420[];
void dispatch_collection_state(u8 *s);
void clear_resident_text_queue_work_only(void);

/* Collection menu task: clears the text queue and runs the menu's current state. */
void run_collection_menu_task(s8 *c) {
    clear_resident_text_queue_work_only();
    switch (D_005A4420[0]) {
    case 0:
        dispatch_collection_state(D_005A4420);
        break;
    case 1:
        c[1]++;
        break;
    }
}

/* A menu's state (D_005A4420; 0x48 bytes): its step and a frame count. */
typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x01: the screen (D_0055FAF0) */
    u8 step;            /* 0x02 */
    u8 sub;             /* 0x03 */
    s8 unk4;            /* 0x04: which list (D_0055C080) */
    s8 unk5;            /* 0x05 */
    s16 unk6;           /* 0x06: the entry picked */
    s16 wait;           /* 0x08: frames left */
    u8 unkA[0xC - 0xA];
    s32 value;          /* 0x0C: the number shown (draw_collection_reward_points_decimal) */
    s16 unk10;          /* 0x10: the first entry of the page shown */
    s16 unk12;          /* 0x12: frames left (stops at 0) */
    u8 unk14[4];
    s32 low;            /* 0x18: value counts down to this */
    s32 rate;           /* 0x1C */
    s16 unk20;          /* 0x20: the pages in all the records seen (build_purchased_picture_page_counts) */
    s16 unk22;          /* 0x22: the page shown, among those */
    s16 unk24;          /* 0x24: the record shown */
    s16 unk26;          /* 0x26: its page */
    s8 unk28;           /* 0x28: the record list picked */
    s8 unk29;           /* 0x29: its record */
    s8 unk2A;           /* 0x2A: the first list shown */
    s8 unk2B;           /* 0x2B: the first record shown */
    s8 unk2C;           /* 0x2C: lists */
    s8 cursor;          /* 0x2D: unk6's line among the ones shown */
    s8 first;           /* 0x2E: the first line shown */
    s8 lines;           /* 0x2F */
    u8 unk30[0x35 - 0x30];
    s8 unk35;           /* 0x35 */
    u8 unk36;           /* 0x36: the points didn't cover a record */
    u8 unk37[2];
    s8 unk39;           /* 0x39: the picked line is not lit */
    s8 unk3A;           /* 0x3A: a record was bought */
    u8 unk3B;
    s32 music;          /* 0x3C: the menu's movie runs */
    s32 frames;         /* 0x40 */
    s32 paused;         /* 0x44 */
} MenuState;            /* 0x48 */

/* An entry of the records lists (0x14 bytes). */
typedef struct {
    s8 who;             /* 0x00: -1: all three */
    u8 unk1;
    u16 bit;            /* 0x02: its flag */
    s32 cost;           /* 0x04: the points to buy it */
    u8 unk8[0x10 - 8];
    u16 id;             /* 0x10 */
    u8 unk12[2];
} RecordEntry;

typedef struct {
    u16 id;
    u16 unk2;
} RecordLine;

extern u32 D_00305E54[][8];             /* D_00301D60.seen */
extern s32 D_003063E0[];                /* buttons pressed */
extern RecordEntry D_0055BEF0[];
extern RecordEntry *D_0055C080[];       /* per list */
extern RecordLine D_005A4080[];
extern void (*D_0055FAF0[])(u8 *s);     /* the screens' steps */
extern void (*D_0055FB80[])(MenuState *m);

typedef struct {
    u8 unk0[4];
    u16 pick;           /* 0x04: the records menu's line */
    u8 unk6[0x18 - 6];
    s32 tex[0x10];      /* 0x18 */
    s32 unk58;          /* 0x58 */
    u8 unk5C[4];
    s32 unk60;          /* 0x60 */
    u8 unk64[0x154 - 0x64];
    s32 wait;           /* 0x154: frames left */
    u8 unk158[4];
    s32 unk15C;         /* 0x15C */
} MenuWork;
typedef struct {
    s16 x;
    s16 y;
} MenuPos;
extern MenuText D_0055A5F0[];     /* the records menu's boxes and lines (the title's fonts) */
extern MenuPos D_0055A5A0[];
extern char *D_0055A5D0[];
extern u32 D_0023A448;            /* a box's colour, and the picked one's */
extern u32 D_0023A44C;
s32 strlen(const char *s);
extern void *D_0023BE40;        /* the demo work */
void func_0054BFF0(MenuText *t, s32 n, u32 color);
void set_font_line_and_advance_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 a);
void set_active_font_palette_index_word(s32 a);
void set_active_font_packed_rgba(u32 color);
void func_001B43C0(char *s);
void func_0034ABE0(void);
void func_00549AC0(void);
void switch_file_source_hdd_or_disc(s32 install);
void func_001BA7A0(s32 n);
void stop_three_stream_channels(void);
void request_bank_twelve_sound_by_event(s32 id);
extern MenuPos D_0055A4A0[];        /* where each line's text goes */
extern MenuText D_0055A4B0[];       /* the boxes (6, one lit, the rest) */
extern MenuText D_0055A4F8[];
extern MenuText D_0055A504[];
extern MenuText D_0055A510[];
extern MenuText D_0055A51C[];
extern char *D_0055B1E0[];          /* the lines' text */
extern char *D_0055B1F0[][2];       /* per setting: the two prompt lines (first) ... */
extern char *D_0055B1F4[][2];       /* ... and (second) */
extern u8 D_00306647[];             /* the setting this screen changes */

/* The work of the two-way setting screen: its step and the frames a fade takes. */
typedef struct {
    u8 unk0[2];
    u8 step;            /* 0x02 */
    u8 unk3[0x15C - 3];
    s32 unk15C;         /* 0x15C */
    s32 timer;          /* 0x160 */
} SettingWork;
#define SET_ ((SettingWork *)D_0023BE40)

/* The setting screen's step: fade in, choose (0x10 takes it, 4 and 8 switch it), fade out, then leave; the screen drawn. */
void func_0054BCE0(void *unused, u16 pressed);
#ifdef NON_MATCHING   /* registers: the work pointer and step take other registers (a2/v1 for a3/a2); 189 of 191 instructions */
void func_0054BCE0(void *unused, u16 pressed) {
    s32 i;
    SettingWork *w = SET_;

    switch (w->step) {
    case 0:
        func_0034ABE0();
        stop_three_stream_channels();
        SET_->unk15C = 0;
        SET_->timer = 10;
        func_001BA7A0(10);
        SET_->step++;
        break;
    case 1:
        if (--w->timer == 0) {
            SET_->step++;
        }
        break;
    case 2:
        if (pressed & 0x10) {
            request_bank_twelve_sound_by_event(1);
            switch_file_source_hdd_or_disc(D_00306647[0]);
            SET_->step = 3;
        } else if (pressed & 8) {
            if (D_00306647[0] == 1) {
                request_bank_twelve_sound_by_event(2);
                D_00306647[0] = 0;
            }
        } else if (pressed & 4) {
            if (D_00306647[0] == 0) {
                request_bank_twelve_sound_by_event(2);
                D_00306647[0] = 1;
            }
        }
        break;
    case 3:
        w->timer = 10;
        func_001BA7A0(9);
        SET_->step++;
        break;
    case 4:
        if (--w->timer == 0) {
            func_00549AC0();
            return;
        }
        break;
    }
    func_0054BFF0(D_0055A4B0, 6, -1);
    func_0054BFF0(D_0055A4F8, 1, D_0023A44C);
    if (D_00306647[0] == 0) {
        func_0054BFF0(D_0055A504, 1, -1);
    } else {
        func_0054BFF0(D_0055A510, 1, -1);
    }
    func_0054BFF0(D_0055A51C, 0xA, -1);
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x18);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    for (i = 0; i < 4; i++) {
        if (D_00306647[0] == 1 && i == 1) {
            continue;
        }
        if (D_00306647[0] != 1 && i == 2) {
            continue;
        }
        set_active_font_cursor_xy(D_0055A4A0[i].x, D_0055A4A0[i].y);
        func_001B43C0(D_0055B1E0[i]);
    }
    set_font_line_and_advance_size(0x14);
    set_active_font_cursor_xy(0x88, 0xD4);
    func_001B43C0(D_0055B1F0[D_00306647[0]][0]);
    func_001B43C0(D_0055B1F4[D_00306647[0]][0]);
}
#endif


/* The records menu drawn: its boxes, the picked line lit, title and prompts (as File 2's
   func_00563000). */
void func_00552410(void) {
    MenuText box;
    s32 i;
    s32 x;
    s32 y;
    s32 w;

    func_0054BFF0(D_0055A5F0, 7, -1);
    for (i = 0; i < 2; i++) {
        box = D_0055A5F0[i + 7];
        if (i == ((MenuWork *)D_0023BE40)->pick) {
            func_0054BFF0(&box, 1, D_0023A44C);
        } else {
            func_0054BFF0(&box, 1, D_0023A448);
        }
    }
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x18);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(D_0055A5A0[0].x, D_0055A5A0[0].y);
    func_001B43C0(D_0055A5D0[0]);
    for (i = 1; i < 3; i++) {
        char **line;

        x = 0xA0;
        y = D_0055A5A0[i].y;
        line = &D_0055A5D0[i];
        w = strlen(*line);
        x += (0x140 - w * 12) / 2;
        set_active_font_cursor_xy(x, y);
        func_001B43C0(*line);
    }
    set_active_font_cursor_xy(D_0055A5A0[6].x, D_0055A5A0[6].y);
    func_001B43C0(D_0055A5D0[6]);
}

/* Clears the collection menu's state. */
void clear_collection_menu_context(void) {
    memset(D_005A4420, 0, sizeof(MenuState));
}

/* Steps of the menu's state machine. */
void begin_collection_catalogue_ten_update(MenuState *m) {
    m->step++;
    m->wait = 10;
}

/* Counts a wait down and moves the collection menu to its next step when it ends. */
void finish_collection_catalogue_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
    }
}

/* Moves the collection menu to the next step and sets a one-frame wait. */
void initialize_collection_purchase_dialogue(MenuState *m) {
    m->step++;
    m->wait = 1;
    m->unk35 = 0;
}

/* Counts a wait down and, when it ends, moves the purchase dialogue on with "no" as the default answer. */
void finish_collection_purchase_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
    }
}

/* Counts a wait down and then returns the menu to step 3 once the not-enough-points notice has been shown. */
void finish_collection_insufficient_points(MenuState *m) {
    if (--m->wait <= 0) {
        m->step = 3;
        m->unk36 = 0;
    }
}

/* Counts a wait down and moves the purchase dialogue on to its next step. */
void finish_collection_purchase_close_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->step++;
        m->sub = 0;
    }
}

/* Counts the cursor's blink timer down to zero. */
void tick_collection_cursor_blink_countdown(MenuState *m) {
    if (m->unk12 != 0) {
        if (--m->unk12 <= 0) {
            m->unk12 = 0;
        }
    }
}

/* A menu's fade (bytes at 0x30): in (1) fades from black and holds, else fades out; 1 when it is done. */
typedef struct {
    u8 unk0[0x30];
    u8 state;           /* 0x30 */
    s8 hold;            /* 0x31 */
    s8 wait;            /* 0x32 */
    u8 alpha;           /* 0x33 */
    u8 unk34;
    u8 mode;            /* 0x35 */
} MenuFade;

u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in) {
    u8 done = 0;

    if (in) {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 0;
            f->wait = 0;
            f->alpha = 0;
            f->mode = 1;
            request_bank_twelve_sound_by_event(6);
            break;
        case 1:
            if (f->alpha >= 0xDF) {
                f->state++;
                f->alpha = 0xFF;
                f->mode = 0;
            } else {
                f->alpha += 0x20;
            }
            break;
        case 2:
            if (++f->wait >= 3) {
                f->state++;
                f->wait = 3;
            }
            break;
        case 3:
            if (++f->hold >= 4) {
                f->alpha = 0;
                done = 1;
            }
            break;
        }
    } else {
        switch (f->state) {
        case 0:
            f->state++;
            f->hold = 4;
            f->wait = 3;
            f->alpha = 0xFF;
            f->mode = 0;
            request_bank_twelve_sound_by_event(5);
            break;
        case 1:
            if (--f->hold <= 0) {
                f->state++;
                f->hold = 0;
            }
            break;
        case 2:
            if (--f->wait <= 0) {
                f->state++;
                f->wait = 0;
                f->mode = 1;
            }
            break;
        case 3:
            if (f->alpha <= 0x40) {
                f->alpha = 0;
                done = 1;
                f->mode = 2;
            } else {
                f->alpha -= 0x20;
            }
            break;
        }
    }
    return done;
}

/* Draws n menu items like draw_collection_layout_sprites, with the title's fonts (D_00559690, textures from the demo work's list
   at 0x18; entry 2 is left out while its 0x15C is set). */
extern MenuFont D_00559690[];

void func_0054BFF0(MenuText *t, s32 n, u32 color) {
    s32 tex;
    Box2D b;
    Sprite2D s;
    Sprite2D *sp;
    MenuFont *f;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *c;

    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], c = &b.c[0]; i < n; i++, t++) {
        if (t->kind == 0) {
            f = &D_00559690[t->id];
            sp = &s;
            if (((MenuWork *)D_0023BE40)->unk15C != 0 && t->id == 2) {
                continue;
            }
            tex = ((MenuWork *)D_0023BE40)->tex[f->tex];
            if (tex == 0) {
                continue;
            }
            publish_combined_render_mode(4, 5);
            flSetRenderState(0x63, 0x10000);
            flSetRenderState(0x6C, 0);
            admit_texture_palette_residency(1, &tex);
            flSetRenderState(4, tex);
            sp->x = t->x;
            sp->y = t->y;
            sp->w = t->w;
            sp->h = t->h;
            sp->color = color;
            if (t->flip) {
                sp->u0 = f->u + f->w - 1;
                sp->u1 = f->u;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            } else {
                sp->u0 = f->u;
                sp->u1 = f->u + f->w - 1;
                sp->v0 = f->v;
                sp->v1 = f->v + f->h - 1;
            }
            emit_textured_sprite_from_desc(sp);
        } else {
            b.r[0] = t->x;
            *y0 = t->y;
            *x1 = b.r[0] + t->w;
            *y1 = *y0 + t->h;
            *c = color;
            net_flps0004(&b);
        }
    }
}

extern DemoPages *D_0023BE44;
extern MenuText D_0055A250[];
extern char *D_0023A780;        /* the page's heading */
void set_font_line_and_advance_size(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order_word78(s32 a);
void set_active_font_palette_index_word(s32 a);
void set_active_font_packed_rgba(u32 color);
void func_001B43C0(char *s);
s32 strlen(const char *s);

void func_0054CDD0(void);
void func_0054CEC0(void);
/* The demo's task work: the title's, with the demo work after it. */
typedef struct {
    u8 unk0;
    s8 sub;             /* 0x01 */
    u8 unk2[0x18 - 2];
    s32 tex[4];         /* 0x18: the title's textures */
    u8 unk28[0x58 - 0x28];
    u16 pressed;        /* 0x58: buttons pressed (sticks too) */
    u16 held;           /* 0x5A: passed on with pressed */
    u8 unk5C[0x224 - 0x5C];
    u8 demo[0x188];     /* 0x224: D_0023BE40 */
} DemoTask;
extern u8 *D_003065DC[];            /* (Options) work buffer */
void func_001BA7A0(s32 n);
void func_001D6CE0(void);
void func_001D6CD0(void);
void flSndAllStop(void);
void cancel_profile_fade_clear_fullscreen(void);
void clear_session_byte_3243CD(void);
void func_005403B0(DemoTask *w);
void func_0054BFE0(void);

/* The options screen's work (D_0023BE40, at the task's 0x224). */
typedef struct {
    u8 unk0;
    u8 step;            /* 0x01 */
    s8 unk2;
    u8 unk3;
    u16 cursor;         /* 0x04: the picked line */
    u8 unk6[0x18 - 6];
    s32 unk18;          /* 0x18: the textures */
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x154 - 0x24];
    s32 timer;          /* 0x154: frames left in the step */
    u8 unk158[4];
    s32 unk15C;
    u8 unk160[0x168 - 0x160];
    s32 itemCount;      /* 0x168: lines to pick from */
    s32 extended;       /* 0x16C: set when the longer list is shown */
    u8 unk170[0x17C - 0x170];
    s32 unk17C;         /* 0x17C: frames counted while unk15C is set (and flag 0x52 clear) */
    s32 unk180;
    u8 unk184[4];
} OptionWork;           /* 0x188 */

#define OPT ((OptionWork *)D_0023BE40)

extern u8 D_003065A1[];
extern u8 D_0030665C[];
s32 disabled_feature_query_zero(s32 id);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);
void func_00349E20(void);
void func_0034AB10(void);
void func_005498E0(void);
void step_options_menu(DemoTask *w, u16 pressed, u16 held);

/* The options screen: sets its work up from the task (picking itemCount and extended by flag 0x52 and D_003065A1),
   runs it (step_options_menu); while unk15C is set it counts frames, calling func_00349E20 after 108000 and
   func_0034AB10 ten later, over again. It leaves through func_001C0940 when D_0030665C is set. */
void func_00549690(DemoTask *w) {
    u16 pressed = w->pressed;
    u16 held = w->held;

    switch (w->sub) {
    default:
        return;
    case 0:
        D_0023BE40 = w->demo;
        D_0030665C[0] = 0;
        memset(D_0023BE40, 0, sizeof(OptionWork));
        func_005498E0();
        OPT->unk18 = w->tex[0];
        OPT->unk1C = w->tex[1];
        OPT->unk20 = w->tex[3];
        if (disabled_feature_query_zero(0x52) != 0) {
            OPT->itemCount = 6;
        } else if (D_003065A1[0] >= 2) {
            OPT->itemCount = 7;
            OPT->extended = 1;
        } else {
            OPT->itemCount = 6;
            OPT->extended = 0;
        }
        w->sub++;
        break;
    case 1:
        step_options_menu(w, pressed, held);
        if (disabled_feature_query_zero(0x52) == 0) {
            if (OPT->unk15C != 0) {
                OPT->unk17C++;
                switch (OPT->unk180) {
                case 0:
                    if (OPT->unk17C >= 108000) {
                        func_00349E20();
                        OPT->unk180 = 1;
                    }
                    break;
                case 1:
                    if (OPT->unk17C >= 108010) {
                        func_0034AB10();
                        OPT->unk17C = 0;
                        OPT->unk180 = 0;
                    }
                    break;
                }
            } else {
                OPT->unk17C = 0;
                OPT->unk180 = 0;
            }
        }
        break;
    case 2:
        if (D_0030665C[0] != 0) {
            w->sub++;
            func_001C0940(1, 1);
        } else {
            func_0054BFE0();
            func_005403B0(w);
        }
        break;
    case 3:
        if (func_001C0C20() == 0) {
            func_0054BFE0();
            func_005403B0(w);
        }
        break;
    }
}
extern MenuText D_00559950[];
extern MenuText D_00559998[];
extern s16 D_005599B0[][4];
extern s16 D_00559A00[][4];
extern s16 D_005599E0[][2];
extern s16 D_00559A40[][2];
extern char *D_0055B050[];
extern char *D_0055B070[];
void func_001B9140(s32 n);
void func_0034ABE0(void);
void func_0054A770(DemoTask *w, u16 pressed, u16 held);
void func_0054ADF0(DemoTask *w, u16 pressed, u16 held);
void func_0054A100(DemoTask *w, u16 pressed, u16 held);
void func_0054B3A0(DemoTask *w, u16 pressed, u16 held);
void func_0054B7E0(DemoTask *w, u16 pressed, u16 held);

extern MenuText D_00559950[];
extern s16 D_005599B0[][4];
extern s16 D_00559A00[][4];
extern s16 D_005599E0[][2];
extern s16 D_00559A40[][2];
extern char *D_0055B050[];
extern char *D_0055B070[];
void func_001B9140(s32 n);
void func_0034ABE0(void);
void func_0054A770(DemoTask *w, u16 pressed, u16 held);
void func_0054ADF0(DemoTask *w, u16 pressed, u16 held);
void func_0054A100(DemoTask *w, u16 pressed, u16 held);
void func_0054B3A0(DemoTask *w, u16 pressed, u16 held);
void func_0054B7E0(DemoTask *w, u16 pressed, u16 held);

/* The options screen's step: fades in, lets the player pick a line (0x10 jumps to the last line or takes it, 0x20 backs
   out, up and down move), fades out, then runs the picked line's own screen. Steps 2 to 4 draw the lines and their
   texts. */
/* match: level 4 for the delay slots; goto draw shares the one copy of the drawing between steps 2 to 4; the empty
   last cases make the jump tables one entry longer; the cast copies the template a halfword pair at a time. */
#pragma push
#pragma optimization_level 4
void step_options_menu(DemoTask *w, u16 pressed, u16 held) {
    MenuText label;
    s32 i;
    s16 *box;

    switch (OPT->step) {
    case 0:
        if (OPT->unk15C == 0) {
            func_0034AB10();
            OPT->unk15C = 1;
            func_001BA7A0(8);
            OPT->timer = 16;
            OPT->step++;
            return;
        } else {
            func_001BA7A0(10);
            OPT->timer = 10;
            OPT->step += 2;
            return;
        }
    case 1:
        if (--OPT->timer == 0) {
            OPT->timer = 20;
            OPT->step++;
        }
        func_001BA7A0(8);
        return;
    case 2:
        if (--OPT->timer == 0) {
            OPT->step++;
        }
        goto draw;
    case 3:
        if (pressed & 0x10) {
            request_bank_twelve_sound_by_event(1);
            if (OPT->cursor != OPT->itemCount - 1) {
                OPT->cursor = OPT->itemCount - 1;
            } else {
                OPT->timer = 20;
                func_001BA7A0(7);
                OPT->step++;
                OPT->unk2 = 0;
                goto draw;
            }
        }
        if (pressed & 0x20) {
            request_bank_twelve_sound_by_event(4);
            OPT->timer = 10;
            func_001BA7A0(9);
            OPT->step++;
            OPT->unk2 = 0;
        } else {
            s32 keys = pressed | held;
            if ((keys & 1) && OPT->cursor != 0) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor--;
            } else if ((keys & 2) && OPT->cursor != OPT->itemCount - 1) {
                request_bank_twelve_sound_by_event(2);
                OPT->cursor++;
            }
        }
    draw:
        func_0054BFF0(D_00559950, 6, -1);
        label = *(MenuText *)D_00559998;
        box = OPT->extended == 0 ? D_005599B0[0] : D_00559A00[0];
        for (i = 0; i < OPT->itemCount; i++) {
            label.x = box[0];
            label.y = box[1];
            label.w = box[2];
            label.h = box[3];
            box += 4;
            if (i == OPT->cursor && OPT->step != 0) {
                func_0054BFF0(&label, 1, D_0023A44C);
            } else {
                func_0054BFF0(&label, 1, D_0023A448);
            }
        }
        set_active_font_draw_order_word78(-2);
        set_font_line_and_advance_size(0x18);
        set_active_font_palette_index_word(0);
        set_active_font_packed_rgba(0x80808080);
        if (OPT->extended == 0) {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(D_005599E0[i][0], D_005599E0[i][1]);
                func_001B43C0(D_0055B070[i]);
            }
            return;
        } else {
            for (i = 0; i < OPT->itemCount + 1; i++) {
                set_active_font_cursor_xy(D_00559A40[i][0], D_00559A40[i][1]);
                func_001B43C0(D_0055B050[i]);
            }
            return;
        }
    case 4:
        if (--OPT->timer == 0) {
            if (OPT->cursor == OPT->itemCount - 1) {
                func_0034ABE0();
                OPT->unk15C = 0;
                func_001B9140(3);
                cancel_profile_fade_clear_fullscreen();
                w->sub++;
                return;
            } else {
                OPT->step++;
                return;
            }
        }
        goto draw;
    case 5:
        if (OPT->extended == 0) {
            switch (OPT->cursor) {
            case 0:
                func_0054A770(w, pressed, held);
                break;
            case 1:
                func_0054ADF0(w, pressed, held);
                break;
            case 2:
                func_0054A100(w, pressed, held);
                break;
            case 3:
                func_0054B3A0(w, pressed, held);
                break;
            case 4:
                func_0054B7E0(w, pressed, held);
                break;
            case 5:
                break;
            }
        } else {
            switch (OPT->cursor) {
            case 0:
                func_0054A770(w, pressed, held);
                break;
            case 1:
                func_0054ADF0(w, pressed, held);
                break;
            case 2:
                func_0054A100(w, pressed, held);
                break;
            case 3:
                func_0054B3A0(w, pressed, held);
                break;
            case 4:
                func_0054B7E0(w, pressed, held);
                break;
            case 5:
                func_0054BCE0(w, pressed);
                break;
            case 6:
                break;
            }
        }
        break;
    }
}
#pragma pop
#undef OPT

/* The demo screen's pages: sets its work up, runs the pages (func_0054C370) until page 100, then
   goes back to the title. */
void func_0054CBB0(DemoTask *w) {
    u16 pressed = w->pressed;

    switch (w->sub) {
    case 0:
        D_0023BE40 = w->demo;
        memset(D_0023BE40, 0, 0x188);
        ((MenuWork *)D_0023BE40)->tex[0] = w->tex[0];
        ((MenuWork *)D_0023BE40)->tex[1] = w->tex[1];
        ((MenuWork *)D_0023BE40)->tex[2] = w->tex[2];
        ((MenuWork *)D_0023BE40)->tex[3] = w->tex[3];
        ((MenuWork *)D_0023BE40)->unk58 = 0;
        ((MenuWork *)D_0023BE40)->unk60 = 0;
        func_001BA7A0(10);
        ((MenuWork *)D_0023BE40)->wait = 10;
        w->sub++;
        break;
    case 1:
        if (--((MenuWork *)D_0023BE40)->wait == 0) {
            func_001D6CE0();
            request_bank_twelve_sound_by_event(0);
            D_0023BE44 = (DemoPages *)D_003065DC[0];
            memset(D_0023BE44, 0, 0x30);
            w->sub++;
        }
        break;
    case 2:
        D_0023BE44->pressed = pressed;
        func_0054C370(D_0023BE44, w);
        if (D_0023BE44->page == 100) {
            w->sub++;
        }
        break;
    case 3:
        func_001BA7A0(9);
        ((MenuWork *)D_0023BE40)->wait = 10;
        w->sub++;
        break;
    case 4:
        if (--((MenuWork *)D_0023BE40)->wait == 0) {
            flSndAllStop();
            cancel_profile_fade_clear_fullscreen();
            func_001D6CD0();
            clear_session_byte_3243CD();
            func_005403B0(w);
            func_0054BFE0();
            return;
        }
        break;
    }
    if (w->sub >= 2) {
        if (D_0023BE44->page >= 3 && D_0023BE44->page < 11) {
            func_0054CEC0();
        } else {
            func_0054CDD0();
        }
    }
}

/* Draws the page's boxes (6 once past page 10, 15 before) and its heading centred. */
void func_0054CDD0(void) {
    MenuText *t;
    s32 i;
    s32 width;

    t = D_0055A250;
    if (D_0023BE44->page > 10) {
        for (i = 0; i < 6; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    } else {
        for (i = 0; i < 15; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
    }
    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x18);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    width = strlen(D_0023A780);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    func_001B43C0(D_0023A780);
}

typedef struct {
    s16 x;
    s16 y;
} PagePos;
extern MenuText D_0055A310[];
extern MenuText D_0055A3D0[];
extern f32 D_00239CC8;
extern PagePos D_0023A450[2];
extern char *D_0023A784;
char **get_hdd_install_msg_group(s32 a);
void func_0054D050(void);

/* A page of the demo: its boxes, the bar (page 10 has none), the two prompts and the heading. */
void func_0054CEC0(void) {
    MenuText bar;
    MenuText *t;
    f32 len;
    s32 i;
    s32 width;
    char **msg;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    func_0054BFF0(D_0055A310, 0xF, -1);
    if (D_0023BE44->page != 10) {
        len = D_0023BE44->percent;
        if (len < 0.0f) {
            len = 0.0f;
        }
        for (t = D_0055A3D0, i = 0; i < 3; i++, t++) {
            func_0054BFF0(t, 1, -1);
        }
        bar = *t;
        bar.w = D_00239CC8 * len;
        func_0054BFF0(&bar, 1, -1);
        func_0054D050();
        msg = get_hdd_install_msg_group(9);
        set_active_font_cursor_xy(D_0023A450[0].x, D_0023A450[0].y);
        func_001B43C0(msg[0]);
        set_active_font_cursor_xy(D_0023A450[1].x, D_0023A450[1].y);
        func_001B43C0(msg[1]);
    }
    set_font_line_and_advance_size(0x18);
    width = strlen(D_0023A784);
    set_active_font_cursor_xy((0x280 - width * 12) / 2, 0x32);
    func_001B43C0(D_0023A784);
}

/* A count as a page shows it (at most 9999). */
static inline s32 PageCount(s32 n) {
    /* match: written as a self-assigning ternary the branch keeps its delay slot empty. */
    n = n > 9999 ? 9999 : n;
    return n;
}

extern char D_00563F80[][0x100];    /* the record page's lines */
extern char *D_002167B0[];           /* per scenario, two pieces of its name */
extern char *D_00216790[];
extern char *D_00216770[];
extern char *D_0055B200[];           /* the four columns' headings */
extern u8 D_00306645[];
extern f32 D_00239CC0;
extern char D_00560FA0[];
extern char D_00560FC0[];
extern char D_00560FD8[];
extern char D_00560FF0[];
extern char D_00561010[];
extern char D_00561020[];
extern char D_00561040[];
extern char D_00561080[];
extern char D_005610C0[];
extern char D_00561100[];
extern char D_00561118[];
extern char D_00561120[];
extern char D_00561138[];
extern char D_00561140[];
extern char D_00561158[];
extern char D_00561168[];
extern char D_00561178[];
extern char D_00561188[];
extern char D_00561198[];
extern char D_005611B0[];
extern char D_005613B0[];
extern char D_005613E0[];
extern char D_00561408[];
extern char D_00561410[];
extern char D_00561438[];
extern char D_00561448[];
extern char D_00561458[];
extern char D_00561468[];
extern char D_00561480[];
extern char D_005614B0[];
extern char D_005614E0[];
extern char D_00561500[];
extern char D_00561520[];
extern char D_00561540[];
extern char D_005611E0[];
extern char D_00561210[];
extern char D_00561240[];
extern char D_00561260[];
extern char D_00561290[];
extern char D_005612B0[];
extern char D_005612F0[];
extern char D_00561330[];
extern char D_00561370[];
extern char D_00561390[];
extern char D_005613A0[];
extern char D_005617C0[];
extern char D_005617F0[];
extern char D_00561820[];
extern char D_00561850[];
extern char D_00561860[];
extern char D_00561870[];
extern char D_00561880[];
extern char D_00561890[];
extern char D_005618A0[];
extern char D_005618B0[];
extern char D_005618C0[];
char *strcpy(char *to, const char *from);
s32 sprintf(char *s, const char *f, ...);
char *decode_event_list_text(s32 file, s32 item);  /* an item's name */
char *decode_special_item_text(s32 n);                /* a description's name */
void func_0034D2B0(u8 n, u8 *out);
void func_0034D3C0(u8 n, u8 *out);
void func_0034D120(u8 n, u8 *out);
s8 func_0034D020(u8 n);
u8 func_0034D4C0(u8 n);

/* match: a count capped at 9999, read twice (a local instead changes the register use). */
#define CAP9999(n) ((n) > 9999 ? 9999 : (n))

/* A bit per description found, for D_00306645. */
#define FOUND(n) (D_00301D60.unk24[D_00306645[0]][(n) / 32] & (1 << ((n) % 32)))

/* A group of 20 descriptions: its heading, then the ones found. */
#define FOUND_GROUP(heading, first)                                                 \
    strcpy(D_00563F80[line], heading);                                              \
    for (j = (first); j < (first) + 20; j++) {                                      \
        if (FOUND(j)) {                                                             \
            line++;                                                                 \
            sprintf(D_00563F80[line], D_005613A0, decode_special_item_text(j));                \
        }                                                                           \
    }

/* The record pages, each filling D_00563F80's lines for one file's block of the save and returning how
   many there are. First: the play time, the money, the share of each kind of enemy beaten, the
   distance, the items, the shares of func_0034D120 and func_0034D4C0. */
#pragma push
#pragma optimization_level 4
static inline s32 PlayPage(s32 file) {
    u8 pct[9];
    u32 t;
    s32 h;
    s32 m;
    u32 money;
    f32 dist;

    memset(D_00563F80, 0, 0x40000);
    strcpy(D_00563F80[0], D_00560FA0);
    strcpy(D_00563F80[1], D_00560FC0);
    t = D_00301D60.file[file].unk0;
    t = t > 0x405F7DFFU ? 0x405F7DFF : t;
    h = (s32)t / 108000;
    m = (s32)(t - h * 108000) / 1800;
    sprintf(D_00563F80[2], D_00560FD8, h, m);
    strcpy(D_00563F80[4], D_00560FF0);
    money = D_00301D60.unk41B4;
    money = money > 9999999U ? 9999999 : money;
    sprintf(D_00563F80[5], D_00561010, money);
    strcpy(D_00563F80[7], D_00561020);
    func_0034D2B0(file, pct);
    sprintf(D_00563F80[8], D_00561040, pct[0], pct[1], pct[2]);
    sprintf(D_00563F80[9], D_00561080, pct[3], pct[4], pct[5]);
    sprintf(D_00563F80[10], D_005610C0, pct[6], pct[7], pct[8]);
    strcpy(D_00563F80[12], D_00561100);
    dist = (f32)D_00301D60.file[file].unk4 / (f32)100000;
    if (dist > 9999.999f) {
        dist = 9999.999f;
    }
    sprintf(D_00563F80[13], D_00561118, dist);
    strcpy(D_00563F80[15], D_00561120);
    sprintf(D_00563F80[16], D_00561138, func_0034D020(file));
    strcpy(D_00563F80[18], D_00561140);
    func_0034D120(file, pct);
    sprintf(D_00563F80[19], D_00561158, pct[0]);
    sprintf(D_00563F80[20], D_00561168, pct[1]);
    sprintf(D_00563F80[21], D_00561178, pct[2]);
    sprintf(D_00563F80[22], D_00561188, pct[3]);
    sprintf(D_00563F80[23], D_00561198, pct[4]);
    strcpy(D_00563F80[25], D_005611B0);
    sprintf(D_00563F80[26], D_00561138, func_0034D4C0(file));
    return 27;
}

/* Returns the first play-record page (calls PlayPage with 1). */
s32 func_0054D8D0(void) {
    return PlayPage(1);
}
#pragma pop

/* Each of the five scenarios' two counts, its records' nine counts in four columns, and its items. */
static inline s32 ScenarioPage(s32 file) {
    s32 v[9];
    s32 line;
    s32 i;
    s32 j;
    s32 k;

    memset(D_00563F80, 0, 0x40000);
    line = 0;
    strcpy(D_00563F80[0], D_005611E0);
    line++;
    strcpy(D_00563F80[line], D_00561210);
    for (i = 0; i <= 4; i++) {
        if (D_00301D60.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            s32 a;
            s32 b;

            line++;
            a = CAP9999(D_00301D60.file[file].record[i].unk2);
            b = CAP9999(D_00301D60.file[file].record[i].unk0);
            sprintf(D_00563F80[line], D_00561240, D_002167B0[i], D_00216790[i], a, b);
        }
    }
    line += 2;
    strcpy(D_00563F80[line], D_00561260);
    for (i = 0; i <= 4; i++) {
        if (D_00301D60.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 9; k++) {
                    v[k] = CAP9999(D_00301D60.file[file].record[i].count[k][j]);
                }
                line++;
                sprintf(D_00563F80[line], D_00561290, D_002167B0[i], D_00216770[i], D_0055B200[j]);
                line++;
                sprintf(D_00563F80[line], D_005612B0, v[0], v[1], v[2]);
                line++;
                sprintf(D_00563F80[line], D_005612F0, v[3], v[4], v[5]);
                line++;
                sprintf(D_00563F80[line], D_00561330, v[6], v[7], v[8]);
            }
            line++;
        }
    }
    strcpy(D_00563F80[line + 2], D_00561370);
    line += 3;
    for (i = 0; i <= 4; i++) {
        if (D_00301D60.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(D_00563F80[line], D_00561390, D_002167B0[i], D_00216770[i]);
            line++;
            for (j = 0; j < 0x40; j++) {
                if (D_00301D60.itemBits[i][j >> 5] & (1 << (j & 0x1F))) {
                    sprintf(D_00563F80[line], D_005613A0, decode_event_list_text(i, j));
                    line++;
                }
            }
        }
        line++;
    }
    return line;
}

/* Returns the single-player scenario clear records page. */
s32 format_single_play_scenario_clear(void) {
    return ScenarioPage(1);
}

/* The use of items (func_0034D3C0's shares) and the file's six counts. */
static inline s32 ItemPage(s32 file) {
    u8 pct[4];

    memset(D_00563F80, 0, 0x40000);
    strcpy(D_00563F80[0], D_005613B0);
    strcpy(D_00563F80[1], D_005613E0);
    sprintf(D_00563F80[2], D_00561408, PageCount(D_00301D60.file[file].unk1CBC[0]));
    strcpy(D_00563F80[4], D_00561410);
    func_0034D3C0(file, pct);
    sprintf(D_00563F80[5], D_00561438, pct[0]);
    sprintf(D_00563F80[6], D_00561448, pct[1]);
    sprintf(D_00563F80[7], D_00561458, pct[2]);
    sprintf(D_00563F80[8], D_00561468, pct[3]);
    strcpy(D_00563F80[10], D_00561480);
    sprintf(D_00563F80[11], D_00561408, PageCount(D_00301D60.file[file].unk1CBC[1]));
    strcpy(D_00563F80[13], D_005614B0);
    sprintf(D_00563F80[14], D_00561408, PageCount(D_00301D60.file[file].unk1CBC[2]));
    strcpy(D_00563F80[16], D_005614E0);
    sprintf(D_00563F80[17], D_00561500, PageCount(D_00301D60.file[file].unk1CBC[3]));
    sprintf(D_00563F80[18], D_00561520, PageCount(D_00301D60.file[file].unk1CBC[4]));
    strcpy(D_00563F80[20], D_00561540);
    sprintf(D_00563F80[21], D_00561408, PageCount(D_00301D60.file[file].unk1CBC[5]));
    return 22;
}

/* Returns the single-player battle records page. */
s32 format_single_play_battle(void) {
    return ItemPage(1);
}

extern char D_00561570[];
extern char D_00561590[];
extern char D_005615C0[];
extern char D_005615D0[];
extern char D_00561600[];
extern char D_00561630[];
extern char D_00561650[];
extern char D_00561680[];
extern char D_005616B0[];
extern char D_005616E0[];
extern char D_00561710[];
extern char D_00561730[];
extern char D_00561760[];
extern char D_00561790[];

/* A line per scenario of file f listed whose records have any of mask's flags. */
#define FLAG_LINES(f, mask)                                                         \
    for (i = 0; i <= 4; i++) {                                                      \
        if (D_00301D60.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            if (D_00301D60.file[f].record[i].unk94 & (mask)) {                      \
                line++;                                                             \
                sprintf(D_00563F80[line], D_005615C0, D_002167B0[i], D_00216770[i]); \
            }                                                                       \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' time k, column c, as hours, minutes and seconds (at most 99 hours). */
#define TIME_LINES(f, heading, k, c)                                                \
    line += 2;                                                                      \
    strcpy(D_00563F80[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (D_00301D60.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = D_00301D60.file[f].record[i].unk4[k][c];                            \
            t = t > 100 * 108000 - 1U ? 100 * 108000 - 1 : t;                       \
            h = (s32)t / 108000;                                                    \
            t -= h * 108000;                                                        \
            m = (s32)t / 1800;                                                      \
            line++;                                                                 \
            sprintf(D_00563F80[line], D_00561630, D_002167B0[i], D_00216790[i], h, m, \
                    (s32)(t - m * 1800) / 30);                                      \
        }                                                                           \
    }

/* A heading, then each of file f's listed scenarios' amount k, column c (at most 9999999). */
#define AMOUNT_LINES(f, heading, k, c)                                              \
    line += 2;                                                                      \
    strcpy(D_00563F80[line], heading);                                              \
    for (i = 0; i <= 4; i++) {                                                      \
        if (D_00301D60.file[f].unk1CC8[i >> 5] & (1 << (i % 32))) {                 \
            t = D_00301D60.file[f].record[i].unk24[k][c];                           \
            t = t > 9999999U ? 9999999 : t;                                         \
            line++;                                                                 \
            sprintf(D_00563F80[line], D_00561710, D_002167B0[i], D_00216790[i], t); \
        }                                                                           \
    }

/* Page 4 of file 1's records: the scenarios with either set of flags, their four times and four
   amounts. */
s32 format_single_play_special_achievement(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(D_00563F80, 0, 0x40000);
    line = 0;
    strcpy(D_00563F80[line], D_00561570);
    line++;
    strcpy(D_00563F80[line], D_00561590);
    FLAG_LINES(1, 0xF);
    line += 2;
    strcpy(D_00563F80[line], D_005615D0);
    FLAG_LINES(1, 0xF0);
    TIME_LINES(1, D_00561600, 0, 0);
    TIME_LINES(1, D_00561650, 1, 0);
    TIME_LINES(1, D_00561680, 2, 0);
    TIME_LINES(1, D_005616B0, 3, 0);
    AMOUNT_LINES(1, D_005616E0, 0, 0);
    AMOUNT_LINES(1, D_00561730, 1, 0);
    AMOUNT_LINES(1, D_00561760, 2, 0);
    AMOUNT_LINES(1, D_00561790, 3, 0);
    return line + 1;
}

/* The descriptions found: each scenario's 20 (from 160), then the first 160 in eight groups. */
static inline s32 FoundPage(s32 file) {
    s32 line;
    s32 i;
    s32 j;
    s32 first;

    memset(D_00563F80, 0, 0x40000);
    line = 0;
    strcpy(D_00563F80[0], D_005617C0);
    strcpy(D_00563F80[1], D_005617F0);
    line += 2;
    for (i = 0; i <= 4; i++) {
        if (D_00301D60.file[file].unk1CC8[i >> 5] & (1 << (i % 32))) {
            sprintf(D_00563F80[line], D_00561390, D_002167B0[i], D_00216770[i]);
            line++;
            first = i * 20 + 160;
            for (j = first; j < first + 20; j++) {
                if (FOUND(j)) {
                    sprintf(D_00563F80[line], D_005613A0, decode_special_item_text(j));
                    line++;
                }
            }
            line++;
        }
    }
    strcpy(D_00563F80[line], D_00561820);
    line++;
    FOUND_GROUP(D_00561850, 0);
    line += 2;
    FOUND_GROUP(D_00561860, 20);
    line += 2;
    FOUND_GROUP(D_00561870, 40);
    line += 2;
    FOUND_GROUP(D_00561880, 60);
    line += 2;
    FOUND_GROUP(D_00561890, 80);
    line += 2;
    FOUND_GROUP(D_005618A0, 100);
    line += 2;
    FOUND_GROUP(D_005618B0, 120);
    line += 2;
    FOUND_GROUP(D_005618C0, 140);
    return line + 1;
}

/* Returns the single-player special item records page. */
s32 format_single_play_special_item(void) {
    return FoundPage(1);
}

/* File 0's pages. */
#pragma push
#pragma optimization_level 4
s32 func_0054F660(void) {
    return PlayPage(0);
}
#pragma pop

/* Returns the network-play scenario clear records page. */
s32 format_network_play_scenario_clear(void) {
    return ScenarioPage(0);
}

/* Returns the network-play battle records page. */
s32 format_network_play_battle(void) {
    return ItemPage(0);
}

extern char D_005618D0[];
extern char D_00561900[];
extern char D_00561940[];
extern char D_00561970[];
extern char D_005619B0[];
extern char D_005619F0[];
extern char D_00561A30[];
extern char D_00561A70[];
extern char D_00561AB0[];
extern char D_00561AF0[];
extern char D_00561B30[];
extern char D_00561B70[];
extern char D_00561BB0[];
extern char D_00561BF0[];
extern char D_00561C30[];
extern char D_00561C70[];

/* Page 4 of file 0's records: as format_single_play_special_achievement, with each time and amount in two columns. */
s32 format_network_play_special_records(void) {
    s32 line;
    s32 i;
    u32 t;
    s32 h;
    s32 m;

    memset(D_00563F80, 0, 0x40000);
    line = 0;
    strcpy(D_00563F80[line], D_00561570);
    line++;
    strcpy(D_00563F80[line], D_00561590);
    FLAG_LINES(0, 0xF);
    line += 2;
    strcpy(D_00563F80[line], D_005615D0);
    FLAG_LINES(0, 0xF0);
    TIME_LINES(0, D_005618D0, 0, 1);
    TIME_LINES(0, D_00561900, 1, 1);
    TIME_LINES(0, D_00561940, 2, 1);
    TIME_LINES(0, D_00561970, 3, 1);
    TIME_LINES(0, D_005619B0, 0, 0);
    TIME_LINES(0, D_005619F0, 1, 0);
    TIME_LINES(0, D_00561A30, 2, 0);
    TIME_LINES(0, D_00561A70, 3, 0);
    AMOUNT_LINES(0, D_00561AB0, 0, 1);
    AMOUNT_LINES(0, D_00561AF0, 1, 1);
    AMOUNT_LINES(0, D_00561B30, 2, 1);
    AMOUNT_LINES(0, D_00561B70, 3, 1);
    AMOUNT_LINES(0, D_00561BB0, 0, 0);
    AMOUNT_LINES(0, D_00561BF0, 1, 0);
    AMOUNT_LINES(0, D_00561C30, 2, 0);
    AMOUNT_LINES(0, D_00561C70, 3, 0);
    return line + 1;
}

/* Returns the network-play special item records page. */
s32 format_network_play_special_item(void) {
    return FoundPage(0);
}

/* Bit `bit` of player who's (-1: the first) two 256-bit sets. */
extern u32 D_00305DF4[][8];
extern u32 D_00305E54[][8];

/* 1 when who (-1: the first) has bit in D_00305DF4. */
s32 test_collection_entry_available_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = D_00305DF4[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* match: these sit above test_collection_entry_purchased_bit's body (as in the original), so they keep their values in saved
   registers across the call. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

extern s32 D_003063F8[];        /* buttons repeating */
extern u16 D_0055B2F0[];         /* per list: its entries */
s32 test_collection_entry_available_bit(s8 who, u16 bit);

/* The records list's controls: up and down move the entry (a page of 16 from unk10), left and right jump
   eight, L1 and R1 change the list; 0x20 opens the record seen or the one bought (a window of its own per
   list), 0x10 leaves. */
void handle_collection_grid_category(MenuState *m) {
    s16 to;
    s16 top;
    u16 n;
    s32 repeat;         /* match: read inside the first test, then reused */
    RecordEntry *list;

    if (D_003063E0[0] & 4 || (repeat = D_003063F8[0]) & 4) {
        if (--m->unk6 < 0) {
            m->unk6 = 0;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->unk10 > m->unk6) {
            m->unk10 -= 8;
        }
    } else if (D_003063E0[0] & 8 || repeat & 8) {
        if (++m->unk6 >= D_0055B2F0[m->unk4]) {
            m->unk6 = D_0055B2F0[m->unk4] - 1;
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        if (m->unk10 + 0x10 <= m->unk6) {
            m->unk10 += 8;
        }
    } else if (D_003063E0[0] & 1 || repeat & 1) {
        to = m->unk6 - 8;
        if (to < 0) {
            to = 0;
            if (m->unk6 / 8 * 8 == 0) {
                to = m->unk6;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->unk6 = to;
        if (m->unk10 > m->unk6) {
            m->unk10 -= 8;
        }
    } else if (D_003063E0[0] & 2 || repeat & 2) {
        n = D_0055B2F0[m->unk4];
        to = m->unk6 + 8;
        if (to >= n) {
            to = n - 1;
            if (to / 8 * 8 == m->unk6 / 8 * 8) {
                to = m->unk6;
            } else {
                request_bank_twelve_sound_by_event(0);
            }
        } else {
            request_bank_twelve_sound_by_event(0);
        }
        m->unk6 = to;
        if (m->unk10 + 0x10 <= m->unk6) {
            m->unk10 += 8;
        }
    } else if (D_003063E0[0] & 0x800) {
        request_bank_twelve_sound_by_event(2);
        if (--m->unk4 < 0) {
            m->unk4 = 4;
        }
        n = D_0055B2F0[m->unk4];
        if (m->unk6 >= n) {
            if (n > 0) {
                m->unk6 = n - 1;
            } else {
                m->unk6 = 0;
            }
        }
        if (D_0055B2F0[m->unk4] < 0x10) {
            m->unk10 = 0;
        } else {
            top = m->unk6 / 8 * 8;
            if (top + 8 >= D_0055B2F0[m->unk4]) {
                m->unk10 = top - 8;
            } else {
                m->unk10 = top;
            }
        }
    } else if (D_003063E0[0] & 0x400) {
        request_bank_twelve_sound_by_event(2);
        if (++m->unk4 > 4) {
            m->unk4 = 0;
        }
        n = D_0055B2F0[m->unk4];
        if (m->unk6 >= n) {
            if (n > 0) {
                m->unk6 = n - 1;
            } else {
                m->unk6 = 0;
            }
        }
        if (D_0055B2F0[m->unk4] < 0x10) {
            m->unk10 = 0;
        } else {
            top = m->unk6 / 8 * 8;
            if (top + 8 >= D_0055B2F0[m->unk4]) {
                m->unk10 = top - 8;
            } else {
                m->unk10 = top;
            }
        }
    }
    if (D_003063E0[0] & 0x20) {
        list = D_0055C080[m->unk4];
        if (test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
            switch (m->unk4) {
            case 0:
                m->unk1 = 4;
                break;
            case 1:
                m->unk1 = 5;
                break;
            case 2:
                m->unk1 = 6;
                break;
            case 3:
                m->unk1 = 7;
                break;
            }
            m->step = 0;
            m->sub = 0;
        } else if (D_0055B2F0[m->unk4] > 0 && test_collection_entry_available_bit(list[m->unk6].who, list[m->unk6].bit)) {
            m->unk1 = 3;
            m->step = 0;
            m->sub = 0;
        }
        request_bank_twelve_sound_by_event(1);
    } else if (D_003063E0[0] & 0x10) {
        m->unk1 = 8;
        m->step = 0;
        request_bank_twelve_sound_by_event(7);
    }
}

/* A record's pictures (D_0055CA30 by its id): its pages and each page's picture. */
typedef struct {
    s16 pages;              /* 0x0 */
    s16 moves;              /* 0x2: 0 the first page is shown by itself */
    s16 pic[1];             /* 0x4 */
} RecordPics;
typedef struct {
    s16 page;
    s16 unk2;
} RecordPage;
extern RecordPics *D_0055CA30[];
extern RecordPage D_005A4082[];
void play_collection_audio_descriptor(s32 pic);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void build_purchased_sound_collection_rows(MenuState *m);
void draw_collection_sound_browser_track_rows(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
void request_bank_twelve_sound_by_event(s32 id);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
extern s32 D_003063E0[];
extern s32 D_003063F8[];

/* The record window: opens, picks a record (unk2D from unk2E) and turns its pages (D_005A4082), shows one
   (a movie or a picture) with 0x20, and closes. */
void run_collection_purchased_soundtrack(MenuState *m) {
    s32 pad;
    RecordPics *r;

    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        m->unk39 = 0;
        build_purchased_sound_collection_rows(m);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        switch (m->sub) {
        case 0:
            pad = D_003063E0[0] | D_003063F8[0];
            if (pad & 1) {
                if (m->cursor > 0) {
                    m->cursor--;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = 0;
                }
                if (m->first > m->cursor) {
                    if (--m->first < 0) {
                        m->first = 0;
                    }
                }
            } else if (pad & 2) {
                if (m->cursor < m->lines - 1) {
                    m->cursor++;
                    request_bank_twelve_sound_by_event(0);
                } else {
                    m->cursor = m->lines - 1;
                }
                if (m->first + 4 <= m->cursor) {
                    m->first++;
                }
            }
            r = D_0055CA30[(s16)D_005A4080[m->cursor].id];
            pad = D_003063E0[0] | D_003063F8[0];
            if (pad & 4) {
                request_bank_twelve_sound_by_event(2);
                if (--D_005A4082[m->cursor].page < 0) {
                    D_005A4082[m->cursor].page = r->pages - 1;
                }
            } else if (pad & 8) {
                request_bank_twelve_sound_by_event(2);
                if (++D_005A4082[m->cursor].page >= r->pages) {
                    D_005A4082[m->cursor].page = 0;
                }
            }
            if (D_003063E0[0] & 0x20) {
                request_bank_twelve_sound_by_event(1);
                m->unk30[4] = 1;
                r = D_0055CA30[(s16)D_005A4080[m->cursor].id];
                if (r->moves == 0) {
                    m->sub++;
                    m->unk39 = 1;
                    configure_stream_channel_level_ramp(0, 0, 0xA);
                    m->wait = 0xF;
                } else {
                    play_collection_audio_descriptor(r->pic[D_005A4082[m->cursor].page]);
                }
            } else if (D_003063E0[0] & 0x10) {
                request_bank_twelve_sound_by_event(7);
                m->step++;
                m->sub = 0;
                m->wait = 5;
            }
            break;
        case 1:
            if (--m->wait <= 0) {
                m->sub++;
                play_collection_audio_descriptor(D_0055CA30[(s16)D_005A4080[m->cursor].id]->pic[D_005A4082[m->cursor].page]);
            }
            break;
        case 2:
            if (D_003063E0[0] & 0x30) {
                m->sub++;
                m->wait = 0xF;
                configure_stream_channel_level_ramp(0, 0, 0x14);
            }
            break;
        case 3:
            if (--m->wait <= 0) {
                m->sub = 0;
                m->unk39 = 0;
            }
            break;
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
            if (m->unk30[4]) {
                play_collection_audio_descriptor(0);
            }
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4]) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_sound_browser_track_rows(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 4);
}

extern s16 D_0055C410[][5];     /* per record id: for bits below 0xC a bit and its byte in D_00301D60.unk4; else
                                   up to five bits of the words at unk4 + 8 (-1 ends) */
/* The save's words from 0xC, as the records mark them. */
typedef struct {
    u8 unk0[0xC];
    u32 unkC[6];
} SaveWords;

void func_001D6CD0(void);
void cancel_profile_fade_clear_fullscreen(void);
void unregister_render_callback(void (*fn)(void));
void draw_queued_messages(void);
void func_001C0940(s32 a, s32 b);
s32 func_001C0C20(void);

/* Leaving the records: marks what the records seen unlock (the second and fifth lists), then saves. */
void apply_purchased_collection_unlocks(MenuState *m) {
    RecordEntry *list;
    u16 *bit;
    RecordEntry *e;
    u16 i;
    u16 k;
    s16 n;
    s32 v;
    u16 *id;

    switch (m->step) {
    case 0:
        list = D_0055C080[1];
        for (i = 0; i < 0x1F; i++) {
            e = &list[i];
            bit = &e->bit;      /* match: bit and id read through pointers */
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                if (*bit < 0xC) {
                    D_00301D60.unk4[D_0055C410[e->id][1]] |= (u8)(1 << D_0055C410[e->id][0]);
                } else {
                    for (id = &e->id, k = 0; k < 5; k++) {
                        v = D_0055C410[*id][k];
                        if (v < 0) {
                            break;
                        }
                        n = v;
                        ((SaveWords *)&D_00301D60)->unkC[n >> 5] |= 1 << (n % 32);
                    }
                }
            }
        }
        list = D_0055C080[4];
        for (i = 0; i < 4; i++) {
            e = &list[i];
            bit = &e->bit;
            if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                switch (*bit) {
                case 0xAB:
                    D_00301D60.unk4[0x1F] |= 4;
                    break;
                case 0xAC:
                    D_00301D60.unk4[0x1F] |= 8;
                    break;
                case 0xAF:
                    D_00301D60.unk4[0x1B] |= 4;
                    break;
                case 0xB0:
                    D_00301D60.unk4[0x1B] |= 1;
                    break;
                }
            }
        }
        if (m->unk3A) {
            m->step++;
        } else {
            m->step = 3;
        }
        m->wait = 0xA;
        stop_three_stream_channels();
        func_001D6CD0();
        unregister_render_callback(draw_queued_messages);
        cancel_profile_fade_clear_fullscreen();
        break;
    case 1:
        if (--m->wait == 0) {
            func_001C0940(2, 1);
            m->step++;
        }
        break;
    case 2:
        if (!func_001C0C20()) {
            m->step++;
        }
        break;
    case 3:
        m->unk0++;
        m->step = 0;
        break;
    }
}

/* The same in D_00305E54 (the records seen). Static in the original (its callers keep registers over it); the
   callers still in asm reach it at its address. */
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit) {
    u8 w;
    u32 word;

    if (who == -1) {
        w = 0;
    } else {
        w = who;
    }
    word = D_00305E54[w][(u32)bit >> 5];
    if (word & (1 << (bit & 0x1F))) {
        return 1;
    }
    return 0;
}

/* Draws n boxes (the items' places) shaded with four corner colours. */
typedef struct {
    s16 r[4];           /* x0, y0, x1, y1 */
    u32 c[4];
} Box4;
void emit_four_color_screen_rectangle_as_gouraud_triangle_strip(Box4 *b);

/* Draws a coloured rectangle for each of n menu text boxes. */
void func_00557AF0(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3) {
    Box4 b;
    s32 i;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *p3;

    for (i = 0, y0 = &b.r[1], x1 = &b.r[2], y1 = &b.r[3], p0 = &b.c[0], p1 = &b.c[1], p2 = &b.c[2], p3 = &b.c[3];
         i < n; i++, t++) {
        b.r[0] = t->x;
        *y0 = t->y;
        *x1 = b.r[0] + t->w;
        *y1 = *y0 + t->h;
        *p0 = c0;
        *p1 = c1;
        *p2 = c2;
        *p3 = c3;
        emit_four_color_screen_rectangle_as_gouraud_triangle_strip(&b);
    }
}

/* A white box at D_0055FBC0[k] that shrinks to its centre as f closes (a quarter of its width per hold
   step, a third of its height per wait step, 2 high at last), drawn in f's alpha. */
typedef struct {
    u16 x, y, w, h;
} MenuRect;
extern MenuRect D_0055FBC0[];

/* The yes/no window over the records (unk35 2: with the cursor and the question). */
void draw_collection_return(MenuState *m) {
    MenuText t;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&D_0055CE00[116], D_0055CA80, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&D_0055CE00[116], D_0055CA80, 9, -1);
        t = D_0055CE00[63];
        t.y = 0xDC;
        if (m->unk5 != 0) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        create_text_message_unless_suppressed(0, 0x80, 0xC8, 1, 0x14, D_0055FAA0[2]);
        create_text_message_unless_suppressed(0, 0xEE, 0xDC, 1, 0x14, D_0055FAA0[3]);
        create_text_message_unless_suppressed(0, 0x16E, 0xDC, 1, 0x14, D_0055FAA0[4]);
        break;
    }
}

void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
#ifdef NON_MATCHING   /* register allocation and the width test's block order differ (the original keeps the width in a1 across both arms) */
/* Draws the collection screen's popup frame, growing it from a thin line to its full size as it opens. */
void draw_collection_animated_modal_frame(MenuFade *f, u8 k) {
    MenuText t;
    u16 cw;
    u16 ch;
    u16 w;
    u16 h;
    u16 x;
    u16 y;

    if (f->alpha != 0) {
        cw = D_0055FBC0[k].w;
        if (f->hold >= 4) {
            w = 0;
        } else {
            w = cw - (u16)(((u32)cw >> 2) * f->hold);
        }
        x = (u16)(((u32)cw >> 1) + D_0055FBC0[k].x) - ((u32)w >> 1);
        ch = D_0055FBC0[k].h;
        if (f->wait >= 3) {
            h = 2;
        } else {
            h = ch - (u16)(ch / 3 * f->wait);
        }
        y = (u16)(((u32)ch >> 1) + D_0055FBC0[k].y) - ((u32)h >> 1);
        t.w = w;
        t.x = x;
        t.h = h;
        t.y = y;
        t.id = 0;
        t.kind = 1;
        t.flip = 0;
        draw_collection_layout_sprites(&t, D_0055CA80, 1, (f->alpha << 24) | 0xFFFFFF);
    }
}
#endif

/* A list's scroll bar for page kind (0-4): its line count (0x158), the bar's share of 200 (13 lines show) and
   its step per line. */
typedef struct {
    u8 unk0[0x158];
    s32 lines;          /* 0x158 */
    u8 unk15C[0x170 - 0x15C];
    f32 bar;            /* 0x170 */
    f32 step;           /* 0x174 */
} MenuList;
s32 func_0054D8D0(void);
s32 format_single_play_battle(void);
s32 format_single_play_scenario_clear(void);
s32 format_single_play_special_achievement(void);
s32 format_single_play_special_item(void);

/* Builds the records page of a single-play category and sets its scroll bar from the number of lines. */
void build_single_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054D8D0();
        break;
    case 1:
        n = format_single_play_battle();
        break;
    case 2:
        n = format_single_play_scenario_clear();
        break;
    case 3:
        n = format_single_play_special_achievement();
        break;
    case 4:
        n = format_single_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* A list's scroll bar: n = shown - total lines (at least 1) pieces of text 103, 8 apart, from y plus pos's
   share of the free height. */

/* Draws the collection screen's scrollbar as a stack of segments at the scroll position. */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height) {
    MenuText t = D_0055CE00[103];
    s16 n;
    s16 i;
    s16 *ty;

    t.x = x;
    n = shown - total;
    if (n <= 0) {
        n = 1;
    }
    ty = &t.y;
    *ty = pos * ((f32)(height - n * 8) / total);
    *ty += y;
    for (i = 0; i < n; i++) {
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        *ty += 8;
    }
}

extern char D_005A3F80[];           /* the count being formatted */
extern char *D_0055FB40[];          /* its digits (full width) */
extern char *D_0055FB3C[];          /* and what goes before it */
extern char *D_0055FA50[];          /* per record id: its name */
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);

/* A record's pages (14 bytes). */
typedef struct {
    s16 id;             /* the picture (D_0055DF90) */
    s16 n;              /* its sprites */
} PagePic;
typedef struct {
    u16 count;          /* 0x0: pages */
    PagePic page[3];    /* 0x2 */
} RecordPages;          /* 0xE */
extern RecordPages D_0055C0A0[];
extern MenuText D_0055DF90[];
extern MenuFont D_0055DCA0[];

/* A record's page drawn, with the page's number and the pages in all. */
void draw_record_page_fraction(MenuState *m) {
    MenuText t;
    s32 v;
    s16 *x;
    s16 x0;

    draw_collection_layout_sprites(&D_0055DF90[D_0055C0A0[m->unk24].page[m->unk26].id], D_0055DCA0,
                  D_0055C0A0[m->unk24].page[m->unk26].n, -1);
    draw_collection_layout_sprites(&D_0055CE00[84], D_0055CA80, 2, -1);
    draw_collection_layout_sprites(&D_0055CE00[86], D_0055CA80, 2, -1);
    t = D_0055CE00[102];
    x = &t.x;
    v = m->unk20;
    x0 = *x;
    if (v <= 0) {
        v = 0;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
    *x = x0 - 0x30;
    if (m->unk22 <= 0) {
        v = 0;
    } else {
        v = m->unk22;
    }
    do {
        t.id = v % 10 + 0x15;
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        *x -= 0x10;
        v /= 10;
    } while (v > 0);
}

extern MenuText D_0055E400[];       /* per record: its picture */
extern MenuFont D_0055E280[];
extern char **D_0055F610[];         /* per record: its text's lines, NULL-ended */
extern char **D_0055F880[];         /* per record: its second text */
extern char *D_0055F900[];

extern char *D_0055FB28[];      /* before a line and the cost: full width spaces */
extern char **D_0055F0B0[];     /* per record bit: its text's lines, NULL ends */
extern char D_005A3F80[];
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);

/* The record's window over the records (unk35 2: with the yes/no cursor, the question, the record's text and
   cost), and the not-enough-points message (unk36). */
void draw_collection_purchase_yes_no_price(MenuState *m) {
    MenuText t;
    char tmp[0x100];
    char **line;
    s32 cost;
    s16 y;
    s16 x;
    RecordEntry *list;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&D_0055CE00[48], D_0055CA80, 9, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&D_0055CE00[48], D_0055CA80, 9, -1);
        t = D_0055CE00[63];
        if (m->unk5) {
            t.x += 0x80;
        }
        draw_collection_layout_sprites(&t, D_0055CA80, 1, -1);
        create_text_message_unless_suppressed(0, 0x80, 0xE8, 1, 0x14, D_0055FAA0[6]);
        create_text_message_unless_suppressed(0, 0xEE, 0xFC, 1, 0x14, D_0055FAA0[3]);
        create_text_message_unless_suppressed(0, 0x16E, 0xFC, 1, 0x14, D_0055FAA0[4]);
        list = D_0055C080[m->unk4];
        for (line = D_0055F0B0[list[m->unk6].bit], y = 0xA8; *line != NULL; line++, y += 0x14) {
            strcpy(D_005A3F80, D_0055FB28[0]);
            strcat(D_005A3F80 + 4, *line);
            create_text_message_unless_suppressed(0, 0x78, y, 1, 0x14, D_005A3F80);
        }
        create_text_message_unless_suppressed(0, 0x1E0, 0xA8, 1, 0x14, D_0055FAA0[13]);
        cost = list[m->unk6].cost;
        x = 0x1CC;
        if (cost <= 0) {
            cost = 0;
        }
        D_005A3F80[0] = 0;
        do {
            strcpy(tmp, D_005A3F80);
            strcpy(D_005A3F80, D_0055FB40[(s16)(cost % 10)]);
            strcat(D_005A3F80, tmp);
            x -= 0x14;
            cost /= 10;
        } while (cost > 0);
        strcpy(tmp, D_005A3F80);
        strcpy(D_005A3F80, D_0055FB28[0]);
        strcat(D_005A3F80, tmp);
        create_text_message_unless_suppressed(0, x, 0xA8, 0, 0x14, D_005A3F80);
        break;
    }
    if (m->unk36) {
        draw_collection_layout_sprites(&D_0055CE00[57], D_0055CA80, 6, -1);
        create_text_message_unless_suppressed(0, 0x148, 0x114, 1, 0x14, D_0055FAA0[1]);
    }
}

/* The record window drawn (unk35 1: without its text). */
void draw_collection_costume_preview(MenuState *m) {
    char **line;
    s16 y;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&D_0055CE00[64], D_0055CA80, 0xB, -1);
        draw_collection_layout_sprites(&D_0055CE00[129], D_0055CA80, 1, -1);
        draw_collection_layout_sprites(&D_0055E400[m->unk6], D_0055E280, 1, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&D_0055CE00[64], D_0055CA80, 0xB, -1);
        draw_collection_layout_sprites(&D_0055CE00[129], D_0055CA80, 1, -1);
        draw_collection_layout_sprites(&D_0055E400[m->unk6], D_0055E280, 1, -1);
        for (line = D_0055F610[m->unk6], y = 0x74; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = D_0055F880[m->unk6], y = 0xEA; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        for (line = D_0055F900, y = 0x138; *line != NULL; line++, y += 0x14) {
            create_text_message_unless_suppressed(0, 0x158, y, 1, 0x14, *line);
        }
        break;
    }
}

/* The record list window (unk35 1: without its list): the picked line lit with its scroll bar,
   four records with the number of times each was seen, and the prompts. */
#pragma push
#pragma opt_loop_invariants off
void draw_collection_sound_browser_track_rows(MenuState *m) {
    RecordLine *r;
    s16 total;
    MenuText t;
    u16 i;
    s16 n;
    char num[0x100];
    s16 x;
    s32 y;
    s8 k;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&D_0055CE00[88], D_0055CA80, 0xB, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&D_0055CE00[88], D_0055CA80, 3, -1);
        if (m->unk39 == 0) {
            t = D_0055CE00[105];
            t.y += (s16)((m->cursor - m->first) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = D_0055CE00[125];
            t.y += (s16)((m->cursor - m->first) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
        }
        draw_collection_layout_sprites(&D_0055CE00[91], D_0055CA80, 8, -1);
        total = m->lines - 4;
        if (total < 0) {
            total = 0;
        }
        draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->first, 0x38);
        for (i = 0; i < 4; i++) {
            k = m->first + i;
            if (k >= m->lines) {
                break;
            }
            r = &D_005A4080[k];
            y = i * 24 + 0xA9;
            create_text_message_unless_suppressed(0, 0xAE, y, 1, 0x14, D_0055FA50[(s16)r->id]);
            n = r->unk2;
            x = 0x1AA;
            if (n < 0) {
                n = 0;
            }
            n++;
            D_005A3F80[0] = 0;
            do {
                strcpy(num, D_005A3F80);
                strcpy(D_005A3F80, D_0055FB40[(s16)(n % 10)]);
                strcat(D_005A3F80, num);
                x -= 0x14;
                n /= 10;
            } while (n > 0);
            strcpy(num, D_005A3F80);
            strcpy(D_005A3F80, D_0055FB3C[0]);
            strcat(D_005A3F80, num);
            create_text_message_unless_suppressed(0, x, y, 0, 0x14, D_005A3F80);
        }
        draw_collection_layout_sprites(&D_0055CE00[110], D_0055CA80, 4, -1);
        create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, D_0055FAA0[7]);
        create_text_message_unless_suppressed(0, 0x128, 0x108, 1, 0x12, D_0055FAA0[8]);
        create_text_message_unless_suppressed(0, 0xBC, 0x118, 1, 0x12, D_0055FAA0[18]);
        create_text_message_unless_suppressed(0, 0x154, 0x118, 1, 0x12, D_0055FAA0[10]);
        break;
    }
}
#pragma pop

/* The same for the second set of pages. */
s32 func_0054F660(void);
s32 format_network_play_battle(void);
s32 format_network_play_scenario_clear(void);
s32 format_network_play_special_records(void);
s32 format_network_play_special_item(void);

/* Builds the records page of a network-play category and sets its scroll bar from the number of lines. */
void build_network_play_record_page(MenuList *l, s32 kind) {
    s32 n;
    f32 r;

    switch (kind) {
    case 0:
        n = func_0054F660();
        break;
    case 1:
        n = format_network_play_battle();
        break;
    case 2:
        n = format_network_play_scenario_clear();
        break;
    case 3:
        n = format_network_play_special_records();
        break;
    case 4:
        n = format_network_play_special_item();
        break;
    }
    if (n <= 13) {
        r = 0.0f;
    } else {
        r = 13.0f / n;
    }
    if (n - 13 <= 0) {
        l->bar = 200.0f;
        l->step = 0.0f;
    } else {
        l->bar = 200.0f * r;
        l->step = (200.0f - l->bar) / ((f32)(n - 1) - 12.0f);
    }
    l->lines = (s16)n;
}

/* A menu screen's step: fades in (state 0x30), then goes on. */
void open_collection_purchase_modal_animation(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
        m->step++;
        m->sub = 0;
    }
}

/* Fades out, then resets the cursor. */
void close_collection_purchase_modal(MenuState *m) {
    if (m->sub == 0) {
        m->sub++;
        ((MenuFade *)m)->state = 0;
    }
    if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
        return_collection_to_interactive((u8 *)m);
    }
}

extern MenuText D_0055D3E8[];

/* The help line: three texts and three button pictures. */
void draw_collection_catalogue_navigation(MenuState *m) {
    draw_collection_layout_sprites(D_0055D3E8, D_0055CA80, 3, -1);
    create_text_message_unless_suppressed(0, 0xC8, 0x1A8, 1, 0x12, D_0055FAA0[15]);
    create_text_message_unless_suppressed(0, 0x160, 0x1A8, 1, 0x12, D_0055FAA0[16]);
    create_text_message_unless_suppressed(0, 0x1B8, 0x1A8, 1, 0x12, D_0055FAA0[17]);
}

extern void (*D_0055FB68[])(MenuState *m);
extern char **D_0055F0B0[];     /* per record bit: its text's lines, NULL ends */
extern char *D_0055FAB4[];
extern char *D_0055FAD8[];      /* the cost's unit */
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);

/* The record's page: its step, the menu's drawing, the record's text when it is bought or seen, a note
   when seen, and otherwise its cost in full width digits (up to six). */
void update_collection_catalogue(MenuState *m) {
    char **line;
    RecordEntry *list;
    s16 y;
    s16 x;
    s32 cost;
    u16 i;
    s32 limit;
    char out[0x40];
    char tmp[0x40];

    D_0055FB68[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_catalogue_navigation(m);
    list = D_0055C080[m->unk4];
    line = D_0055F0B0[list[m->unk6].bit];
    if (!test_collection_entry_available_bit(list[m->unk6].who, list[m->unk6].bit) && !test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
        return;
    }
    for (y = 0x12C; *line != NULL; line++, y += 0x14) {
        create_text_message_unless_suppressed(0, 0x1C, y, 1, 0x14, *line);
    }
    if (test_collection_entry_purchased_bit(list[m->unk6].who, list[m->unk6].bit)) {
        create_text_message_unless_suppressed(0, 0x124, 0x168, 1, 0x14, D_0055FAB4[0]);
    }
    cost = list[m->unk6].cost;
    for (limit = 1, i = 0; i < 6; i++) {
        limit *= 10;
    }
    if (!(cost < limit)) {
        cost = limit - 1;
    }
    out[0] = 0;
    x = 0x120;
    do {
        strcpy(tmp, out);
        strcpy(out, D_0055FB40[cost % 10]);
        strcat(out, tmp);
        x -= 0x14;
        cost /= 10;
    } while (cost > 0);
    strcat(out, D_0055FAD8[0]);
    create_text_message_unless_suppressed(0, x, 0x12C, 1, 0x14, out);
}

void clear_voice_archive_slot_bytes(void);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void clear_ui_render_state_and_register(void);
void func_001BA7A0(s32 n);
void func_0034AB10(void);
void func_0034ABE0(void);
void func_005549E0(void);
void build_purchased_picture_page_counts(MenuState *m);
void step_purchased_picture_pages(MenuState *m, s32 up);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void draw_collection_purchase_yes_no_price(MenuState *m);
void draw_record_page_fraction(MenuState *m);
void set_collection_entry_purchased_bit(s8 who, u16 bit);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
static s32 test_collection_entry_purchased_bit(s8 who, u16 bit);

/* Runs the screen's step, and while it shows the records (screens 2-7) restarts the movie every 30 minutes. */
void dispatch_collection_state(u8 *s) {
    MenuState *m = (MenuState *)s;

    tick_collection_cursor_blink_countdown(m);
    D_0055FAF0[m->unk1](s);
    if (m->unk1 >= 2 && m->unk1 < 8) {
        if (m->music) {
            m->frames++;
            if (!m->paused) {
                if (m->frames >= 0x1A5E0) {
                    func_0034ABE0();
                    m->paused = 1;
                }
            } else if (m->frames >= 0x1A5EA) {
                func_0034AB10();
                m->frames = 0;
                m->paused = 0;
            }
        } else {
            m->frames = 0;
            m->paused = 0;
        }
    }
}

/* Screen 0: starts the records: 30 frames, the save's number, sound and movie. */
void initialize_collection_menu_points(MenuState *m) {
    m->unk1++;
    m->wait = 30;
    m->unk3A = 0;
    m->value = D_00301D60.value;
    clear_voice_archive_slot_bytes();
    start_ADXT_archive_member(0, 0x43, 0);
    clear_ui_render_state_and_register();
    func_001BA7A0(8);
    func_0034AB10();
    m->music = 1;
    m->frames = 0;
}

/* Screen 1: draws while the wait runs. */
void advance_collection_opening_delay(MenuState *m) {
    if (--m->wait <= 0) {
        m->unk1++;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    func_001BA7A0(8);
}

/* Runs the purchase dialogue's current step and draws the menu: background, heading, entry grid, points and, from
   step 2, the yes/no price box. */
void dispatch_collection_purchase_dialogue(MenuState *m) {
    D_0055FB80[m->step](m);
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    if (m->step >= 2) {
        draw_collection_purchase_yes_no_price(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 0);
    }
}

/* Counts value down to low (button 0x20 at once); then marks the record picked as seen. */
void animate_collection_points_deduction(MenuState *m) {
    RecordEntry *e;

    if ((m->value -= m->rate) <= m->low || (D_003063E0[0] & 0x20)) {
        m->step = 6;
        m->wait = 10;
        D_00301D60.value = m->low;
        m->value = m->low;
        /* match: the address as integers keeps the original's operand order. */
        e = (RecordEntry *)((s32)D_0055C080[m->unk4] + m->unk6 * (s32)sizeof(RecordEntry));
        set_collection_entry_purchased_bit(e->who, e->bit);
        m->unk3A = 1;
    }
    request_bank_twelve_sound_by_event(3);
}

void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void draw_collection_costume_preview(MenuState *m);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);

/* The records' buying question: left/right moves, 0x20 buys the entry when the points cover it
   (setting the count down's speed) or says they don't, 0x20 on "no" and 0x10 go back. */
void handle_collection_purchase_yes_no(MenuState *m) {
    if (D_003063E0[0] & 0xC) {
        m->unk5 ^= 1;
        request_bank_twelve_sound_by_event(0);
    }
    if (D_003063E0[0] & 0x20) {
        if (m->unk5 == 0) {
            RecordEntry *list = D_0055C080[m->unk4];

            if (m->value >= list[m->unk6].cost) {
                m->step++;
                m->low = D_00301D60.value - list[m->unk6].cost;
                m->value = D_00301D60.value;
                m->rate = list[m->unk6].cost / 37;
                if (m->rate < 7) {
                    m->rate = 7;
                } else if (m->rate % 10 < 2) {
                    m->rate += 2;
                }
                request_bank_twelve_sound_by_event(1);
            } else {
                m->step += 2;
                m->wait = 30;
                m->unk36 = 1;
                request_bank_twelve_sound_by_event(8);
            }
        } else {
            m->step = 6;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
    } else if (D_003063E0[0] & 0x10) {
        m->step = 6;
        m->sub = 0;
        m->wait = 5;
        request_bank_twelve_sound_by_event(7);
    }
}

/* The records' message window: opens, waits for 0x10, closes, then back to screen 2. */
void run_collection_costume_information_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->wait = 5;
        m->unk30[3] = 0;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        if (D_003063E0[0] & 0x10) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_costume_preview(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 2);
}

void run_collection_prerecorded_movie(MenuState *m);
void draw_collection_sixteen_entry_grid_with_lock_and_price_state(MenuState *m);
void build_purchased_movie_groups(MenuState *m);
void draw_collection_movie_group_or_clip_list(MenuState *m);
void draw_collection_return(MenuState *m);
void draw_collection_animated_modal_frame(MenuFade *f, u8 k);
u8 animate_collection_modal_open_or_close(MenuFade *f, s32 in);
void request_bank_twelve_sound_by_event(s32 id);
void func_001BA7A0(s32 n);
void start_ADXT_archive_member(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 c);
s32 func_00549210(s32 id);
s32 func_00549550(void);
void func_00549640(void);
s32 func_00549470(void);
void func_0034AB10(void);
void func_0034ABE0(void);
extern s32 D_003063F8[];            /* buttons repeating */
extern u16 D_003065AA[];            /* the room */
/* The records' list window's lists (0x7A bytes each). */
typedef struct {
    s16 n;
    s16 id[0x3C];
} RecordList;
extern RecordList D_005A40C2[];

/* The groups shown (0x7A bytes each; D_005A40C2 views them from count). */
typedef struct {
    s16 id;                 /* 0x0: -1 free */
    s16 count;              /* 0x2 */
    s16 line[0x3B];         /* 0x4 */
} RecordGroup;
extern RecordGroup D_005A40C0[];
extern char *D_0055F910[];      /* per record group: its name */
extern char *D_0055F930[];      /* per record in a group: its name */
void draw_collection_segmented_scrollbar(void *w, s16 x, s16 y, s16 shown, s16 total, s16 pos, s16 height);
void func_00557AF0(MenuText *t, MenuFont *unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3);

/* The grouped records' window (unk35 2): while picking a group (steps 3 and 10), four groups' names, the
   cursor and the two prompts; while picking a record (step 8), four of the group's records. */
void draw_collection_movie_group_or_clip_list(MenuState *m) {
    MenuText t;
    s16 total;
    s32 from;
    u16 i;
    s32 first;
    u16 k;
    s32 id;
    s32 n;

    switch ((u8)m->unk35) {
    case 1:
        draw_collection_layout_sprites(&D_0055CE00[99], D_0055CA80, 3, -1);
        break;
    case 2:
        draw_collection_layout_sprites(&D_0055CE00[99], D_0055CA80, 3, -1);
        if (m->step == 3 || m->step == 0xA) {
            total = m->unk2C - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->unk2A, 0x38);
            first = m->unk2A;
            for (i = 0; i < 4; i++) {
                id = D_005A40C0[first + i].id;
                if (id == -1) {
                    break;
                }
                create_text_message_unless_suppressed(0, 0x12E, i * 24 + 0xA8, 1, 0x14, D_0055F910[(s16)id]);
            }
            t = D_0055CE00[105];
            t.y += (s16)((m->unk28 - m->unk2A) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = D_0055CE00[125];
            t.y += (s16)((m->unk28 - m->unk2A) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(&D_0055CE00[106], D_0055CA80, 2, -1);
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x14, D_0055FAA0[11]);
            create_text_message_unless_suppressed(0, 0x128, 0x108, 1, 0x14, D_0055FAA0[8]);
        } else if (m->step == 8) {
            total = D_005A40C2[m->unk28].n - 4;
            if (total < 0) {
                total = 0;
            }
            draw_collection_segmented_scrollbar(m, 0x204, 0xB8, 7, total, m->unk2B, 0x38);
            from = m->unk2B;
            for (k = 0; k < 4; k++) {
                n = from + k;
                if (!(n < D_005A40C0[m->unk28].count)) {
                    break;
                }
                create_text_message_unless_suppressed(0, 0x100, k * 24 + 0xA8, 1, 0x14, D_0055F930[D_005A40C0[m->unk28].line[n]]);
            }
            t = D_0055CE00[105];
            t.y += (s16)((m->unk29 - m->unk2B) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0, 0xFFFF0000, 0, 0xFFFF0000);
            t = D_0055CE00[125];
            t.y += (s16)((m->unk29 - m->unk2B) * 24);
            func_00557AF0(&t, D_0055CA80, 1, 0xFFFF0000, 0, 0xFFFF0000, 0);
            draw_collection_layout_sprites(&D_0055CE00[108], D_0055CA80, 4, -1);
            create_text_message_unless_suppressed(0, 0x98, 0x108, 1, 0x12, D_0055FAA0[7]);
            create_text_message_unless_suppressed(0, 0x128, 0x108, 1, 0x12, D_0055FAA0[12]);
            create_text_message_unless_suppressed(0, 0xE0, 0x118, 1, 0x12, D_0055FAA0[9]);
            create_text_message_unless_suppressed(0, 0x154, 0x118, 1, 0x12, D_0055FAA0[10]);
        }
        break;
    }
}

/* The records' list window: opens, picks a list (unk28, shown from unk2A), then one of its records
   (unk29 from unk2B), plays it (run_collection_prerecorded_movie), closes. */
void run_collection_purchased_movie_group(MenuState *m) {
    s32 pad;

    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->wait = 5;
        m->unk30[3] = 0;
        m->unk30[4] = 0;
        build_purchased_movie_groups(m);
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step = 8;
            m->sub = 0;
        }
        break;
    case 3:
        pad = D_003063E0[0] | D_003063F8[0];
        if (pad & 1) {
            if (m->unk28 > 0) {
                m->unk28--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk28 = 0;
            }
            if (m->unk2A > m->unk28) {
                if (--m->unk2A < 0) {
                    m->unk2A = 0;
                }
            }
        } else if (pad & 2) {
            if (m->unk28 < m->unk2C - 1) {
                m->unk28++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk28 = m->unk2C - 1;
            }
            if (m->unk2A + 4 <= m->unk28) {
                m->unk2A++;
            }
        }
        if (D_003063E0[0] & 0x20) {
            m->step = 8;
            m->unk2B = 0;
            m->unk29 = 0;
            request_bank_twelve_sound_by_event(1);
        } else if (D_003063E0[0] & 0x10) {
            request_bank_twelve_sound_by_event(7);
            m->step = 10;
            m->sub = 0;
            m->wait = 5;
        }
        break;
    case 8:
        pad = D_003063E0[0] | D_003063F8[0];
        if (pad & 1) {
            if (m->unk29 > 0) {
                m->unk29--;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk29 = 0;
            }
            if (m->unk2B > m->unk29) {
                if (--m->unk2B < 0) {
                    m->unk2B = 0;
                }
            }
        } else if (pad & 2) {
            if (m->unk29 < D_005A40C2[m->unk28].n - 1) {
                m->unk29++;
                request_bank_twelve_sound_by_event(0);
            } else {
                m->unk29 = D_005A40C2[m->unk28].n - 1;
            }
            if (m->unk2B + 4 <= m->unk29) {
                m->unk2B++;
            }
        }
        if (D_003063E0[0] & 0x20) {
            m->step++;
            m->sub = 0;
            m->unk30[4] = 1;
            request_bank_twelve_sound_by_event(1);
        } else if (D_003063E0[0] & 0x10) {
            m->step = 3;
            m->sub = 0;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 9:
        run_collection_prerecorded_movie(m);
        break;
    case 10:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 11:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            if (m->unk30[4] != 0) {
                start_ADXT_archive_member(0, 0x43, 0);
            }
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    if (m->step != 9) {
        draw_collection_background_and_heading(m);
        draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
        draw_collection_reward_points_decimal((MenuNum *)m);
        draw_collection_movie_group_or_clip_list(m);
        draw_collection_animated_modal_frame((MenuFade *)m, 3);
    }
}

/* The records' sound and movie player: stops the menu's movie, plays record unk28/unk29's, waits
   for it (or buttons 0x10 or 0x20), then restarts the menu's movie, back at screen 8. */
void run_collection_prerecorded_movie(MenuState *m) {
    s32 id = D_005A40C2[m->unk28].id[m->unk29];

    switch (m->sub) {
    case 0:
        stop_three_stream_channels();
        func_0034ABE0();
        m->music = 0;
        m->frames = 0;
        m->sub++;
        m->wait = 10;
        break;
    case 1:
        if (--m->wait == 0) {
            m->sub++;
        }
        break;
    case 2:
        if (func_00549210(id) == -1) {
            m->sub = 6;
        } else {
            m->sub++;
            m->wait = 0;
        }
        break;
    case 3:
        if (func_00549550()) {
            m->sub++;
        } else {
            m->wait++;
            if (m->wait > 0x96) {
                func_00549640();
                m->wait = 10;
                m->sub = 4;
            }
        }
        break;
    case 4:
        if (func_00549470()) {
            m->wait = 10;
            m->sub++;
        } else if (D_003063E0[0] & 0x30) {
            func_00549640();
            m->wait = 10;
            m->sub++;
        }
        break;
    case 5:
        if (--m->wait == 0) {
            m->sub++;
            m->wait = 0x10;
            func_0034AB10();
            m->music = 1;
        }
        break;
    case 6:
        if (--m->wait == 0) {
            D_003065AA[0] = 0xFFFF;
            m->step = 8;
            m->sub = 0;
        }
        break;
    }
}

/* The records' yes/no screen: opens, moves between the answers, on "yes" goes on (else plays the
   leaving sound and goes back to screen 9 after 30 frames), closes on 0x10. */
void run_collection_exit_yes_no_modal(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        m->sub = 0;
        m->unk5 = 1;
        m->wait = 5;
        break;
    case 1:
        if (--m->wait <= 0) {
            m->step++;
        }
        break;
    case 2:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 0)) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 3:
        if (D_003063E0[0] & 0xC) {
            m->unk5 ^= 1;
            request_bank_twelve_sound_by_event(0);
        }
        if (D_003063E0[0] & 0x20) {
            if (m->unk5 != 0) {
                m->step++;
                m->sub = 0;
                m->wait = 5;
                request_bank_twelve_sound_by_event(7);
            } else {
                m->step = 6;
                m->sub = 0;
                m->wait = 30;
                configure_stream_channel_level_ramp(0, 0, 10);
                request_bank_twelve_sound_by_event(1);
                func_001BA7A0(7);
            }
        } else if (D_003063E0[0] & 0x10) {
            m->step++;
            m->sub = 0;
            m->wait = 5;
            request_bank_twelve_sound_by_event(7);
        }
        break;
    case 4:
        if (--m->wait <= 0) {
            m->step++;
            m->sub = 0;
        }
        break;
    case 5:
        if (m->sub == 0) {
            m->sub++;
            m->unk30[0] = 0;
        }
        if (animate_collection_modal_open_or_close((MenuFade *)m, 1)) {
            return_collection_to_interactive((u8 *)m);
        }
        break;
    case 6:
        if (--m->wait <= 0) {
            m->unk1 = 9;
            m->step = 0;
            m->sub = 0;
            func_0034ABE0();
        }
        break;
    }
    draw_collection_background_and_heading(m);
    draw_collection_sixteen_entry_grid_with_lock_and_price_state(m);
    draw_collection_reward_points_decimal((MenuNum *)m);
    draw_collection_return(m);
    draw_collection_animated_modal_frame((MenuFade *)m, 1);
}

/* The records list: up (8) and down (4) move, 0x10 goes back. */
void run_collection_purchased_picture_viewer(MenuState *m) {
    switch (m->step) {
    case 0:
        m->step++;
        build_purchased_picture_page_counts(m);
        break;
    case 1:
        if (D_003063E0[0] & 8) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 0);
        } else if (D_003063E0[0] & 4) {
            request_bank_twelve_sound_by_event(4);
            step_purchased_picture_pages(m, 1);
        } else if (D_003063E0[0] & 0x10) {
            request_bank_twelve_sound_by_event(7);
            return_collection_to_interactive((u8 *)m);
        }
        break;
    }
    draw_record_page_fraction(m);
}

/* Marks record bit as seen by who (-1: all three). */
void set_collection_entry_purchased_bit(s8 who, u16 bit) {
    u16 i;

    if (who == -1) {
        for (i = 0; i < 3; i++) {
            D_00301D60.seen[i][(u32)bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        D_00305E54[who][bit / 32] |= 1 << (bit & 0x1F);
    }
}

/* The record pages' list: D_0055B2F0 entries in D_0055B300. */
extern u16 D_0055B2F0[];
extern RecordEntry D_0055B300[];

/* Counts the pages of the records seen (unk20), and places the page shown (unk22) and record (unk24) on
   entry unk6, or on the first one seen. */
void build_purchased_picture_page_counts(MenuState *m) {
    u16 pages = 0;
    u16 before = 0;
    s32 here = 0;
    s32 found = 0;
    u16 i;
    u16 n;
    RecordEntry *e;

    m->unk22 = 0;
    m->unk26 = 0;
    n = D_0055B2F0[0];
    for (i = 0; i < n; i++) {
        e = &D_0055B300[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            pages += D_0055C0A0[e->id].count;
            if (!found) {
                m->unk24 = i;
                found = 1;
            }
            if (!here) {
                if (i == m->unk6) {
                    here = 1;
                    m->unk22 = before + 1;
                    m->unk24 = m->unk6;
                } else {
                    before += D_0055C0A0[e->id].count;
                }
            }
        }
    }
    m->unk20 = pages;
}

/* Turns to the page before (up) or after, moving to the next record seen when the record's pages run out. */
void step_purchased_picture_pages(MenuState *m, s32 up) {
    RecordEntry *e;
    u16 k;
    s16 j;
    u16 n;

    if (up) {
        e = &D_0055B300[m->unk24];
        if (--m->unk26 < 0) {
            n = D_0055B2F0[0];
            for (k = 0; k < n; k++) {
                j = m->unk24 - 1 - k;
                if (j < 0) {
                    j += (s16)n;
                }
                e = &D_0055B300[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->unk24 = j;
                    break;
                }
            }
            m->unk26 = (s16)D_0055C0A0[e->id].count - 1;
        }
        if (--m->unk22 <= 0) {
            m->unk22 = m->unk20;
        }
    } else {
        e = &D_0055B300[m->unk24];
        if (++m->unk26 >= (s16)D_0055C0A0[e->id].count) {
            n = D_0055B2F0[0];
            for (k = 0; k < n; k++) {
                j = (m->unk24 + 1 + k) % n;
                e = &D_0055B300[j];
                if (test_collection_entry_purchased_bit(e->who, e->bit)) {
                    m->unk24 = j;
                    break;
                }
            }
            m->unk26 = 0;
        }
        if (++m->unk22 > m->unk20) {
            m->unk22 = 1;
        }
    }
}

#ifdef NON_MATCHING   /* the two inner loops use other registers */
/* A record's place in the second list's groups (0xA bytes): its group and the lines it adds. */
typedef struct {
    s16 group;              /* 0x0 */
    s16 n;                  /* 0x2 */
    s16 line[3];            /* 0x4 */
} RecordPlace;
extern u16 D_0055B2F4[];
extern RecordEntry D_0055BA50[];
extern RecordPlace D_0055C550[];

/* Groups the unlocked entries of D_0055BA50, and places the cursor on entry unk6's line, four groups and
   four lines shown. */
void build_purchased_movie_groups(MenuState *m) {
    RecordEntry *e;
    u16 i;
    u16 k;
    u16 j;
    s16 g;
    s16 n;
    s16 groups;
    RecordGroup *p;
    u16 total;
    s16 *c;

    for (i = 0; i < 7; i++) {
        D_005A40C0[i].id = -1;
        D_005A40C0[i].count = 0;
    }
    m->unk28 = 0;
    m->unk29 = 0;
    m->unk2A = 0;
    m->unk2B = 0;
    total = D_0055B2F4[0];
    for (i = 0; i < total; i++) {
        e = &D_0055BA50[i];
        if (test_collection_entry_purchased_bit(e->who, e->bit)) {
            g = -1;
            for (k = 0; k < 7; k++) {
                s16 grp = D_0055C550[e->id].group;

                if (D_005A40C0[k].id == grp || D_005A40C0[k].id == -1) {
                    g = k;
                    D_005A40C0[g].id = grp;
                    break;
                }
            }
            if (g >= 0) {
                p = &D_005A40C0[g];
                c = &p->count;
                n = *c;
                if (i == m->unk6) {
                    m->unk28 = g;
                    m->unk29 = n;
                }
                for (j = 0; j < D_0055C550[e->id].n; j++) {
                    p->line[n] = D_0055C550[e->id].line[j];
                    n++;
                }
                *c = n;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (D_005A40C0[i].id == -1) {
            break;
        }
    }
    groups = i;
    if (groups < 4) {
        m->unk2A = 0;
    } else if (groups - m->unk28 >= 4) {
        m->unk2A = m->unk28;
    } else {
        m->unk2A = groups - 4;
    }
    m->unk2C = groups;
    n = D_005A40C0[m->unk28].count;
    if (n < 4) {
        m->unk2B = 0;
    } else if (n - m->unk29 >= 4) {
        m->unk2B = m->unk29;
    } else {
        m->unk2B = n - 4;
    }
}
#endif

/* Lists the unlocked entries of D_0055BEF0 and places the cursor on unk6, four lines shown. */
void build_purchased_sound_collection_rows(MenuState *m) {
    u16 i;
    u16 n;

    m->cursor = 0;
    for (n = 0, i = 0; i < 16; i++) {
        if (test_collection_entry_purchased_bit(D_0055BEF0[i].who, D_0055BEF0[i].bit)) {
            D_005A4080[n].id = D_0055BEF0[i].id;
            D_005A4080[n].unk2 = 0;
            if (i == m->unk6) {
                m->cursor = n;
            }
            n++;
        }
    }
    m->lines = n;
    if (n < 4) {
        m->first = 0;
    } else if (n - m->cursor >= 4) {
        m->first = m->cursor;
    } else {
        m->first = n - 4;
    }
}

extern u8 D_0055FBA0[][2];      /* the list tabs' two pictures */
extern u8 D_0055FBAA[][2];      /* per list: the lit ones */
extern u8 D_0055FBAB[][2];

/* The list tabs: all five dim, then the picked list's two pictures lit. */
void draw_collection_category_tabs(MenuState *m) {
    s8 i;

    for (i = 4; i >= 0; i--) {
        draw_collection_layout_sprites(&D_0055CE00[D_0055FBA0[i][0]], D_0055CA80, 1, 0xFF808080);
        draw_collection_layout_sprites(&D_0055CE00[D_0055FBA0[i][1]], D_0055CA80, 1, 0xFF808080);
    }
    draw_collection_layout_sprites(&D_0055CE00[D_0055FBAA[m->unk4][0]], D_0055CA80, 1, -1);
    draw_collection_layout_sprites(&D_0055CE00[D_0055FBAB[m->unk4][0]], D_0055CA80, 1, -1);
}

