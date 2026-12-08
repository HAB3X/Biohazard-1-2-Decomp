/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"

#ifdef NON_MATCHING

/* The hit packet a swing or shot builds: its attack record (power, kind, flags) and its two ids. */
typedef struct HitRecord {
    u8 pad00[0x4];
    u8 unk4; /* 0x04 */
    u8 pad05;
    u8 power; /* 0x06 */
    u8 unk7; /* 0x07 */
    u8 unk8; /* 0x08 */
    u8 pad09[0xD - 0x9];
    u8 flagsD; /* 0x0D: bit 0 = the attack hits every target it reaches */
    u8 pad0E[0x12 - 0xE];
    u8 unk12; /* 0x12 */
    u8 kind; /* 0x13 */
    u8 pad14[0x16 - 0x14];
    u8 flags16; /* 0x16: bit 0 = no push back, bit 5 = blocked by walls */
    u8 unk17; /* 0x17 */
    u8 pad18[0x1B - 0x18];
    u8 unk1B; /* 0x1B */
} HitRecord;

typedef struct HitPacket {
    u8 pad00[0x8];
    s32 unk8; /* 0x08 */
    u8 pad0C[0x14 - 0xC];
    HitRecord *rec; /* 0x14 */
    u8 pad18[0x2C - 0x18];
    s32 unk2C; /* 0x2C */
} HitPacket;

/* The record a target keeps of the best contact it received this frame, and the shape table the sweep reads. */
typedef struct ContactTarget {
    u8 pad000[0x2];
    u8 type; /* 0x002: 0 a player, 2 an enemy */
    u8 pad003[0x11C - 0x3];
    s32 unk11C; /* 0x11C */
    f32 point[3]; /* 0x120: where it was hit */
    f32 dir[3]; /* 0x12C: direction of the hit */
    u8 pad138[0x13C - 0x138];
    u8 power; /* 0x13C */
    u8 unk13D; /* 0x13D */
    s8 shape; /* 0x13E: index of the shape that was hit */
    u8 hitCount; /* 0x13F */
    u8 unk140; /* 0x140 */
    u8 unk141; /* 0x141 */
    u8 unk142; /* 0x142 */
    u8 unk143; /* 0x143 */
    s32 unk144; /* 0x144 */
    u8 pad148[0x14C - 0x148];
    u8 unk14C; /* 0x14C */
    u8 unk14D; /* 0x14D */
    u8 pad14E[0x151 - 0x14E];
    u8 unk151; /* 0x151 */
    u8 pad152[0x1D8 - 0x152];
    u8 *shapeData; /* 0x1D8: 0x14-byte records, the radius at 0xC */
    f32 (*shapePos)[3]; /* 0x1DC */
    u8 shapeCount; /* 0x1E0 */
    u8 pad1E1[0xBB8 - 0x1E1];
    u32 flagsBB8; /* 0xBB8 */
    u8 padBBC[0xCB0 - 0xBBC];
    u32 flagsCB0; /* 0xCB0 */
} ContactTarget;

extern u8 *D_003937A0[]; /* the targets that can be hit this frame */
extern u8 D_00491366;

s8 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 kind, s32 a, s32 *which);
s32 func_0054B2B0(HitPacket *p, ContactTarget *t);
f32 func_0054C600(ContactTarget *t, HitPacket *p, u8 *kind);
s32 find_segment_contact_point_against_sphere_radius_candidate(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out);
s32 find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(f32 r, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);
f32 flAbs(f32 x);
void flvecNormalize(f32 *v);
s32 get_session_mode_byte();
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00544990(f32 *out, const f32 *dir);
void probabilistically_set_contact_response(ContactTarget *t, HitPacket *p);
void record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(ContactTarget *t, HitPacket *p);
void convert_response_code_three_to_nine(ContactTarget *t);

/* Writes the contact into the target: the attack's power, kind and ids, the hit point and the direction of the sweep.
   Only the best hit is recorded, so a stronger attack than the one already stored wins. */
static void record_hit_on_target(ContactTarget *t, HitPacket *p, const f32 *hit, const f32 *from, const f32 *to, f32 *outPoint, s32 shape, s32 storePacketIds) {
    HitRecord *rec = p->rec;
    u8 kind;
    f32 score;

    t->hitCount++;
    score = func_0054C600(t, p, &kind);
    if (t->power < rec->power) {
        t->power = rec->power;
        t->unk142 = rec->kind;
        t->unk143 = rec->unk17;
        t->unk151 = rec->unk1B;
        probabilistically_set_contact_response(t, p);
        t->unk13D = rec->unk4;
        t->unk140 = kind;
        t->unk141 = rec->unk12;
        t->unk14C = rec->unk7;
        t->unk14D = rec->unk8;
        if (storePacketIds) {
            t->unk11C = p->unk8;
            t->unk144 = p->unk2C;
        }
        record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(t, p);
        t->point[0] = hit[0];
        t->point[1] = hit[1];
        t->point[2] = hit[2];
        outPoint[0] = hit[0];
        outPoint[1] = hit[1];
        outPoint[2] = hit[2];
        t->dir[0] = to[0] - from[0];
        t->dir[1] = to[1] - from[1];
        t->dir[2] = to[2] - from[2];
        flvecNormalize(t->dir);
        t->shape = shape;
        if (score > 1.0f) {
            convert_response_code_three_to_nine(t);
        }
    }
}

/* REWRITE | 330 words off (263 vs 449) | confidence high | next: the original writes the best-hit record out four times (two per hit group) and keeps the best point as three separate floats; inline record_hit_on_target and copy the point component by component.
   Sweeps a sphere (a bare segment when the radius is not positive) from one point to another against the hit shapes of every
   target, records the closest hit on its target and returns how many shapes it hit. A sphere sweep that the attack allows to push
   back also hands the sweep direction (+x when it has no length) to func_00544990 together with outPoint. */
s32 func_0054A040(HitPacket *p, const f32 *from, const f32 *to, f32 *outPoint, f32 radius) {
    f32 hit[3];
    f32 best[3];
    s32 which;
    f32 bestGroupDist = 0.0f;
    f32 bestDist;
    s32 bestShape;
    ContactTarget *best_t;
    ContactTarget *t;
    s32 total = 0;
    u32 i;
    u32 j;
    s32 groupCount;
    f32 (*pos)[3];
    u8 *shapeData;
    u8 kind;
    f32 d;

    for (i = 0; i < D_0023BE08; i++) {
        t = (ContactTarget *)D_003937A0[i];
        if (func_0054B2B0(p, t) != 0) {
            bestDist = 0.0f;
            groupCount = 0;
            shapeData = t->shapeData;
            pos = t->shapePos;
            for (j = 0; j < t->shapeCount; j++, pos++, shapeData += 0x14) {
                s32 hitFound;

                if ((p->rec->flags16 & 0x20) && Coll_IsBlockedOnGrid0(from, (f32 *)pos, 0x2FFFF, 0, &which) == 1) {
                    continue;
                }
                if (radius > 0.0f) {
                    hitFound = find_segment_sphere_boundary_point_with_additional_admission_margin_candidate(*(f32 *)(shapeData + 0xC), from, to, (f32 *)pos, hit, radius);
                } else {
                    hitFound = find_segment_contact_point_against_sphere_radius_candidate(*(f32 *)(shapeData + 0xC), from, to, (f32 *)pos, hit);
                }
                if (hitFound == 0) {
                    continue;
                }
                d = flAbs(flvecCalcDistance(from, hit));
                if (p->rec->flagsD & 1) {
                    if (groupCount == 0 || d < bestDist) {
                        bestDist = d;
                        bestShape = j;
                        best_t = t;
                        best[0] = hit[0];
                        best[1] = hit[1];
                        best[2] = hit[2];
                    }
                    groupCount++;
                } else if (total == 0 || d < bestGroupDist) {
                    bestGroupDist = d;
                    bestShape = j;
                    best_t = t;
                    best[0] = hit[0];
                    best[1] = hit[1];
                    best[2] = hit[2];
                }
                total++;
            }
            if (groupCount != 0 && (p->rec->flagsD & 1)) {
                record_hit_on_target(best_t, p, best, from, to, outPoint, bestShape, 0);
            }
        }
    }
    if (total != 0 && !(p->rec->flagsD & 1)) {
        record_hit_on_target(best_t, p, best, from, to, outPoint, bestShape, 1);
    }
    if (total != 0) {
        if (radius > 0.0f && !(p->rec->flags16 & 1) && best_t != NULL) {
            if (best_t->type == 0 && (best_t->flagsBB8 & 8)) {
                return total;
            }
            if (best_t->type == 2 && (best_t->flagsCB0 & 0x1000)) {
                return total;
            }
            if ((D_00491366 & 1) && get_session_mode_byte() == 1) {
                kind = p->rec->kind;
                if (kind == 0xB || kind == 0xF) {
                    return total;
                }
            }
            func_00340410(hit, to, from);
            if (hit[0] == 0.0f && hit[1] == 0.0f && hit[2] == 0.0f) {
                hit[0] = 1.0f;
            } else {
                flvecNormalize(hit);
            }
            func_00544990(outPoint, hit);
        }
    }
    return total;
}

extern u8 D_00720BE1[]; /* the highlighted row of the options screen */
extern u8 D_00720BE2[];
extern u8 D_00767253[];
extern u8 D_00740000[]; /* the screen's frame sprites, in two layouts (the second when get_session_mode_byte() is 1) */
extern u8 D_00740160[];
extern s16 D_007402C0[][2]; /* where each of the seven row labels is drawn */
extern s16 D_007402E0[]; /* positions of the values of the first two rows */
extern s16 D_00740300[]; /* positions of the values of the other rows */
extern u8 D_00740320[][3];
extern char D_0070DDB0[];
extern char D_00755260[];
extern char D_00755268[];
extern char D_00755270[];
extern char D_00755278[];
extern char D_00755280[];
extern char D_00755288[];
extern char D_00755290[];
extern char D_00755298[];
extern char D_007552A0[];

char **func_1C1D40(void);
char **func_1C1D60(void);
char **func_1C1D80(void);
void set_active_font_draw_order_word78(s32 order);
void set_font_line_and_advance_size(s32 size);
void set_active_font_palette_index_word(s32 index);
void draw_four_sixteen_pixel_ui_border_rectangles_candidate(void);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(void *rects, s32 n, u32 color);
s32 count_cbyte_ui_descriptors(u8 *d);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_packed_rgba(u32 color);
void func_001B43C0(char *s);
char *get_plain_yes_no_label_unchecked(s32 n);
s32 get_session_mode_byte();
void publish_combined_render_mode(s32 a, s32 b);
void flSetRenderState(s32 state, s32 value);
int sprintf(char *buf, const char *fmt, ...);

/* REWRITE | 364 words off (548 vs 561) | confidence high | next: the original tests the highlighted row with its own compare and colour call for every value line (twelve times) and draws the seven labels through a jump table; write those out instead of choosing the colour by one helper expression.
   Draws a page of the options screen. While row 9 (with its flag set) or row 0xB is highlighted it draws the five-line list with the yes/no pair on its third line; for every other row it draws the seven labels and the values of rows 0 to 7 (letters, and numbers with a sign). */
