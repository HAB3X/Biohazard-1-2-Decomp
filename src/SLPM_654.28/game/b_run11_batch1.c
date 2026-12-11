/* GAME.BIN (File 1 only): UI functions from 0x6AC3C0 to 0x6B5330 (run 11) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "options.h"
#include "uiscreen.h"
#include "object.h"
#include "sprite2d.h"

/* The sub-page numbers of the item screen: current and previous. */
typedef struct {
    u8 pad[0x33BE];
    u8 cur;
    u8 prev;
    s8 unk33C0;
} SubpageView;

typedef struct {
    s16 id;
    s8 kind;
    s8 flip;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UiSprite;

/* One slot of a player's item list on the inventory screen (stride 0x98). */
typedef struct {
    u8 present;
    u8 id;
    u16 content;
    s16 count;
    u8 pad6[0x48 - 6];
    s32 flags;
    u8 pad4C[0x98 - 0x4C];
} InvCell;

/* One entry of the icon atlas table (8 bytes): the picture's size is at +6 and +7. */
typedef struct {
    u8 pad[6];
    u8 w;
    u8 h;
} AtlasEntry;

extern Options D_00306590;
extern SubpageView D_00720BE0;
extern u8 D_00723FA0[];
extern u8 D_0048BF7D[];
extern u8 D_00720BE5[];
extern u8 D_00720790[];
extern u8 D_0070DBF0[];
extern u8 D_0070DC10[];
extern s16 D_006FEDC0[];
extern s16 D_006FEDC2[];
extern u8 *D_0023BFB4;

/* The menu state's members that the text-bank loader fills (see UiScreen). */
typedef struct {
    u8 pad0[0x3038];
    u8 unk3038;
    u8 pad3039[0x3078 - 0x3039];
    s16 unk3078;
    u8 pad307A[0x307E - 0x307A];
    u8 unk307E;
    u8 unk307F;
    u8 pad3080[0x3100 - 0x3080];
    u8 *unk3100;
    u8 *unk3104;
    s8 unk3108;
} UiTail;

void func_006B6330(void *a, u8 *src, s32 from, s32 to);
s32 disabled_feature_query_zero(s32 slot);
s32 test_byte_bank_flag_unbounded(u32 n);
extern volatile u8 D_00389742[];
s8 Item_Combine(u8 ia, u8 ib);
void ItemSlot_PutAway(u8 slot);
void Char_TidyItems(DrawObjFull *o);
void DemoCameraRequest(s32 id, s32 bank);
void mark_selected_actor_context_notification(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_zero(void);
s32 rescache_lookup_current(s32 id);
void admit_texture_palette_residency(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
s32 emit_textured_sprite_from_desc(Sprite2D *s);
extern DrawObjFull D_00476DD0[];
extern u8 D_00720B81[];
extern u8 D_0070DDC8[];
extern UiSprite D_006FEA80[];
extern UiSprite D_006FE9F0[];
extern UiSprite D_006FEAD0[];
extern UiSprite D_006FEDE0[];
extern AtlasEntry D_006FE570[];
extern u8 D_00720B80[];
extern u8 D_00723F94[];
extern s16 D_0023B208;

s32 test_item_detail_shown(s32 flags, u16 content);
void func_006B5440(s32 n);
s32 count_cbyte_ui_descriptors(UiSprite *s);
void func_006B5B60(s32 player, s32 slot);
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void);
void enqueue_item_icon_map_packets(void);
void func_006B4C70(void);
void draw_and_count_down_inventory_transient(void);
void func_006B7020(void);
void func_006B6F00(void);
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two(void);
s32 resolve_and_decode_item_name_for_obtained_notification_candidate(s32 item);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *s, s32 n, u32 color);

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2. */
void cycle_ui_subpage(void) {
    SubpageView *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->prev = v->cur;
        if (v->cur == 2) {
            v->cur = 0;
        } else {
            v->cur++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->unk33C0 = 0;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player. */
void show_local_player_obtained_item_text(s32 item, u8 slot) {
    s32 name;
    s32 x;
    s32 len;

    if (slot == D_0048BF7D[0] && D_00720BE5[0] != 0x10) {
        D_00720790[0] = 0;
        name = resolve_and_decode_item_name_for_obtained_notification_candidate(item);
        if (D_00306590.unk3D == 0) {
            sprintf(D_00720790, D_0070DBF0, name);
        } else {
            sprintf(D_00720790, D_0070DC10, name);
        }
        len = strlen(D_00720790) - 8;
        x = (0x280 - len * 10) / 2;
        create_text_message_unless_suppressed(7, x, 0x17C, 0x5A, 0x14, D_00720790);
    }
}

/* Combines the item in hand (slot) with the selected inventory item and applies the result: refusal
   sound, the two items merged into one, or one of them consumed. */
/* match: D_00389742 (the selected slot) is volatile: the original reads it again for each use instead of
   keeping the first read. */
void func_006B3000(DrawObjFull *o, u8 *slot) {
    o->unkDA2 = *slot;
    o->unkDA3 = o->unkC88[D_00389742[0]];
    switch (Item_Combine(*slot, o->unkC88[D_00389742[0]])) {
    case 0:
        request_bank_zero_sound_event_three();
        break;
    case 1:
        DemoCameraRequest(5, 0);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 2:
        DemoCameraRequest(5, 0);
        if (*slot == o->unkC7C) {
            ItemSlot_PutAway(*slot);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        *slot = 0;
        o->unkC88[0x1C] = o->unkC88[D_00389742[0]];
        o->unkC88[D_00389742[0]] = 0;
        Char_TidyItems(o);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    case 3:
        DemoCameraRequest(5, 0);
        if (o->unkC88[D_00389742[0]] == o->unkC7C) {
            ItemSlot_PutAway(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = 0;
        }
        o->unkC88[D_00389742[0]] = 0;
        if (slot != &o->unkC88[0x1C]) {
            o->unkC88[0x1C] = *slot;
            *slot = 0;
        }
        Char_TidyItems(o);
        mark_selected_actor_context_notification(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero();
        break;
    }
}

/* Draws one icon of the item atlas (five icons per row, 0x30 pixels each) from the icon id, n cells
   wide, at (x, y); mode 1 draws it fully opaque white, any other value half-transparent. */
void func_006B42E0(u32 id, s32 b, s32 n, s32 x, s32 y, s32 mode) {
    Sprite2D s;
    s32 tex;

    tex = rescache_lookup_current(0x2604);
    if (tex != 0) {
        admit_texture_palette_residency(1, &tex);
        flSetRenderState(4, tex);
        if (mode == 1) {
            s.color = -1;
        } else {
            s.color = 0x80FFFFFF;
        }
        s.x = x;
        s.y = y;
        s.w = n * 0x30;
        s.h = 0x30;
        s.u0 = (id % 5) * 0x30;
        s.v0 = (id / 5) * 0x30;
        s.u1 = s.u0 + 0x30;
        s.v1 = s.v0 + 0x30;
        emit_textured_sprite_from_desc(&s);
    }
}

/* For an entry in use whose record (the pointer at 0x94) names an icon (its byte 1 is not 0xFF): draws that icon with
   append_consecutive_item_icon_uploads, or with func_006B42E0 when the entry's byte 0x4D is
   set. The sixth parameter is passed on unchanged. */
void func_006B4400(s32 unused, s32 x, s32 y, u8 *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e[0] != 0) {
        d = FIELD(e, u8 *, 0x94);
        if (d != NULL) {
            id = d[1];
            if (id != 0xFF) {
                b = d[0];
                n = d[2];
                if (e[0x4D] == 0) {
                    append_consecutive_item_icon_uploads(id, b, n + 1, x, y, mode);
                } else {
                    func_006B42E0(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}

/* Draws a row of digit sprites from a zero-terminated string of digit codes, skipping leading
   zeros; an all-zero string still draws one zero. D_006FEDC0 and D_006FEDC2 hold the row's x and y
   per index. */
void func_006B5330(s32 idx, s8 *digits) {
    UiSprite s;
    s32 started;

    s.id = 0x65;
    s.kind = 0;
    s.flip = 0;
    s.x = D_006FEDC0[idx * 2];
    s.y = D_006FEDC2[idx * 2];
    started = 0;
    s.w = 10;
    s.h = 16;
    while (*digits != 0) {
        if (started != 0 || *digits != 0x30) {
            started = 1;
            s.id = (s8)(s32)*digits + 0x35;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
        }
        digits++;
        s.x += 10;
    }
    if (started == 0) {
        s.x -= 10;
        s.id = 0x65;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
    }
}

/* Draws, for the local player, the item count next to each of its listed slots (and the extra storage slot),
   marking the slot of the item in hand. With the selection mode on it draws the grouped counts instead. */
void func_006B54B0(s32 player) {
    InvCell *c;
    s32 i;
    DrawObjFull *o;
    s32 j;
    s32 n;
    s32 held;
    u8 buf[0x10];

    if (player == D_0048BF7D[0]) {
        o = &D_00476DD0[player];
        if (D_00720B81[0] == 0) {
            c = (InvCell *)((u8 *)D_0023BFBC + player * 0x720 + 0x20);
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (c->present != 0) {
                    if (test_item_detail_shown(c->flags, c->content) == 1) {
                        sprintf(buf, D_0070DDC8, c->count);
                        func_006B5330(i, (s8 *)buf);
                    }
                    held = o->unkC7C;
                    if (held != 0 && c->id == (u8)held) {
                        func_006B5440(i);
                    }
                }
            }
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            if (c->present != 0) {
                if (test_item_detail_shown(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    func_006B5330(i, (s8 *)buf);
                }
                held = o->unkC7C;
                    if (held != 0 && c->id == (u8)held) {
                    func_006B5440(i);
                }
            }
        } else {
            c = (InvCell *)((u8 *)D_0023BFBC + 0x1D38);
            c++;
            if (o->unkB98 == 7) {
                j = 0;
                n = 0;
                do {
                    for (i = 0; i < 9; i++, c++) {
                        if (c->present != 0) {
                            n++;
                        }
                    }
                    if (n != 0) {
                        sprintf(buf, D_0070DDC8, n);
                        func_006B5330(j, (s8 *)buf);
                    }
                    j++;
                    n = 0;
                } while (j < 3);
                return;
            }
            for (i = 0; i < D_0023BFBC->unk3109[player]; i++, c++) {
                if (test_item_detail_shown(c->flags, c->content) == 1) {
                    sprintf(buf, D_0070DDC8, c->count);
                    func_006B5330(i, (s8 *)buf);
                }
                held = o->unkC7C;
                    if (held != 0 && c->id == (u8)held) {
                    func_006B5440(i);
                }
            }
        }
    }
}

extern u8 *D_006FE520[];        /* per action menu: its action list, ended by 0xFF */
extern s16 D_006FED50[][2];     /* the position of each action's row (x, y) */
extern UiSprite D_006FED70;     /* the row's background */
extern UiSprite D_006FED7C;    /* the highlight over the chosen row */
extern u8 D_00720B82;           /* the chosen row */
extern u8 D_00720BA0;           /* the popup is open */
extern u8 D_00720BA1;           /* which action menu */
void set_active_font_cursor_xy(s32 x, s32 y);
void set_font_line_and_advance_size(s32 size);
void set_active_font_packed_rgba(u32 rgba);
u8 *get_inventory_menu_label(s32 n);
void func_001B43C0(u8 *text);

/* Draws the item action popup: a background and a label for each action of the open menu, and a highlight behind the
   chosen one. */
#ifdef NON_MATCHING   /* 106 vs 123 words: the original keeps the stack addresses of the sprite x and y fields in saved registers and copies the highlight sprite in a 3-step halfword loop; mine copies it with one doubleword and one word move */
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void) {
    UiSprite row;
    UiSprite highlight;
    u8 *action;
    s32 i;
    s16 x;
    s16 y;

    if (D_00720BA0 == 0) {
        return;
    }
    action = D_006FE520[D_00720BA1];
    if (action == NULL || ((UiTail *)D_0023BFBC)->unk3038 >= 5) {
        return;
    }
    set_font_line_and_advance_size(0x10);
    set_active_font_packed_rgba(0x80808080);
    row = D_006FED70;
    highlight = D_006FED7C;
    for (i = 0; *action != 0xFF; i++, action++) {
        x = D_006FED50[i][0];
        y = D_006FED50[i][1];
        row.x = x;
        row.y = y;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&row, 1, -1);
        if (D_00720B82 == i) {
            highlight.x = x;
            highlight.y = y;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&highlight, 1, -1);
        }
        set_active_font_cursor_xy(x + 0x12, y + 4);
        if (D_00720BA1 == 9 && *action == 4) {
            func_001B43C0(get_inventory_menu_label(0xB));
        } else {
            func_001B43C0(get_inventory_menu_label(*action - 1));
        }
    }
}
#endif

/* Draws the whole inventory screen (backdrop pieces, the player tabs and every list) when a player is selected. */
void func_006B60E0(void) {
    UiSprite s;
    s32 i;
    UiSprite *p;
    s16 *pw;
    s16 *ph;
    AtlasEntry *e;
    s32 n;
    UiSprite *q;

    if (D_0023BFBC->sel != 0xFF) {
        p = D_006FEA80;
        i = 0;
        pw = &s.w;
        ph = &s.h;
        for (; i < 5; i++) {
            s = *p++;
            if (i == 3 || i == 4) {
                s.id += D_00720B80[D_0048BF7D[0] + 0x49];
                e = &D_006FE570[s.id];
                *pw = e->w;
                *ph = e->h;
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, 0x80FFFFFF);
            } else {
                draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
            }
        }
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FE9F0, count_cbyte_ui_descriptors(D_006FE9F0), -1);
        q = D_006FEAD0;
        n = count_cbyte_ui_descriptors(q) - 1;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(q, n, -1);
        q += n;
        s = *q;
        s.x = D_0023B208;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&s, 1, -1);
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(D_006FEDE0, 1, -1);
        for (i = 0; i < 4; i++) {
            if (D_0023BFBC->players[i] != 0xFF) {
                func_006B5B60(D_0023BFBC->players[i], i);
            }
        }
        draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate();
        enqueue_item_icon_map_packets();
        func_006B54B0(D_0048BF7D[0]);
        func_006B4C70();
        draw_and_count_down_inventory_transient();
        func_006B7020();
        if (D_00723F94[0] != 0) {
            func_006B6F00();
        }
    }
}

/* Like func_006B6B20, but it counts only the entries whose byte-bank flag is set (the feature 0x5B query always
   returns 0 here, so that branch is the one that runs): selects the n-th such entry. */
void func_006B69D0(s32 n) {
    s32 i;
    s32 *p;
    s32 k;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    ((UiTail *)D_0023BFBC)->unk307E = 0;
    ((UiTail *)D_0023BFBC)->unk307F = 0;
    ((UiTail *)D_0023BFBC)->unk3100 = NULL;
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p != NULL) {
        p++;
        if (disabled_feature_query_zero(0x5B) == 0) {
            k = 0;
            for (i = 0; i < ((UiTail *)D_0023BFBC)->unk3078; i++) {
                if (test_byte_bank_flag_unbounded(i) == 1) {
                    if (k == n) {
                        break;
                    }
                    k++;
                }
                p = (s32 *)(base + *p);
            }
        } else {
            for (i = 0; i < n; i++) {
                p = (s32 *)(base + *p);
            }
        }
        len = p[0];
        flags = p[1];
        from = p[2];
        ((UiTail *)D_0023BFBC)->unk3100 = (u8 *)(p + 3);
        func_006B6330((u8 *)D_0023BFBC + 0x3080, base, from, p[3]);
        ((UiTail *)D_0023BFBC)->unk307E = flags & 0xFFFF;
        ((UiTail *)D_0023BFBC)->unk3108 = (flags & 0xFFFF0000) >> 16;
        ((UiTail *)D_0023BFBC)->unk3104 = base + len;
    }
}

/* Selects entry n of the bank at D_0023BFB4 (each entry holds the offset of the next) and hands its
   text range to func_006B6330; returns 0 when no bank is loaded. */
s32 func_006B6B20(s32 n) {
    s32 *p;
    s32 i;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    ((UiTail *)D_0023BFBC)->unk307E = 0;
    ((UiTail *)D_0023BFBC)->unk307F = 0;
    ((UiTail *)D_0023BFBC)->unk3100 = NULL;
    p = (s32 *)D_0023BFB4;
    base = (u8 *)p;
    if (p == NULL) {
        return 0;
    }
    p++;
    for (i = 0; i < n; i++) {
        p = (s32 *)(base + *p);
    }
    len = p[0];
    flags = p[1];
    from = p[2];
    ((UiTail *)D_0023BFBC)->unk3100 = (u8 *)(p + 3);
    func_006B6330((u8 *)D_0023BFBC + 0x3080, base, from, p[3]);
    ((UiTail *)D_0023BFBC)->unk307E = flags & 0xFFFF;
    ((UiTail *)D_0023BFBC)->unk3108 = (flags & 0xFFFF0000) >> 16;
    ((UiTail *)D_0023BFBC)->unk3104 = base + len;
    return 1;
}
