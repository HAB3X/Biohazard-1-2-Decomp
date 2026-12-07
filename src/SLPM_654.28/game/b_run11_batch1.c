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
    u8 pad0[0x307E];
    s8 unk307E;
    s8 unk307F;
    u8 pad3080[0x3100 - 0x3080];
    u8 *unk3100;
    u8 *unk3104;
    s8 unk3108;
} UiTail;

void func_006B6330(void *a, u8 *src, s32 from, s32 to);
extern volatile u8 D_00389742[];
s8 Item_Combine(u8 ia, u8 ib);
void ItemSlot_PutAway(u8 slot);
void Char_TidyItems(DrawObjFull *o);
void DemoCameraRequest(s32 id, s32 bank);
void mark_selected_actor_context_notification_bit80_candidate(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void request_bank_zero_sound_event_three_candidate(void);
void request_bank_zero_sound_event_zero_candidate(void);
s32 rescache_lookup_current(s32 id);
void tail_alias_texture_palette_residency_list_admission_candidate(s32 n, s32 *handles);
void flSetRenderState(s32 cmd, u32 arg);
s32 emit_textured_sprite_from_signed_halfword_descriptor_candidate(Sprite2D *s);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two_candidate(void);
s32 resolve_and_decode_item_name_for_obtained_notification_candidate(s32 item);
s32 sprintf(u8 *buf, u8 *fmt, ...);
s32 strlen(u8 *s);
void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *f);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiSprite *s, s32 n, u32 color);

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2. */
void cycle_ui_subpage_candidate(void) {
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
        request_bank_zero_sound_event_two_candidate();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two_candidate();
        break;
    }
    v->unk33C0 = 0;
}

/* Shows the "obtained <item>" line, centred, when the item went to the local player. */
void show_local_player_obtained_item_text_candidate(s32 item, u8 slot) {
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
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(7, x, 0x17C, 0x5A, 0x14, D_00720790);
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
        request_bank_zero_sound_event_three_candidate();
        break;
    case 1:
        DemoCameraRequest(5, 0);
        mark_selected_actor_context_notification_bit80_candidate(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero_candidate();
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
        mark_selected_actor_context_notification_bit80_candidate(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero_candidate();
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
        mark_selected_actor_context_notification_bit80_candidate(o);
        if (o->unkD92 != 0) {
            serialize_actor_state_message_candidate(o, 7);
            o->unkD92 = 0;
        }
        request_bank_zero_sound_event_zero_candidate();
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
        tail_alias_texture_palette_residency_list_admission_candidate(1, &tex);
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
        emit_textured_sprite_from_signed_halfword_descriptor_candidate(&s);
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