void func_006B89A0(void) {
    char text[0x88];
    char letter[3];
    u8 *table;
    u8 *kinds;
    s16 *pos;
    s32 label;
    s32 lit;
    s32 row;
    s16 *rp;
    s32 y;
    s32 value;

    set_active_font_draw_order_word78(-2);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    if ((D_00720BE1[0] == 9 && D_00720BE2[0] != 0) || D_00720BE1[0] == 0xB) {
        table = (get_session_mode_byte() == 1) ? D_00740160 : D_00740000;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(table, count_cbyte_ui_descriptors(table) - 3, -1);
        draw_four_sixteen_pixel_ui_border_rectangles_candidate();
        set_active_font_packed_rgba(0x80808080);
        y = 0xB4;
        for (row = 0; row < 5; row++) {
            if (row == 0 && get_session_mode_byte() == 1) {
                continue;
            }
            if (row == 1 && get_session_mode_byte() == 0) {
                continue;
            }
            if (row >= 3 && *(u16 *)0x3137BA == 0x14) {
                y += 0x14;
                continue;
            }
            if (row == 2) {
                set_active_font_cursor_xy(0x136, y);
                if (D_00767253[0] != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(0));
                    func_001B43C0(D_0070DDB0);
                    set_active_font_packed_rgba(0x80000080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(1));
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    func_001B43C0(get_plain_yes_no_label_unchecked(0));
                    set_active_font_packed_rgba(0x80808080);
                    func_001B43C0(D_0070DDB0);
                    func_001B43C0(get_plain_yes_no_label_unchecked(1));
                }
            } else {
                if (row >= 3) {
                    set_active_font_packed_rgba(0x80008080);
                }
                set_active_font_cursor_xy(0x96, y);
                func_001B43C0(func_1C1D40()[row]);
                set_active_font_packed_rgba(0x80808080);
            }
            y += 0x14;
        }
        return;
    }

    table = (get_session_mode_byte() == 1) ? D_00740160 : D_00740000;
    draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(table, count_cbyte_ui_descriptors(table), -1);
    draw_four_sixteen_pixel_ui_border_rectangles_candidate();
    label = 0;
    rp = D_007402C0[0];
    for (row = 0; row < 7; row++, label++) {
        set_active_font_cursor_xy(rp[0], rp[1]);
        rp += 2;
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE1[0] < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE1[0] >= 2 && D_00720BE1[0] < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE1[0] == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE1[0] >= 6 && D_00720BE1[0] < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE1[0] == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE1[0] == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE1[0] == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        func_001B43C0(func_1C1D80()[label]);
    }

    pos = D_007402E0;
    set_active_font_cursor_xy(pos[0], pos[1]);
    set_active_font_packed_rgba(D_00720BE1[0] == 0 ? 0x80808080 : 0x80404040);
    strcpy(text, func_1C1D80()[8]);
    letter[0] = ' ';
    letter[2] = 0;
    letter[1] = *(s8 *)0x3137CC + 'A';
    func_001B43C0(text);
    func_001B43C0(letter);
    kinds = D_00740320[*(u8 *)0x3137CC];
    set_active_font_cursor_xy(pos[2], pos[3]);
    func_001B43C0(func_1C1D60()[kinds[0]]);
    set_active_font_cursor_xy(pos[4], pos[5]);
    func_001B43C0(func_1C1D60()[kinds[1]]);
    set_active_font_cursor_xy(pos[6], pos[7]);
    func_001B43C0(func_1C1D60()[kinds[2]]);
    set_active_font_cursor_xy(pos[8], pos[9]);
    set_active_font_packed_rgba(D_00720BE1[0] == 1 ? 0x80808080 : 0x80404040);
    func_001B43C0(func_1C1D80()[15]);
    set_active_font_cursor_xy(pos[10], pos[11]);
    if (*(u8 *)0x3137CF != 0) {
        func_001B43C0(func_1C1D80()[9]);
    } else {
        func_001B43C0(func_1C1D80()[10]);
    }

    pos = D_00740300;
    set_active_font_cursor_xy(pos[0], pos[1]);
    set_active_font_packed_rgba(D_00720BE1[0] == 3 ? 0x80808080 : 0x80404040);
    func_001B43C0(func_1C1D80()[13]);
    set_active_font_cursor_xy(pos[2], pos[3]);
    sprintf(text, D_00755260, *(u8 *)0x3137A9);
    func_001B43C0(text);
    set_active_font_cursor_xy(pos[4], pos[5]);
    set_active_font_packed_rgba(D_00720BE1[0] == 4 ? 0x80808080 : 0x80404040);
    func_001B43C0(func_1C1D80()[14]);
    set_active_font_cursor_xy(pos[6], pos[7]);
    sprintf(text, D_00755260, *(u8 *)0x3137AA);
    func_001B43C0(text);

    set_active_font_packed_rgba(D_00720BE1[0] == 5 ? 0x80808080 : 0x80404040);
    set_active_font_cursor_xy(pos[8], pos[9]);
    value = *(u8 *)0x3137D0 - 0x80;
    if (value == 0) {
        sprintf(text, D_00755268, value);
    } else if (value > 0) {
        sprintf(text, D_00755270, value);
    } else {
        sprintf(text, D_00755260, value / 2);
    }
    func_001B43C0(text);

    set_active_font_packed_rgba(D_00720BE1[0] == 6 ? 0x80808080 : 0x80404040);
    set_active_font_cursor_xy(pos[10], pos[11]);
    value = *(s8 *)0x3137CD;
    if (value == 0) {
        sprintf(text, D_00755278, value);
    } else if (value > 0) {
        sprintf(text, D_00755280, value);
    } else {
        sprintf(text, D_00755288, value);
    }
    func_001B43C0(text);

    set_active_font_packed_rgba(D_00720BE1[0] == 7 ? 0x80808080 : 0x80404040);
    set_active_font_cursor_xy(pos[12], pos[13]);
    value = *(s8 *)0x3137CE / 2;
    if (value == 0) {
        sprintf(text, D_00755290, value);
    } else if (value > 0) {
        sprintf(text, D_00755298, value);
    } else {
        sprintf(text, D_007552A0, value);
    }
    func_001B43C0(text);
    flSetRenderState(0x6C, 1);
    publish_combined_render_mode(4, 5);
}


extern InvChar D_00476DD0[]; /* the four characters */
void reset_ui_aux_flags_and_callback(void);
void enable_shared_ui_render_callback_once(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void request_port0_vibration_gated(s32 arg);
void apply_stereo_mono_option(s32 sound);
void apply_bgm_volume(s32 vol);
void apply_se_volume(s32 vol);
void tail_adapter_to_198C60(s32 x, s32 y);
void func_0063DA40(void *player);
s32 func_006AE930();
void func_006AB4E0(s32 a);
s32 func_1B3820(s32 a);
void copy_saved_settings(void);
s32 get_session_mode_byte();

#define OPT_BTN_UP 0x1
#define OPT_BTN_DOWN 0x2
#define OPT_BTN_LEFT 0x4
#define OPT_BTN_RIGHT 0x8
#define OPT_BTN_CIRCLE 0x10
#define OPT_BTN_CONFIRM 0x20

/* REWRITE | 274 words off (577 vs 596) | confidence high | next: the original repeats the wrap and clamp code per row, write each row out with its own loads and stores (the byte is loaded again after every store); the confirm bit clear is a word read-modify-write.
   Per-frame control of the options screen: step 0 sets it up; step 1 moves the highlight with up and down and changes the value of the highlighted row with left and right (screen pad, display, sound volumes, stereo pan and balance), with confirm resetting the defaults, leaving, or answering the save question. */
void func_006C9870(void) {
    u8 *opt = (u8 *)&D_00720BE0; /* the options screen's state: step, highlighted row, sub-step, confirm choice */
    u32 held = *(u16 *)0x3135F0;
    u16 pad = *(u16 *)0x313608 | held;
    u16 pressed = *(u16 *)0x491360;
    u8 old;
    s32 v;
    s32 d;

    switch (opt[0]) {
    case 0:
        reset_ui_aux_flags_and_callback();
        opt[0]++;
        opt[1] = 0xA;
        opt[2] = 0;
        enable_shared_ui_render_callback_once();
        return;
    case 1:
        break;
    default:
        return;
    }

    if (get_session_mode_byte() == 1 && (held & 0x4000)) {
        func_006AE930();
        *(s8 *)0x491364 = 0;
        func_006AB4E0(0);
        return;
    }
    if (opt[2] == 0) {
        if (pad & OPT_BTN_UP) {
            if (opt[1] == 0) {
                opt[1] = 0xA;
            } else {
                opt[1]--;
            }
            if (opt[1] == 2) {
                opt[1] = 1;
            }
            request_bank_zero_sound_event_two();
            return;
        }
        if (pad & OPT_BTN_DOWN) {
            if (opt[1] == 0xA) {
                opt[1] = 0;
            } else {
                opt[1]++;
            }
            if (opt[1] == 2) {
                opt[1] = 3;
            }
            request_bank_zero_sound_event_two();
            return;
        }
    }
    switch (opt[1]) {
    case 0:
        if (pad & OPT_BTN_RIGHT) {
            if (*(u8 *)0x3137CC == 5) {
                *(u8 *)0x3137CC = 0;
            } else {
                *(u8 *)0x3137CC = *(u8 *)0x3137CC + 1;
            }
            request_bank_zero_sound_event_two();
        } else if (pad & OPT_BTN_LEFT) {
            if (*(u8 *)0x3137CC == 0) {
                *(u8 *)0x3137CC = 5;
            } else {
                *(u8 *)0x3137CC = *(u8 *)0x3137CC - 1;
            }
            request_bank_zero_sound_event_two();
        }
        break;
    case 1:
        old = *(u8 *)0x3137CF;
        if (pad & OPT_BTN_RIGHT) {
            *(u8 *)0x3137CF = (old + 1) & 1;
            request_bank_zero_sound_event_two();
        } else if (pad & OPT_BTN_LEFT) {
            *(u8 *)0x3137CF = (old - 1) & 1;
            request_bank_zero_sound_event_two();
        }
        if (old != *(u8 *)0x3137CF && *(u8 *)0x3137CF == 1) {
            request_port0_vibration_gated(2);
        }
        break;
    case 2:
        if (pad & OPT_BTN_RIGHT) {
            *(u8 *)0x3137A5 = (*(u8 *)0x3137A5 + 1) & 1;
            apply_stereo_mono_option(*(u8 *)0x3137A5);
            request_bank_zero_sound_event_two();
        } else if (pad & OPT_BTN_LEFT) {
            *(u8 *)0x3137A5 = (*(u8 *)0x3137A5 - 1) & 1;
            apply_stereo_mono_option(*(u8 *)0x3137A5);
            request_bank_zero_sound_event_two();
        }
        break;
    case 3:
        if ((pad & OPT_BTN_RIGHT) && *(u8 *)0x3137A9 != 7) {
            *(u8 *)0x3137A9 = *(u8 *)0x3137A9 + 1;
            apply_bgm_volume(*(u8 *)0x3137A9);
            request_bank_zero_sound_event_two();
        } else if ((pad & OPT_BTN_LEFT) && *(u8 *)0x3137A9 != 0) {
            *(u8 *)0x3137A9 = *(u8 *)0x3137A9 - 1;
            apply_bgm_volume(*(u8 *)0x3137A9);
            request_bank_zero_sound_event_two();
        }
        break;
    case 4:
        if ((pad & OPT_BTN_RIGHT) && *(u8 *)0x3137AA != 7) {
            *(u8 *)0x3137AA = *(u8 *)0x3137AA + 1;
            apply_se_volume(*(u8 *)0x3137AA);
            request_bank_zero_sound_event_two();
        } else if ((pad & OPT_BTN_LEFT) && *(u8 *)0x3137AA != 0) {
            *(u8 *)0x3137AA = *(u8 *)0x3137AA - 1;
            apply_se_volume(*(u8 *)0x3137AA);
            request_bank_zero_sound_event_two();
        }
        break;
    case 5:
        if (pad & OPT_BTN_RIGHT) {
            v = *(u8 *)0x3137D0;
            d = v - 0x80;
            if (d == 0) {
                *(u8 *)0x3137D0 = v + 1;
            } else if (d > 0) {
                if (v + 1 < 0xA4) {
                    *(u8 *)0x3137D0 = v + 1;
                }
            } else if (v + 2 < 0xA4) {
                *(u8 *)0x3137D0 = v + 2;
            }
            if (d != *(u8 *)0x3137D0 - 0x80) {
                request_bank_zero_sound_event_two();
            }
        } else if (pad & OPT_BTN_LEFT) {
            v = *(u8 *)0x3137D0;
            d = v - 0x80;
            if (d == 0) {
                *(u8 *)0x3137D0 = v - 2;
            } else if (d > 0) {
                if (v - 1 >= 0x39) {
                    *(u8 *)0x3137D0 = v - 1;
                }
            } else if (v - 2 >= 0x39) {
                *(u8 *)0x3137D0 = v - 2;
            }
            if (d != *(u8 *)0x3137D0 - 0x80) {
                request_bank_zero_sound_event_two();
            }
        }
        break;
    case 6:
        if ((pad & OPT_BTN_RIGHT) && *(s8 *)0x3137CD < 0xA) {
            *(s8 *)0x3137CD = *(s8 *)0x3137CD + 1;
            tail_adapter_to_198C60(*(s8 *)0x3137CD, *(s8 *)0x3137CE);
            request_bank_zero_sound_event_two();
        } else if ((pad & OPT_BTN_LEFT) && *(s8 *)0x3137CD >= -9) {
            *(s8 *)0x3137CD = *(s8 *)0x3137CD - 1;
            tail_adapter_to_198C60(*(s8 *)0x3137CD, *(s8 *)0x3137CE);
            request_bank_zero_sound_event_two();
        }
        break;
    case 7:
        if ((pad & OPT_BTN_RIGHT) && *(s8 *)0x3137CE < 0xA) {
            *(s8 *)0x3137CE = *(s8 *)0x3137CE + 2;
            tail_adapter_to_198C60(*(s8 *)0x3137CD, *(s8 *)0x3137CE);
            request_bank_zero_sound_event_two();
        } else if ((pad & OPT_BTN_LEFT) && *(s8 *)0x3137CE >= -9) {
            *(s8 *)0x3137CE = *(s8 *)0x3137CE - 2;
            tail_adapter_to_198C60(*(s8 *)0x3137CD, *(s8 *)0x3137CE);
            request_bank_zero_sound_event_two();
        }
        break;
    case 8:
        if (pressed & OPT_BTN_CONFIRM) {
            *(u8 *)0x3137CC = 0;
            *(u8 *)0x3137CF = 1;
            *(u8 *)0x3137A5 = 0;
            *(u8 *)0x3137D0 = 0x80;
            *(u8 *)0x3137A9 = 7;
            *(u8 *)0x3137AA = 7;
            *(s8 *)0x3137CD = 0;
            *(s8 *)0x3137CE = 0;
            apply_stereo_mono_option(*(u8 *)0x3137A5);
            apply_bgm_volume(*(u8 *)0x3137A9);
            apply_se_volume(*(u8 *)0x3137AA);
            tail_adapter_to_198C60(*(s8 *)0x3137CD, *(s8 *)0x3137CE);
            request_bank_zero_sound_event_zero();
        }
        break;
    case 9:
        switch (opt[2]) {
        case 0:
            if (pressed & OPT_BTN_CONFIRM) {
                *(u32 *)0x491360 &= ~OPT_BTN_CONFIRM;
                request_bank_zero_sound_event_zero();
                opt[2]++;
                opt[3] = 1;
            }
            break;
        case 1:
            if (pad & OPT_BTN_RIGHT) {
                if (opt[3] == 0) {
                    opt[3] = 1;
                    request_bank_zero_sound_event_two();
                }
            } else if (pad & OPT_BTN_LEFT) {
                if (opt[3] == 1) {
                    opt[3] = 0;
                    request_bank_zero_sound_event_two();
                }
            } else if (pressed & OPT_BTN_CONFIRM) {
                *(u32 *)0x491360 &= ~OPT_BTN_CONFIRM;
                request_bank_zero_sound_event_zero();
                if (opt[3] == 0) {
                    opt[2] = 0xA;
                    opt[1] = 0xB;
                } else {
                    opt[2] = 0;
                }
            } else if (pad & OPT_BTN_CIRCLE) {
                request_bank_zero_sound_event_one();
                opt[2] = 0;
            }
            break;
        }
        break;
    case 10:
        if (pressed & OPT_BTN_CONFIRM) {
            *(u32 *)0x491360 &= ~OPT_BTN_CONFIRM;
            request_bank_zero_sound_event_zero();
            func_006AE930();
            *(s8 *)0x491364 = 0;
            func_006AB4E0(0);
        }
        break;
    case 11:
        opt[2]--;
        if (opt[2] == 0) {
            func_0063DA40(&D_00476DD0[*(u8 *)0x4912BD]);
            *(s8 *)0x491347 = 1;
            *(s8 *)0x491346 = 1;
            *(s8 *)0x4912CA = 1;
            func_006AE930();
            if (get_session_mode_byte() == 0) {
                *(s8 *)0x313879 = 1;
            }
        }
        break;
    case 12:
        if (opt[2] == 0) {
            if (pressed & OPT_BTN_CONFIRM) {
                opt[2] = 1;
            }
        } else if (func_1B3820(opt[2]) != 0) {
            opt[2] = 0;
        }
        break;
    }
    copy_saved_settings();
}

extern u8 D_00720BE5;
extern u8 D_007671F2;
extern u8 D_00720BA3;
extern u8 D_00389748[]; /* the kind of command each slot action is */
extern u8 D_00723F94[];
extern InvChar D_00476DD0[]; /* the four characters */
extern void *D_00720B88;

/* The item screen's cursor, a block of bytes at 0x38AE30. */
typedef struct ItemCursor {
    u8 item; /* 0x0: the highlighted item */
    u8 action; /* 0x1: the highlighted action */
    u8 target; /* 0x2 */
    u8 unk3; /* 0x3 */
    u8 depth; /* 0x4: how many menus are open */
    u8 unk5; /* 0x5 */
} ItemCursor;
extern ItemCursor D_38AE30;

s32 func_006BEF50(void *input, void *actor);
s32 func_006BF0C0(void *input, void *actor);
s32 func_006BF200(void *input, void *actor);
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(InvChar *c, s32 mode);
void move_inventory_cursor_across_single_and_double_cell_items_candidate(void *input, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(void *input, u8 *cur, s32 limit);
u8 dispatch_selected_inventory_command(InvChar *c);
u8 dispatch_actor_context_callback(s32 i, InvChar *c, u8 *slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(InvChar *c);
void func_006BE460(s8 count, s8 *out, s32 who, s32 mode, s32 which);
void clear_scene_text_counter_and_first_byte_candidate(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_three(void);
char *get_inventory_action_help_text_unchecked(s32 n);
void Char_TidyItems(InvChar *c);
void mark_selected_actor_context_notification(InvChar *c);
s32 serialize_actor_state_message_candidate(void *a, s32 kind);
void set_font_line_and_advance_size(s32 size);
void set_active_font_palette_index_word(s32 index);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void func_001B43C0(char *s);

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2

/* Moves a carried item into the first free slot of the group the item belongs to; fails (and plays the error sound) when
   the group is full. Shared by the two "store item" commands. Returns 1 when the item moved. */
static s32 store_item_in_free_slot(InvChar *c, s32 firstSlot, s32 endSlot, u8 item) {
    s32 i;
    s32 found = 0;

    for (i = firstSlot; i < endSlot; i++) {
        if (c->items[5 + i] == 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        D_24B22C->unk3038 = ITEMSTEP_PICK;
        clear_scene_text_counter_and_first_byte_candidate();
        request_bank_zero_sound_event_three();
        return 0;
    }
    c->items[5 + i] = item;
    c->items[D_38AE30.item] = 0;
    Char_TidyItems(c);
    mark_selected_actor_context_notification(c);
    if (c->unkD96 != 0) {
        serialize_actor_state_message_candidate(c, 7);
        c->unkD96 = 0;
    }
    D_24B22C->unk3038 = ITEMSTEP_PICK;
    clear_scene_text_counter_and_first_byte_candidate();
    request_bank_zero_sound_event_zero();
    return 1;
}

/* REWRITE | 700 words off (687 vs 907) | confidence medium | next: the original inlines both store-item branches and the three group scans; the callee-saved register s1 is compared in the sub-menu branch without being set there (see the bug note), so a draft cannot match it exactly.
   Per-frame control of the item screen's menu stack (the depth byte at 0x38AE34: 0 closed, 1 the item list, 2 an open sub-menu). Moves the cursors,
   runs the command the player confirms, and walks the screen's step through its states. Returns 1 while the screen stays open, 0 when it closes. */
s32 func_006BF640(u8 *actor) {
    InvChar *c;
    ItemMenuInput *in = &D_00720BE0;
    s32 ranBlocking = 0;
    u8 oldTarget;
    u8 kind;
    u8 cur;
    u8 *slot;
    s32 lo;
    s32 hi;
    u16 id;
    u8 *player;

    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &D_00476DD0[D_24B22C->player];

    switch (D_38AE30.depth) {
    case 0:
        return 0;
    case 1:
        switch (D_00720BE5) {
        case 0xF:
        case 0x11:
            if ((in->pressed & 1) && D_007671F2 != 0) {
                request_bank_zero_sound_event_two();
                D_007671F2 = 0;
                return 1;
            }
            if ((in->pressed & 2) && D_007671F2 == 0) {
                request_bank_zero_sound_event_two();
                D_007671F2 = 1;
                return 1;
            }
            if (D_007671F2 == 0) {
                return func_006BEF50(in, actor);
            }
            return func_006BF0C0(in, actor);
        case 0x10:
            return func_006BF200(in, actor);
        default:
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, 1);
            D_007671F2 = D_38AE30.action;
            break;
        }
        break;
    case 2:
        kind = D_00389748[D_38AE30.action];
        if (kind == 4) {
            oldTarget = D_38AE30.target;
            if (oldTarget != 4) {
                move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &D_38AE30.target);
                if (in->pressed & 2) {
                    if (c->unkBB0 != 2 && c->unkBB0 != 4 && c->unkBB0 != 5) {
                        if (D_38AE30.target >= 2 && oldTarget == D_38AE30.target) {
                            D_38AE30.target = 4;
                            request_bank_zero_sound_event_two();
                        }
                    }
                }
            } else if (in->pressed & 1) {
                D_38AE30.target = oldTarget - 1;
                request_bank_zero_sound_event_two();
            }
        } else {
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, (kind + 2) & 0xFF);
        }
        if (D_00389748[D_38AE30.action] == 6) {
            ranBlocking = dispatch_selected_inventory_command(c) & 0xFF;
            if (ranBlocking == 1) {
                D_38AE30.depth--;
                request_bank_zero_sound_event_one();
            }
        } else if (in->pressed & 0x10) {
            D_38AE30.depth--;
            clear_scene_text_counter_and_first_byte_candidate();
            request_bank_zero_sound_event_one();
        } else if (D_24B22C->unk3038 < 5) {
            ranBlocking = dispatch_selected_inventory_command(c) & 0xFF;
            if (ranBlocking == 1) {
                D_38AE30.depth--;
            }
        }
        D_007671F2 = D_38AE30.action;
        break;
    default:
        break;
    }

    D_00720BA3 = 0;
    switch (D_24B22C->unk3038) {
    case 0:
        clear_scene_text_counter_and_first_byte_candidate();
        D_24B22C->unk3046 = 0;
        D_24B22C->unk3038++;
        return 1;
    case 1:
        D_24B22C->unk303C = D_38AE30.action;
        D_007671F2 = D_24B22C->unk303C;
        if (actor[0] != 0 && (in->pressed & 0x20)) {
            if (D_00389748[D_38AE30.action] == 6 && test_actor_flags_and_mode_specific_resource_action_blocking_candidate(c) != 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            D_38AE30.unk5 = 0;
            D_38AE30.depth++;
            kind = D_00389748[D_38AE30.action];
            if (kind != 4 && !(kind == 2 && (((InvChar *)actor)->flags48 & 4))) {
                if ((dispatch_selected_inventory_command(c) & 0xFF) == 1) {
                    D_38AE30.depth--;
                }
            }
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3044 = 2;
            switch (D_00389748[D_38AE30.action]) {
            case 0:
            case 1:
                clear_scene_text_counter_and_first_byte_candidate();
                return 1;
            case 2:
                clear_scene_text_counter_and_first_byte_candidate();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_24B22C->unk303D = 0;
                    D_38AE30.depth = 1;
                    dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
                    goto closeScreen;
                }
                return 1;
            case 3:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = 4;
                return 1;
            case 4:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = 2;
                D_24B22C->unk303A = D_38AE30.depth;
                D_38AE30.target = 0;
                return 1;
            case 5:
                D_00723F94[0] = 1;
                D_24B22C->unk3046 = 0x78;
                return 1;
            case 6:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = 3;
                return 1;
            case 8:
                request_bank_zero_sound_event_zero();
                return 1;
            default:
                return 1;
            }
        }
        if (in->pressed & 0x10) {
            D_00720BA3 = 0;
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk1 = 0;
            D_24B22C->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ranBlocking == 1) {
            goto closeScreen;
        }
        return 1;
    case 2:
        oldTarget = D_38AE30.target;
        if (oldTarget != 4) {
            if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
                request_bank_zero_sound_event_two();
                D_38AE30.target = D_24B22C->slot;
            } else if (in->pressed & 2) {
                if (c->unkBB0 != 2 && c->unkBB0 != 4 && c->unkBB0 != 5) {
                    cur = D_38AE30.target;
                    /* @bug: the original compares against a register this path never loads; the draft uses the target before the move */
                    if (cur >= 2 && oldTarget == cur) {
                        D_38AE30.target = 4;
                        request_bank_zero_sound_event_two();
                    }
                }
            }
        } else if (in->pressed & 1) {
            D_38AE30.target = oldTarget - 1;
            request_bank_zero_sound_event_two();
        }
        func_006BE460(D_38AE30.target, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 1);
        if (D_38AE30.target < 4) {
            D_00720B88 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        } else {
            D_00720B88 = (u8 *)D_24B22C + (D_24B22C->slot - 4) * 0x98 + 0x1D38;
        }
        if (D_38AE30.target >= 4 && c->unkBB0 >= 6) {
            if (in->pressed & 0x20) {
                if (c->unkBB0 == 6) {
                    if (c->items[D_38AE30.item] == c->unkC8C) {
                        D_24B22C->unk3038 = ITEMSTEP_PICK;
                        clear_scene_text_counter_and_first_byte_candidate();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    if (store_item_in_free_slot(c, 0, 4, c->items[D_38AE30.item]) == 0) {
                        return 1;
                    }
                } else {
                    player = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_38AE30.item * 0x98;
                    id = *(u16 *)(player + 0x22);
                    if (id == 0x12E) {
                        lo = 0x12;
                        hi = 0x15;
                    } else if (id == 0x12D) {
                        lo = 9;
                        hi = 0xC;
                    } else {
                        lo = 0;
                        hi = 3;
                    }
                    if (id == 0x12C || id == 0x12D || id == 0x12E) {
                        store_item_in_free_slot(c, lo, hi, c->items[D_38AE30.item]);
                    } else {
                        D_24B22C->unk3038 = ITEMSTEP_PICK;
                        clear_scene_text_counter_and_first_byte_candidate();
                        request_bank_zero_sound_event_three();
                    }
                }
                goto closeScreen;
            }
            if (in->pressed & 0x10) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
            }
        } else if (in->pressed & 0x20) {
            D_24B22C->unk3038 = (c->unk54B == 0x1C) ? 4 : 8;
            goto closeScreen;
        } else if (in->pressed & 0x10) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
        }
        if (D_24B22C->unk303A != D_38AE30.depth) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
        }
        return 1;
    case 3:
        if (ranBlocking == 1 || c->unk8 != 1 || c->unk9 != 0x24) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
            goto closeScreen;
        }
        func_001B43C0(get_inventory_action_help_text_unchecked(0xE));
        return 1;
    case 4:
        if (c->unk8 == 1 && D_38AE30.unk5 != 0xFF) {
            if (c->unk54B != 0x17 && c->unk54B != 0x1C) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
                goto closeScreen;
            }
            func_001B43C0(get_inventory_action_help_text_unchecked(0xF));
            return 1;
        }
        goto closeScreen;
    case 5:
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
            request_bank_zero_sound_event_one();
        }
        return 1;
    case 6:
        if (in->pressed & 0x20) {
            dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3048 = 1;
            if (D_24B22C->unk303D == 0) {
                D_24B22C->unk3038++;
            }
            D_38AE30.depth = 1;
        } else if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_24B22C->unk3038++;
            D_38AE30.depth = 1;
        }
        return 1;
    case 7:
        D_24B22C->unk3038 = ITEMSTEP_PICK;
        return 1;
    case 8:
        D_38AE30.depth--;
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    default:
        return 1;
    }

closeScreen:
    D_00720BA3 = 0;
    clear_scene_text_counter_and_first_byte_candidate();
    D_24B22C->unk1 = 0;
    D_24B22C->unk3046 = 0;
    return 0;
}

extern u8 *D_00720B84; /* the slot record the item screen shows on its left */
extern void *D_00720B88; /* and the one on its right */
extern u8 D_00720B8C;
extern s8 D_00720B92;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA2;
extern u8 D_00720BE5;
extern u8 D_0076A60C;
extern u8 *D_0073F330[]; /* the list of actions of each item kind, ended by 0xFF */
extern u8 D_00723F94[];

void enable_inventory_ui_selection_flag(void);
void clear_inventory_ui_selection_flag_candidate(void);
s32 find_free_extra_item_slot(InvChar *c, s32 group);
void func_006B3000(InvChar *c, u8 *slot);
void func_1B7FF0(void);

/* Steps of the item box screen (the byte at 0x3038 of the item screen's work block). */
enum {
    BOXSTEP_START,
    BOXSTEP_PICK_ACTION,
    BOXSTEP_PICK_ITEM,
    BOXSTEP_HELP,
    BOXSTEP_ASK_USE,
    BOXSTEP_MESSAGE,
    BOXSTEP_CONFIRM,
    BOXSTEP_WAIT,
    BOXSTEP_SWAP,
    BOXSTEP_STORE,
    BOXSTEP_MOVE
};

/* Leaves the screen by reporting that it closed: clears the cursor and the message timer. */
static s32 close_item_screen(void) {
    D_00720BA3 = 0;
    clear_scene_text_counter_and_first_byte_candidate();
    D_24B22C->unk1 = 0;
    D_24B22C->unk3046 = 0;
    return 0;
}

/* REWRITE | 728 words off (1116 vs 1155) | confidence medium | next: the original spreads the item-box exits over many separate stores (the pair 3044/3038 is stored twice in four exits) and keeps sign-extended halfword copies of byte items; write those out. The register a2 that the original reads after find_free_extra_item_slot holds the carried item.
   Per-frame control of the item box screen (an item screen opened over a storage box or a partner's items): its steps choose an action, move items between the carried slots and the box, ask for confirmation and report whether the screen is still open (1) or closed (0). */
s32 func_006C0520(u8 *actor) {
    InvChar *c;
    ItemMenuInput *in = &D_00720BE0;
    u8 *table;
    s32 n;
    s32 sel;
    u8 act;
    u8 kind;
    u8 b;
    s32 result = 0;
    s32 item;
    s32 boxItem;
    s32 slot;
    s32 group;
    u16 id;
    u8 *rec;
    u8 *pickup;

    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &D_00476DD0[D_24B22C->player];
    if (D_24B22C->unk3038 > BOXSTEP_MOVE) {
        return 1;
    }

    switch (D_24B22C->unk3038) {
    case BOXSTEP_START:
        D_24B22C->unk3038++;
        D_24B22C->unk303C = 0;
        if (c->unkBB0 == 7 && in->level == 3 && *D_00720B84 == 0) {
            D_24B22C->unk303C = 3;
        }
        D_007671F2 = D_24B22C->unk303C;
        return 1;
    case BOXSTEP_PICK_ACTION:
        table = D_0073F330[D_00720BA1];
        n = 0;
        while (table[n] != 0xFF) {
            n++;
        }
        sel = D_24B22C->unk303C;
        act = table[sel];
        if (c->unkBB0 == 7 && in->level == 3 && *D_00720B84 == 0) {
            D_24B22C->unk303C = 3;
        } else {
            if ((in->repeated & 2) && sel < n - 1) {
                D_24B22C->unk303C++;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((in->repeated & 1) && sel > 0) {
                D_24B22C->unk303C--;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        D_007671F2 = D_24B22C->unk303C;
        result = 0;
        if (in->pressed & 0x20) {
            D_38AE30.unk5 = 0;
            kind = act;
            if (actor[0] == 0 && kind != 8 && kind != 0xA) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            b = c->unkBB0;
            if (b == 4 && kind == 4) {
                request_bank_zero_sound_event_zero();
                D_24B22C->unk3038 = BOXSTEP_MOVE;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                D_24B22C->slot = 0;
                D_00720B92 = 0;
                D_00720BA0 = 0;
                D_00720BA2 = 0;
                D_00720B84 = (u8 *)D_24B22C + (D_00720B8C + 1) * 0x98 + 0x1D38;
                return 1;
            }
            if (!(b == 7 && kind == 2)) {
                if (b == 7 && kind == 4) {
                    D_38AE30.target = 0;
                    D_24B22C->slot = 0;
                }
                if (kind != 4 && kind != 8 && kind != 0xA && kind != 9) {
                    result = dispatch_actor_context_callback(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
                }
            }
            if (kind != 8 && kind != 0xA) {
                request_bank_zero_sound_event_zero();
            } else {
                D_00720BA0 = 0;
                func_1B7FF0();
            }
            D_24B22C->unk3044 = 2;
            switch (kind) {
            case 0:
            case 1:
                clear_scene_text_counter_and_first_byte_candidate();
                break;
            case 2:
                clear_scene_text_counter_and_first_byte_candidate();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_38AE30.unk5 = 0;
                }
                if (c->unkBB0 == 5) {
                    result = dispatch_actor_context_callback(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
                } else if (c->unkBB0 != 7) {
                    result = dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow + 1 + 0xC98) & 0xFF;
                } else {
                    result = dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98) & 0xFF;
                }
                break;
            case 3:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_ASK_USE;
                break;
            case 4:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_PICK_ITEM;
                D_24B22C->unk303A = 0;
                D_24B22C->slot = 0;
                break;
            case 5:
                D_24B22C->unk3046 = 0x78;
                D_00723F94[0] = 1;
                break;
            case 6:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_HELP;
                break;
            case 8:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_SWAP;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            case 9:
                clear_scene_text_counter_and_first_byte_candidate();
                D_38AE30.unk5 = 0;
                D_38AE30.target = 1;
                dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98);
                request_bank_zero_sound_event_zero();
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return close_item_screen();
            case 10:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_STORE;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            default:
                break;
            }
        }
        if (in->pressed & 0x10) {
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            if (D_00720BE5 == 0xE) {
                D_00720BA2 = 1;
            }
            in->level--;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (result == 1) {
            return close_item_screen();
        }
        return 1;
    case BOXSTEP_PICK_ITEM:
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        func_006BE460(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
        if (c->unkBB0 == 7) {
            D_00720B88 = (u8 *)D_24B22C + (D_24B22C->slot * 9 + 1) * 0x98 + 0x1D38;
        } else {
            D_00720B88 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        }
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            D_00720BA3 = 0;
            request_bank_zero_sound_event_one();
            return 1;
        }
        if (actor[0] != 0 && (in->pressed & 0x20)) {
            D_38AE30.unk5 = 0;
            if (c->unkBB0 == 7) {
                D_38AE30.target = D_24B22C->slot * 9 + 1;
                n = in->boxRow * 9;
                if (D_38AE30.target == n + 1) {
                    if (D_38AE30.target != 0x1C && n + 2 != 0x1C && c->unkCB4 != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        func_006B3000(c, (u8 *)c + n + 2 + 0xC98);
                    }
                } else if (D_38AE30.target != 0x1C && n + 1 != 0x1C && c->unkCB4 != 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    func_006B3000(c, (u8 *)c + n + 1 + 0xC98);
                }
                D_00720BA3 = 0;
                *(u8 *)0x491340 = 1;
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return close_item_screen();
            }
            D_38AE30.target = D_24B22C->slot;
            D_00720BA3 = 0;
            *(u8 *)0x491340 = 1;
            D_24B22C->unk3044 = 2;
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
        }
        if (c->unkBB0 != 7 && c->unkBB0 != 4 && (dispatch_actor_context_callback(4, c, (u8 *)c + 0xC98) & 0xFF) == 1) {
            D_24B22C->unk3044 = 0;
            D_24B22C->unk3038 = BOXSTEP_START;
            return close_item_screen();
        }
        return 1;
    case BOXSTEP_HELP:
        if (c->unk8 == 1 && c->unk9 != 0x25) {
            func_001B43C0(get_inventory_action_help_text_unchecked(0xE));
            return 1;
        }
        D_24B22C->unk3044 = 0;
        D_24B22C->unk3038 = BOXSTEP_START;
        return close_item_screen();
    case BOXSTEP_ASK_USE:
        if (dispatch_actor_context_callback(3, c, (u8 *)c + D_24B22C->unk306B + 0xC98) != 0) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            return close_item_screen();
        }
        func_001B43C0(get_inventory_action_help_text_unchecked(0xF));
        return 1;
    case BOXSTEP_MESSAGE:
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            request_bank_zero_sound_event_one();
        }
        return 1;
    case BOXSTEP_CONFIRM:
        kind = D_24B22C->unk303F;
        if (kind == 0xB) {
            if ((in->repeated & 1) && D_24B22C->unk303D == 1) {
                D_24B22C->unk303D = 0;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((in->repeated & 2) && D_24B22C->unk303D == 0) {
                D_24B22C->unk303D = 1;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        if (in->pressed & 0x20) {
            if (kind == 0xB) {
                D_38AE30.unk5 = 0;
                D_38AE30.target = D_24B22C->unk303D;
                dispatch_actor_context_callback(2, c, (u8 *)c + D_24B22C->unk3071 + 1 + 0xC98);
            } else {
                dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
            }
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3048 = 1;
            if (D_24B22C->unk303D == 0) {
                D_24B22C->unk3038++;
            }
            D_38AE30.depth = 1;
        } else if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_24B22C->unk3038++;
            D_38AE30.depth = 1;
        }
        return 1;
    case BOXSTEP_WAIT:
        D_00720BA0 = 1;
        D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
        return 1;
    case BOXSTEP_SWAP:
        clear_inventory_ui_selection_flag_candidate();
        move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        func_006BE460(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
        D_00720B84 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + in->boxItem * 0x98 + 0x20;
        D_00720B88 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
        if (in->pressed & 0x20) {
            pickup = &c->items[in->boxItem];
            item = (s16)*pickup;
            boxItem = (s16)((u8 *)c)[in->boxRow + 0xC99];
            if (item != 0 && item == c->unkC8C) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (item == 0 && boxItem == 0) {
                enable_inventory_ui_selection_flag();
                request_bank_zero_sound_event_one();
            } else {
                *pickup = boxItem;
                ((u8 *)c)[in->boxRow + 0xC99] = item;
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            }
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            clear_inventory_ui_selection_flag_candidate();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            enable_inventory_ui_selection_flag();
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level--;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
            return 0;
        }
        return 1;
    case BOXSTEP_STORE:
        clear_inventory_ui_selection_flag_candidate();
        move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        func_006BE460(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
        if (in->pressed & 0x20) {
            item = (s16)c->items[in->boxItem];
            if (item == 0) {
                boxItem = (s16)((u8 *)c)[in->boxRow * 9 + 0xC99];
                if (boxItem == 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    c->items[in->boxItem] = boxItem;
                    ((u8 *)c)[in->boxRow * 9 + 0xC99] = 0;
                    Char_TidyItems(c);
                    request_bank_zero_sound_event_zero();
                }
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3046 = 0;
                in->level = 0;
                in->boxRow = 0;
                clear_inventory_ui_selection_flag_candidate();
                D_24B22C->unk306E = 0;
                return 1;
            }
            rec = (u8 *)D_24B22C + D_24B22C->player * 0x720 + in->boxItem * 0x98;
            id = *(u16 *)(rec + 0x22);
            if (id < 0x12C || id >= 0x12F) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            group = (id == 0x12E) ? 2 : (id == 0x12D) ? 1 : 0;
            slot = find_free_extra_item_slot(c, group);
            if (slot == -1) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            boxItem = (s16)((u8 *)c)[in->boxRow * 9 + 0xC99];
            if (boxItem == 0) {
                c->items[in->boxItem] = boxItem;
                ((u8 *)c)[slot + 0xC98] = item;
                enable_inventory_ui_selection_flag();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
                return 1;
            }
            if (*(u16 *)((u8 *)D_24B22C + (in->boxRow * 9 + 1) * 0x98 + 0x1D3A) == id) {
                c->items[in->boxItem] = 0;
                ((u8 *)c)[slot + 0xC98] = item;
                enable_inventory_ui_selection_flag();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            } else {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        if (in->pressed & 0x10) {
            enable_inventory_ui_selection_flag();
            D_24B22C->unk3038 = BOXSTEP_WAIT;
            func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
            request_bank_zero_sound_event_one();
        }
        return 1;
    case BOXSTEP_MOVE:
        clear_inventory_ui_selection_flag_candidate();
        D_00720BA2 = 0;
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        func_006BE460(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
        D_00720B84 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        D_00720B88 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
        if (in->pressed & 0x20) {
            D_38AE30.target = D_24B22C->slot;
            dispatch_actor_context_callback(4, c, (u8 *)c + in->boxRow + 1 + 0xC98);
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            clear_inventory_ui_selection_flag_candidate();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            enable_inventory_ui_selection_flag();
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level--;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
            return 0;
        }
        return 1;
    }
    return 1;
}

/* A cutscene light's key record, and the block of values its light work starts from (0x34 bytes). */
typedef struct LightKey {
    u8 pad0[0x1 - 0x0];
    u8 unk1; /* 0x01 */
    u16 time; /* 0x02 */
    s16 flags; /* 0x04 */
    s16 list; /* 0x06 */
    f32 pos[3]; /* 0x08 */
    f32 unk14[3]; /* 0x14 */
    f32 unk20; /* 0x20 */
    u8 colorA[3]; /* 0x24 */
    u8 pad27[0x28 - 0x27];
    u8 colorB[3]; /* 0x28 */
    u8 pad2B[0x2C - 0x2B];
    f32 unk2C; /* 0x2C */
} LightKey;

typedef struct LightStart {
    f32 colorA[4];
    f32 colorB[4];
    f32 pos[3];
    f32 unk2C;
    f32 unk20;
} LightStart;

extern LightKey *D_0035FE60[][2]; /* per light: the key record of each of its two lists */
extern u8 *D_007122A0[32]; /* the light works */
f32 query_floor_height_and_return_class_with_local_scratch_candidate(const f32 *p, u8 *sub, s32 want);

/* REG-ONLY | 30 words off (170 vs 178) | confidence high | next: the File 1 draft of the same function (k_drafts.c) has the same body; the original converts the six colour bytes one after another, with the zero fills stored between.
   Binds a cutscene light's key record in list 0 (or just remembers it for list 1): the colours as 0 to 1 values, the position,
   the floor class under it and a kind chosen by the record's low bit. */
void bind_cutscene_light_key_record_and_initialize_normalized_color_core_candidate(LightKey *m, s8 i) {
    LightStart start;
    u8 floorClass;
    u8 *work;

    if (m->list == 0) {
        D_0035FE60[i][0] = m;
        if (m != NULL && D_007122A0 != NULL) {
            start.colorA[0] = (f32)(u32)m->colorA[0] / 255.0f;
            start.colorA[1] = (f32)(u32)m->colorA[1] / 255.0f;
            start.colorA[2] = (f32)(u32)m->colorA[2] / 255.0f;
            start.colorA[3] = 0;
            start.colorB[0] = (f32)(u32)m->colorB[0] / 255.0f;
            start.colorB[1] = (f32)(u32)m->colorB[1] / 255.0f;
            start.colorB[2] = (f32)(u32)m->colorB[2] / 255.0f;
            start.colorB[3] = 0;
            *(Vec3 *)start.pos = *(Vec3 *)m->pos;
            start.unk20 = m->unk20;
            start.unk2C = m->unk2C;
            query_floor_height_and_return_class_with_local_scratch_candidate(start.pos, &floorClass, 0xFF);
            work = D_007122A0[i & 0x1F];
            memcpy(work + 4, &start, 0x34);
            work[1] = floorClass;
            work[2] = (m->flags & 1) + 2;
        }
    } else {
        D_0035FE60[i][1] = m;
    }
}

extern s16 D_0023BD88; /* how many scene records */
void EvFlag_PutAsOurs(s32 id, s32 on);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void publish_actor_pending_interaction_code_candidate(void *o, s32 code);

/* A cutscene's scene record (a linked list) and the actor that is placed from the last one of a category. */
typedef struct SceneRec {
    u8 pad0[0x28 - 0x0];
    struct SceneRec *next;  /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    u8 type;                /* 0x30 */
    u8 pad31[0x40 - 0x31];
    s32 category;           /* 0x40 */
    u8 pad44[0x4C - 0x44];
    Vec3 pos;               /* 0x4C */
    s32 yaw;                /* 0x58 */
    u8 pad5C[0x6C - 0x5C];
    u32 kind;               /* 0x6C */
    u32 timer;              /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 pose;               /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    u16 flag;               /* 0x86 */
} SceneRec;

typedef struct {
    u8 pad0[0x38 - 0x0];
    Vec3 pos;               /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x92 */
    u8 pad94[0xAB8 - 0x94];
    s8 placed;              /* 0xAB8 */
    u8 action;              /* 0xAB9 */
    u8 padABA[0xABB - 0xABA];
    s8 unkABB;              /* 0xABB */
    Vec3 target;            /* 0xABC */
    s32 unkAC8;             /* 0xAC8 */
    f32 unkACC;             /* 0xACC */
    u8 padAD0[0xBB1 - 0xAD0];
    u8 unkBB1;              /* 0xBB1 */
} PlacedActor;


extern SceneRec *D_0023BD90;
extern u8 D_006D6D70[];
extern Vec3 D_006D7720[];
extern Vec3 D_006D7780[];

/* REWRITE | 85 words off (185 vs 227) | confidence high | next: the original writes the similar cases (0, 7, 2 to 5) out instead of sharing the tail.
   Places an actor where the last scene record of a category says (position, facing, action and timer by the record's
   kind) and sets the record's event flag; kind 6 also publishes interaction 0xB. */
void place_actor_from_last_matching_category_one_scene_record_candidate(PlacedActor *o, s32 category) {
    SceneRec *rec;
    SceneRec *last = NULL;
    f32 mat[16];
    f32 dir[3];

    if (D_0023BD88 == 0x80) {
        return;
    }
    for (rec = D_0023BD90; rec != NULL; rec = rec->next) {
        if (rec->type == 1 && rec->category == (u8)category) {
            last = rec;
        }
    }
    if (last == NULL) {
        return;
    }
    o->action = D_006D6D70[last->kind];
    if (last->flag != 0xFFFF) {
        EvFlag_PutAsOurs(last->flag, 1);
        o->action = 0x31;
    }
    switch (last->kind) {
    case 0:
    case 7:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        o->unkACC = last->timer;
        break;
    case 1:
        o->unkAC8 = last->yaw - 0x8000;
        o->yaw = last->yaw - 0x8000;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7720[o->unkBB1].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = 0.0f;
        o->unkABB = last->pose;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        func_00340310(0, o->yaw, 0, mat);
        flvecApplyMat33(dir, &D_006D7780[o->unkBB1].x, mat);
        func_003404F0(&o->pos.x, &last->pos.x, dir);
        o->target = o->pos;
        o->unkACC = last->timer;
        break;
    case 6:
        o->unkAC8 = last->yaw;
        o->yaw = last->yaw;
        o->target = last->pos;
        o->pos = o->target;
        publish_actor_pending_interaction_code_candidate(o, 0xB);
        return;
    }
    o->placed = 1;
}
/* A cutscene's actor, as the command applier reads it. */
typedef struct CueActor {
    s8 active; /* 0x000 */
    s8 placed; /* 0x001 */
    u8 variant; /* 0x002 */
    u8 unk3; /* 0x003 */
    u8 pad004[0x8 - 0x4];
    s8 act[4]; /* 0x008 */
    u8 pad00C[0x38 - 0xC];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    u16 angleX; /* 0x090 */
    u16 angleY; /* 0x092 */
    u16 angleZ; /* 0x094 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 padC0[0x54F - 0xC0];
    s8 castsShadow; /* 0x54F */
    u8 pad550[0xB50 - 0x550];
    s8 cueState; /* 0xB50 */
    u8 padB51[0xB54 - 0xB51];
    u32 cueKinds; /* 0xB54: one bit per command kind seen */
    s8 unkB58; /* 0xB58 */
    s8 unkB59; /* 0xB59 */
    s8 unkB5A; /* 0xB5A */
    s8 unkB5B; /* 0xB5B */
    f32 unkB5C; /* 0xB5C */
    s32 unkB60; /* 0xB60 */
    s32 unkB64; /* 0xB64 */
    s32 unkB68; /* 0xB68 */
    f32 unkB6C; /* 0xB6C */
    f32 unkB70; /* 0xB70 */
    f32 unkB74; /* 0xB74 */
    s32 unkB78; /* 0xB78 */
    s16 unkB7C; /* 0xB7C */
    s16 unkB7E; /* 0xB7E */
    s16 unkB80; /* 0xB80 */
    u8 padB82[0xB84 - 0xB82];
    s16 unkB84; /* 0xB84 */
    s16 unkB86; /* 0xB86 */
    f32 unkB88; /* 0xB88 */
    s32 unkB8C; /* 0xB8C */
    s32 unkB90; /* 0xB90 */
    u8 padB94[0xBA3 - 0xB94];
    u8 unkBA3; /* 0xBA3: whether the actor keeps its own size */
    u8 padBA4[0xBB0 - 0xBA4];
    u8 character; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBC8 - 0xBB2];
    u16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xBD2 - 0xBCA];
    u16 unkBD2; /* 0xBD2 */
    u8 padBD4[0xC60 - 0xBD4];
    s16 unkC60; /* 0xC60 */
    u8 padC62[0x1100 - 0xC62];
} CueActor;

typedef union CueWord {
    s32 i;
    f32 f;
    struct {
        s16 lo, hi;
    } h;
} CueWord;

/* One cutscene command: its kind at 0x01, then words that mean different things per kind. */
typedef struct CueCommand {
    u8 unk0;
    u8 kind; /* 0x01 */
    u8 unk2[2];
    CueWord w[7]; /* 0x04 */
} CueCommand;

extern f32 D_006E6CB0[][3];
extern f32 D_00724148[][5];
extern char D_00751EE0[];
extern u8 D_00361810;
s32 sprintf(char *buf, const char *fmt, ...);
void func_005A5FC0(void *o, s32 a);
void start_named_AFS_member(s32 n, const char *name);
void claim_and_bind_face_motion_instance_candidate(void *o, u16 a, u8 b, u16 c);

/* REWRITE | 76 words off (316 vs 305) | confidence high | next: the original converts the three angles through the float-to-unsigned sequence and copies pairs of floats with one double move; compare the F1 draft of the same function for the order of the stores.
   Applies one cutscene command to an actor: 0 places and turns it, 1 sets its animation and size, 2 its aim, 3
   binds a face motion by file name, 4 whether it casts a shadow, 5 and 6 two more timed values. */
void apply_seven_cutscene_actor_command_kinds_candidate(CueActor *o, CueCommand *c) {
    char name[0x80];
    f32 size;

    if (o == NULL) {
        return;
    }
    o->active = 1;
    o->act[0] = 6;
    o->cueState = 2;
    o->cueKinds |= 1 << c->kind;
    switch (c->kind) {
    case 0:
        o->pos[0] = c->w[0].f;
        o->pos[1] = c->w[1].f;
        o->pos[2] = c->w[2].f;
        o->angleX = 0.5f + 65536.0f * c->w[3].h.lo / 360.0f;
        o->angleY = 0.5f + 65536.0f * c->w[3].h.hi / 360.0f;
        o->angleZ = 0.5f + 65536.0f * c->w[4].h.lo / 360.0f;
        o->placed = 1;
        return;
    case 1:
        if (c->w[0].i != 0) {
            o->unkB58 = 1;
            o->unkB5B = c->w[1].i;
            o->unkB5C = c->w[5].i;
            if (c->w[4].h.lo != 0 && o->unkBB1 != 0) {
                o->unkB5B += 0x64;
            }
        } else {
            o->unkB58 = 0;
            o->unkB5B = o->character + c->w[1].i * 8;
            o->unkB59 = c->w[2].i;
            o->unkB5A = c->w[3].h.lo;
            o->unkB5C = c->w[5].i;
        }
        o->unkBA3 = c->w[6].i;
        if (o->unkBA3 == 0) {
            o->scale[0] = 1.0f;
            o->scale[1] = 1.0f;
            o->scale[2] = 1.0f;
            func_005A5FC0(o, 1);
        } else {
            if (o->variant == 0) {
                o->scale[0] = D_006E6CB0[o->character][0];
                o->scale[1] = D_006E6CB0[o->character][1];
                o->scale[2] = D_006E6CB0[o->character][2];
            } else {
                if (o->variant == 1) {
                    size = D_00724148[o->unkBC8][0];
                } else {
                    size = D_00357500[o->unk3].defs[o->unkBD2].scale;
                }
                o->scale[2] = size;
                o->scale[1] = size;
                o->scale[0] = size;
            }
            func_005A5FC0(o, 1);
        }
        o->cueState = 1;
        return;
    case 2:
        o->unkB60 = c->w[0].h.lo;
        o->unkB68 = c->w[1].i;
        o->unkB6C = c->w[2].f;
        o->unkB70 = c->w[3].f;
        o->unkB74 = c->w[4].f;
        o->unkB78 = c->w[5].i;
        o->unkB64 = D_0035FFD0.sets[c->w[0].h.hi].id;
        return;
    case 3:
        sprintf(name, D_00751EE0, *(u16 *)0x3137BA, D_00361810, c->w[0].h.hi, (s8)(o->variant == 0 ? o->character + 1 : 0));
        start_named_AFS_member(1, name);
        claim_and_bind_face_motion_instance_candidate(o, c->w[1].h.lo, D_00361810, c->w[0].h.hi);
        return;
    case 4:
        o->castsShadow = c->w[4].i;
        return;
    case 5:
        o->unkB7C = c->w[0].h.lo;
        o->unkB7E = c->w[0].h.hi;
        o->unkB80 = c->w[1].h.lo;
        o->unkC60 = o->unkB7C;
        return;
    case 6:
        o->unkB88 = c->w[0].f;
        o->unkB84 = c->w[2].f;
        o->unkB86 = c->w[1].f;
        o->unkB8C = c->w[4].i;
        o->unkB90 = c->w[5].i;
        return;
    default:
        o->cueState = 0;
        return;
    }
}

#include "message.h"

/* One of the loaded message's character entries (D_00360E80[i][7]): 0xFFFF in time means unused. */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character by id, 3 one of the players listed in the message */
    s16 param;          /* 0x06: the character id (kind 0); 0 for the first free one (kind 3) */
    u8 unk8[2];
    s16 flag;           /* 0x0A */
    u8 unkC[0x24 - 0xC];
} CastEntry;

extern CastEntry *D_00360E80[16][8];
extern s16 D_003617F6; /* how many cast entries the message has */
extern s32 D_0036181C; /* the listed player that owns the item, plus 1 */
extern s32 D_0036190C; /* how many players the message lists */
ActorM *find_inactive_temporary_scene_actor(void);
void append_scene_character_reservation_unchecked(s8 v);
s32 func_005C0020(s32 v);
void configure_scene_actor(ActorM *actor, MsgSet *set, s32 flag);
void func_005BFFA0(void *src, s8 n);

/* Takes a player slot for the character, reserves it and sets it up from the message's set i. */
static void ReserveListedCharacter(CastEntry *e, s32 i, u8 chr) {
    ActorM *actor = find_inactive_temporary_scene_actor();

    actor->unkBB0 = chr;
    append_scene_character_reservation_unchecked(actor->unkBB0);
    configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
}

/* Searches the message's listed characters for one nobody has reserved and gives it to entry e. */
static s32 ReserveFirstFreeCharacter(CastEntry *e, s32 i) {
    s32 k;

    for (k = 0; k < D_0036190C; k++) {
        if (func_005C0020(D_0035FFD0.chr[k]) == 0) {
            ReserveListedCharacter(e, i, D_0035FFD0.chr[k]);
            return 1;
        }
    }
    return 0;
}

/* REWRITE | 213 words off (185 vs 308) | confidence high | next: the original writes the free-character search out four times (the two helpers become inline code) and reserves before configuring in one branch.
   When a message starts: reserves and sets up the characters its entries ask for (by id, or from the listed players)
   and tells the game which ids are taken. */
void reserve_and_allocate_scene_character_instances_candidate(void) {
    s8 ids[0x20];
    s32 i;
    s32 used = 0;
    s32 kinds = 0;
    s32 placed;
    s8 nIds;
    CastEntry *e;
    ActorM *actor;

    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF) {
            switch (e->kind) {
            case 0:
                kinds |= 1;
                break;
            case 3:
                kinds |= 2;
                break;
            }
        }
    }
    if (kinds == 0) {
        return;
    }
    placed = 1;
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 3 && e->param == 0) {
            placed = 0;
        }
    }
    nIds = 0;
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time != 0xFFFF && e->kind == 0) {
            ids[nIds] = e->param;
            nIds++;
        }
    }
    func_005BFFA0(ids, nIds);
    for (i = 0; i < D_003617F6; i++) {
        e = D_00360E80[i][7];
        if (e->time == 0xFFFF) {
            continue;
        }
        switch (e->kind) {
        case 0:
            actor = find_inactive_temporary_scene_actor();
            actor->unkBB0 = e->param;
            configure_scene_actor(actor, &D_0035FFD0.sets[i], e->flag ^ 1);
            append_scene_character_reservation_unchecked(actor->unkBB0);
            used++;
            break;
        case 3:
            if (e->param == 0) {
                if (D_0036181C != 0 && func_005C0020(D_0035FFD0.chr[D_0036181C - 1]) == 0) {
                    ReserveListedCharacter(e, i, D_0035FFD0.chr[D_0036181C - 1]);
                    placed = 1;
                    used++;
                } else if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            } else if (D_0036190C - (used + 1) >= 0 && placed != 0) {
                if (ReserveFirstFreeCharacter(e, i)) {
                    placed = 1;
                    used++;
                }
            }
            break;
        }
    }
}
s32 resolve_directed_angular_volume_contact_point_candidate(f32 radius, f32 arg2, f32 arg3, const f32 *center, const f32 *from, s32 a2, f32 *out);

/* Writes the contact into the target like record_hit_on_target does, for the sweep of an angular volume: the direction
   is from the hit shape's centre to the start of the sweep. The first group (attacks that hit every target) writes the
   direction before it calls the serial counter, the second group after. */
static void record_volume_hit(ContactTarget *t, HitPacket *p, const f32 *hit, const f32 *from, const f32 *center, s32 shape, s32 immediate) {
    HitRecord *rec = p->rec;
    u8 kind;
    f32 score;

    t->hitCount++;
    score = func_0054C600(t, p, &kind);
    if (t->power < rec->power) {
        t->power = rec->power;
        t->unk142 = rec->kind;
        t->unk143 = rec->unk17;
        t->unk151 = rec->unk1B;
        probabilistically_set_contact_response(t, p);
        t->unk13D = rec->unk4;
        t->unk140 = kind;
        t->unk141 = rec->unk12;
        t->unk14C = rec->unk7;
        t->unk14D = rec->unk8;
        if (immediate) {
            t->dir[0] = from[0] - center[0];
            t->dir[1] = from[1] - center[1];
            t->dir[2] = from[2] - center[2];
            flvecNormalize(t->dir);
        }
        t->unk11C = p->unk8;
        t->unk144 = p->unk2C;
        record_contact_actor_identity_pairs_and_increment_related_response_serial_candidate(t, p);
        t->point[0] = hit[0];
        t->point[1] = hit[1];
        t->point[2] = hit[2];
        if (!immediate) {
            t->dir[0] = from[0] - center[0];
            t->dir[1] = from[1] - center[1];
            t->dir[2] = from[2] - center[2];
            flvecNormalize(t->dir);
        }
        t->shape = shape;
        if (score > 1.0f) {
            convert_response_code_three_to_nine(t);
        }
    }
}

/* REWRITE | 243 words off (145 vs 301) | confidence high | next: the original writes the best-hit record out twice; the keep-the-best state is three separate floats (best point) and a distance. The direction in the final record uses the shape position pointer left over from the last target tested.
   Sweeps an angular volume (the extra two float arguments describe its opening) against the hit shapes of every target.
   An attack that hits every target records on the first shape that is hit in each; any other attack records on the single
   closest shape of all. Returns how many shapes were hit. */
s32 func_0054ADF0(HitPacket *p, const f32 *from, s32 aim, f32 openA, f32 openB) {
    f32 hit[3];
    f32 best[3];
    s32 which;
    f32 bestDist = 0.0f;
    s32 bestShape;
    ContactTarget *bestTarget = NULL;
    ContactTarget *t;
    s32 total = 0;
    s32 recorded;
    u32 i;
    u32 j;
    f32 (*pos)[3];
    u8 *shapeData;
    f32 d;

    for (i = 0; i < D_0023BE08; i++) {
        t = (ContactTarget *)D_003937A0[i];
        if (func_0054B2B0(p, t) != 0) {
            shapeData = t->shapeData;
            recorded = 0;
            pos = t->shapePos;
            for (j = 0; j < t->shapeCount; j++, pos++, shapeData += 0x14) {
                if (recorded != 0) {
                    continue;
                }
                if ((p->rec->flags16 & 0x20) && Coll_IsBlockedOnGrid0(from, (f32 *)pos, 0x2FFFF, 0, &which) == 1) {
                    continue;
                }
                if (resolve_directed_angular_volume_contact_point_candidate(*(f32 *)(shapeData + 0xC), openB, openA, (f32 *)pos, from, aim, hit) != 1) {
                    continue;
                }
                d = flAbs(flvecCalcDistance(from, hit));
                if (p->rec->flagsD & 1) {
                    recorded = 1;
                    record_volume_hit(t, p, hit, from, (f32 *)pos, j, 1);
                } else if (total == 0 || d < bestDist) {
                    bestDist = d;
                    bestShape = j;
                    bestTarget = t;
                    best[0] = hit[0];
                    best[1] = hit[1];
                    best[2] = hit[2];
                }
                total++;
            }
        }
    }
    if (total != 0 && !(p->rec->flagsD & 1)) {
        record_volume_hit(bestTarget, p, best, from, (f32 *)pos, bestShape, 0);
    }
    return total;
}

/* One animated channel of a scene piece: the key data (an offset in the animation file), the number of keys and the channel it drives. */
typedef struct SceneTrack {
    s32 keys; /* 0x00: offset of the key data */
    s16 count; /* 0x04 */
    s16 channel; /* 0x06 */
} SceneTrack;

/* A group of tracks: where they start (an offset in the animation file) and how many. */
typedef struct SceneTrackSet {
    s32 tracks; /* 0x00 */
    u8 pad04[3];
    u8 count; /* 0x07 */
} SceneTrackSet;

/* The values one piece reads from its tracks: three scale or translation floats, three more, and three angles. */
typedef struct PieceChannels {
    f32 unk0[3]; /* 0x00: channels 6 to 8 */
    f32 unkC[3]; /* 0x0C: channels 0 to 2 */
    s16 angle[3]; /* 0x18: channels 3 to 5, in 1/65536 of a turn */
} PieceChannels;

typedef struct SceneObject {
    u8 pad000[0x10];
    s16 frame; /* 0x010 */
    u8 pad012[0x1F4 - 0x12];
    u8 *animation; /* 0x1F4: its animation block; the animation file starts at the pointer at 0x1C */
} SceneObject;

f32 Key_Interpolate(void *keys, s32 frame, s32 n);

/* REWRITE | 96 words off (178 vs 223) | confidence high | next: the original computes each of the three angle conversions out in its own switch arm and divides by 16.0f with a separate constant load per arm; write the six arms out instead of sharing the conversion.
   Samples one group of a scene piece's animation tracks at the piece's current frame into its channels: translation and
   scale as floats (key value divided by 16) and the three angles as 16-bit values. */
void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(SceneObject *obj, PieceChannels *out, u32 group, s32 sub) {
    u8 *file = *(u8 **)(obj->animation + 0x1C);
    SceneTrackSet *set = (SceneTrackSet *)(file + *(s32 *)(file + (group & 0xFFFF) * 0x14) + sub * 8);
    SceneTrack *track = (SceneTrack *)(file + set->tracks);
    s32 i;

    for (i = 0; i < set->count; i++, track++) {
        u8 *keys = file + track->keys;

        switch (track->channel) {
        case 0:
            out->unkC[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 1:
            out->unkC[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 2:
            out->unkC[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 3:
            out->angle[0] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 4:
            out->angle[1] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 5:
            out->angle[2] = 0.5f + 65536.0f * (0.021972656f * Key_Interpolate(keys, obj->frame, track->count)) / 360.0f;
            break;
        case 6:
            out->unk0[0] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 7:
            out->unk0[1] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        case 8:
            out->unk0[2] = Key_Interpolate(keys, obj->frame, track->count) / 16.0f;
            break;
        }
    }
}

typedef struct SlotCurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} SlotCurveKey;

/* A task that places a model slot's matrix along the first segment of a scripted curve. */
typedef struct SlotCurveTask {
    u8 pad00[6];
    u8 slot; /* 0x06: model slot */
    u8 pad07[2];
    u8 curve; /* 0x09: which curve */
    u8 kind; /* 0x0A: 0 turns about the vertical axis, 1 and 3 move along x or z in the model's frame, 2 moves up */
    u8 pad0B;
    s16 frame; /* 0x0C */
    u8 pad0E[0x20 - 0xE];
    f32 mat[16]; /* 0x20 */
} SlotCurveTask;

extern u8 D_00470090[];
extern SlotCurveKey *D_006ED8D0[];
u32 flConvertRtoS(f32 rad);
void flmatInit(f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* REWRITE | 129 words off (122 vs 192) | confidence high | next: the original copies the model slot's matrix at the start of every arm with its own word loop (the first arm from D_00470BB0, the others from D_00470090 plus 0xB20, the same place) and reads the vector result at sp70 and sp78 as two separate floats.
   Evaluates the first key segment of a scene slot's curve at the task's frame, without moving on to the next segment, and writes the result into the task's matrix: a turn about the vertical axis, or an offset of the slot's own position along one axis. */
void evaluate_scene_slot_first_curve_segment_into_matrix_without_advancement_candidate(SlotCurveTask *t) {
    f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);
    SlotCurveKey *key = D_006ED8D0[t->curve];
    f32 value;
    f32 rot[16];
    f32 vec[3];
    f32 moved[3];
    s32 i;

    for (i = 0; i < 16; i++) {
        t->mat[i] = saved[i];
    }
    value = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value;
    switch (t->kind) {
    case 0:
        func_00340310(0, flConvertRtoS(value) & 0xFFFF, 0, rot);
        flmatInit(t->mat);
        flmatMul33(t->mat, rot, saved);
        t->mat[12] = saved[12];
        t->mat[13] = saved[13];
        t->mat[14] = saved[14];
        t->mat[15] = saved[15];
        return;
    case 1:
        vec[0] = value;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        flvecApplyMat33(moved, vec, t->mat);
        t->mat[12] = saved[12] + moved[0];
        t->mat[14] = saved[14] + moved[2];
        return;
    case 2:
        t->mat[13] = saved[13] + value;
        return;
    case 3:
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = value;
        flvecApplyMat33(moved, vec, t->mat);
        t->mat[12] = saved[12] + moved[0];
        t->mat[14] = saved[14] + moved[2];
        return;
    }
}

/* A collision proxy: what a room object (a door, a ladder, a pushable) tells an actor that touches it. */
typedef struct AnchorProxy {
    u8 pad00[0x20];
    s32 unk20; /* 0x20 */
    u8 pad24[0x34 - 0x24];
    u8 *actor; /* 0x34: the actor that touched it */
    u8 pad38[0x48 - 0x38];
    s32 yaw; /* 0x48 */
    s32 kind; /* 0x4C: 2, 4, 5 and 6 act on the actor; 3 is ignored */
    u8 pad50[0x58 - 0x50];
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 slot; /* 0x60: model slot of the object */
} AnchorProxy;

/* The members of the touching actor this function sets (File 2 layout). */
typedef struct AnchorActor {
    u8 pad000[2];
    u8 type; /* 0x002: 0 a player, 1 an enemy */
    u8 pad003[0x92 - 0x3];
    s16 angleY; /* 0x092 */
    u8 pad094[0x54B - 0x94];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xAB8 - 0x54C];
    s8 placed; /* 0xAB8 */
    s8 action; /* 0xAB9 */
    s8 unkABA; /* 0xABA */
    s8 unkABB; /* 0xABB */
    f32 target[3]; /* 0xABC */
    s32 unkAC8; /* 0xAC8 */
} AnchorActor;

extern u8 D_00470090[];
extern f32 D_006D6D80[3];
extern f32 D_006D77A0[3];
extern f32 D_006D77B8[3];
extern f32 D_006D77D0[3];
void flmatGetTrans(f32 *out, f32 *m);
void flvecCopy(f32 *dst, const f32 *src);
f32 flvecInnerProduct(const f32 *a, const f32 *b);
s32 is_locally_controlled_actor(void *actor);

/* REWRITE | 206 words off (210 vs 294) | confidence medium | next: the original keeps the offset vector choice and the final kind choice as separate branches for each actor type and writes the vectors with a copy of eight plus four bytes; the player and enemy paths share the tail in the draft.
   Decides how a touching actor reacts to a room object (kinds 2, 4, 5 and 6 of the proxy): a player on an object of kind 4 or 5 takes a ladder or door route with
   its action; any actor in front of the object (not walking away from it) is given the object's position and facing as its
   target and an action chosen by the kind. Kind 3 does nothing. */
void collision_proxy_classify_scene_anchor_actor_phase_with_facing_gate_candidate(AnchorProxy *p) {
    f32 view[3];
    f32 rot[16];
    f32 where[3];
    f32 away[3];
    f32 front[3];
    f32 faceDir[3];
    AnchorActor *a;
    s32 kind;

    view[0] = D_006D6D80[0];
    view[1] = D_006D6D80[1];
    view[2] = D_006D6D80[2];
    a = (AnchorActor *)p->actor;
    if (!((a->type == 0 || a->type == 1) && p->kind != 3)) {
        return;
    }
    func_00340310(0, p->yaw, 0, rot);
    flmatGetTrans(where, (f32 *)(D_00470090 + (p->slot << 6) + 0xB20));
    kind = p->kind;
    if (a->unk54B == 0x1A) {
        if (kind == 2 || (a->type == 0 && kind == 6)) {
            return;
        }
        if (kind == 5) {
            if (a->type == 0) {
                if (is_locally_controlled_actor(a) != 0) {
                    *(u8 *)0x4912D5 = p->unk5C;
                    *(u8 *)0x4912D7 = 4;
                    *(u16 *)0x3137C0 = *(u16 *)0x3137BA;
                    *(s16 *)0x3137C2 = p->unk58;
                }
                a->unkABA = 1;
            }
            a->action = 0x10;
            a->placed = 1;
            return;
        }
        if (kind == 4) {
            if (a->type == 0) {
                if (is_locally_controlled_actor(a) != 0) {
                    *(u8 *)0x4912D7 = 4;
                    *(u8 *)0x4912D5 = p->unk5C | 0x80;
                    *(u16 *)0x3137C0 = *(u16 *)0x3137BA;
                    *(s16 *)0x3137C2 = p->unk58;
                }
                a->unkABA = 1;
            }
            a->action = 0xF;
            a->placed = 1;
            return;
        }
        a->action = 0xE;
        flvecCopy(a->target, where);
        a->target[1] = p->unk20;
    } else {
        if (kind == 4) {
            return;
        }
        if (a->type == 0 && kind == 6) {
            flvecApplyMat33(away, D_006D77D0, rot);
        } else if (kind == 2) {
            flvecApplyMat33(away, D_006D77B8, rot);
        } else {
            flvecApplyMat33(away, D_006D77A0, rot);
        }
        func_003404F0(front, where, away);
        flvecNormalize(away);
        func_00340310(0, a->angleY, 0, rot);
        flvecApplyMat33(faceDir, view, rot);
        if (flvecInnerProduct(away, faceDir) > 0.0f) {
            return;
        }
        flvecCopy(a->target, front);
        if (a->type == 0 && p->kind == 6) {
            a->action = 0x16;
        } else if (p->kind == 2) {
            a->action = 0xD;
        } else {
            a->action = 0xB;
        }
    }
    a->placed = 1;
    a->unkAC8 = p->yaw;
    a->unkABB = p->slot;
}

extern u32 D_003064E8[][12]; /* the pads: the first word holds the direction bits */
extern u8 D_00389749[]; /* whether the action after each one exists */
s32 is_session_submode_1_or_2();

/* REWRITE | 176 words off (137 vs 194) | confidence high | next: the original reads the pad's direction nibble again in every mode with its own multiply by 0x30; read it once into a local before the switch.
   Moves one of the item screen's cursors one step by the pad direction (1 less, 2 more): mode 0 the item (0 to 3), mode 1 the
   action (stopping at the last action that exists), mode 4 a two-way choice, mode 6 the target (0 to 3). Plays the cursor
   sound when the cursor moved. */
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(InvChar *c, s32 mode) {
    u32 padIndex = 0;
    u32 word;
    u32 dir;
    u8 old;
    u8 v;

    if (is_session_submode_1_or_2() != 1) {
        padIndex = c->pad;
    }
    word = D_003064E8[padIndex & 0xFF][0];
    dir = (word | ((word & 0xF0000) >> 16)) & 0xF;
    switch (mode & 0xFF) {
    case 0:
        if (dir == 1) {
            if (D_38AE30.item > 0) {
                D_38AE30.item--;
                request_bank_zero_sound_event_two();
            }
        } else if (dir == 2) {
            if (D_38AE30.item < 3) {
                D_38AE30.item++;
                request_bank_zero_sound_event_two();
            }
        }
        break;
    case 1:
        old = D_38AE30.action;
        if (dir == 1) {
            D_38AE30.action = old - (old > 0);
        } else if (dir == 2) {
            D_38AE30.action = old + ((old >= 7) ? 0 : (D_00389749[old] != 0));
        }
        if (old != D_38AE30.action) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 4:
        old = D_38AE30.target;
        if (dir == 1) {
            v = old - (old > 0);
            D_38AE30.target = v;
        } else if (dir == 2) {
            v = old + (old < 1);
            D_38AE30.target = v;
        }
        if (old != D_38AE30.target) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 6:
        if (dir == 1) {
            if (D_38AE30.target > 0) {
                D_38AE30.target--;
                request_bank_zero_sound_event_two();
            }
        } else if (dir == 2) {
            if (D_38AE30.target < 3) {
                D_38AE30.target++;
                request_bank_zero_sound_event_two();
            }
        }
        break;
    }
}

void motion_event_callback_5a0920_no_op(MotionActor *t, f32 speed);
void scenario_one_motion640_position_audio34(MotionActor *t, f32 speed);
void motion_event_callback_5a0990_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09a0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09b0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09c0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09d0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09e0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a09f0_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a00_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a10_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0a20_no_op(MotionActor *t, f32 speed);
void scenario1c_motion64a64b_kind0_audio(MotionActor *t, f32 speed);
void motion_event_callback_5a0b30_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b40_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b50_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b60_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b70_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b80_no_op(MotionActor *t, f32 speed);
void motion_event_callback_5a0b90_no_op(MotionActor *t, f32 speed);

#endif
