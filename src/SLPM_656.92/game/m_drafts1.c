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

#ifdef NON_MATCHING

/* The item message window's work block (File 2 layout), named by offset. */
typedef struct ItemMsgWork {
    u8 pad000[0x30];
    s32 selected; /* 0x30: index into the table at 0x58 */
    u8 pad034[0x58 - 0x34];
    void *table[1]; /* 0x58 */
} ItemMsgWork;

/* One piece of the message window's frame handed to func_006A9E20 (36 bytes). */
typedef struct ItemMsgPiece {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    u8 pad04[0x20 - 0x4];
    void *data; /* 0x20 */
} ItemMsgPiece;

extern ItemMsgWork *D_24B244;
extern ItemMsgPiece D_006FFAA4;
extern ItemMsgPiece D_006FFAC8;
extern s16 D_0023B208[];
extern u8 D_00723F9E;
void func_006A9E20(ItemMsgPiece *piece);
void write_item_message_background_uv_scroll_pair_candidate(ItemMsgWork *work, void *slot);

/* REWRITE | 61 words off (75 vs 66) | confidence high | next: the original keeps the work pointer in t9 across the calls
   (the callees leave it alone); the 36-byte copy is a word loop, so copy through s32 pointers.
   Draws the item message window's frame: the three side pieces, then the piece for the current style. */
void func_006AA100(void) {
    ItemMsgWork *work = D_24B244;
    ItemMsgPiece piece;
    s32 i;

    piece = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        piece.x = D_0023B208[i] + 7;
        piece.y = 0x1C;
        func_006A9E20(&piece);
    }
    piece = D_006FFAC8;
    piece.data = work->table;
    piece.x = D_0023B208[D_00723F9E] + 7;
    piece.y = 0x1C;
    func_006A9E20(&piece);
    write_item_message_background_uv_scroll_pair_candidate(work, work->table[work->selected]);
}

extern u8 D_00720BE4;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
s32 rescache_lookup_current(s32 id);
void func_006B9390(void);
void func_006B9300(void);
void func_006B72D0(void);
void func_006B89A0(void);
void func_006B92B0(void);
void func_006B7020(void);

/* REWRITE | 45 words off (78 vs 89) | confidence high | next: the original tests the four resources one after another and
   dispatches on the page byte with an if-chain; write the compares out in that order.
   Draws the current item-window page once its four resources are loaded. */
void registered_ui_render_callback_acquire_resources_and_dispatch_current_page_candidate(void) {
    if (D_00720BE4 != 5) {
        func_006B9390();
    }
    D_00723EB4 = rescache_lookup_current(0x2600);
    D_00723EB8 = rescache_lookup_current(0x2601);
    D_00723EBC = rescache_lookup_current(0x2602);
    D_00723EC0 = rescache_lookup_current(0x2603);
    if (D_00723EB4 == 0 || D_00723EB8 == 0 || D_00723EBC == 0 || D_00723EC0 == 0) {
        return;
    }
    switch (D_00720BE4) {
    case 1:
        func_006B9300();
        break;
    case 2:
        func_006B72D0();
        break;
    case 4:
        func_006B89A0();
        break;
    case 5:
        func_006B92B0();
        break;
    default:
        if (*(s8 *)0x4912C8 == 0 && *(s8 *)0x4912A0 == 2) {
            func_006B7020();
        }
        break;
    }
}

void func_006F7500(ActorM *a, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(void *a, f32 speed);
void activate_actor_animation_track_banks(void *a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

void func_00678E60(ActorM *a, s32 motion, s8 mode);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(ActorM *a, s32 flag);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(ActorM *a, s32 kind);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(ActorM *a);

/* One 0x60-byte record of the table at D_0071A05E: its first byte is the enabled flag, the byte at 0x13 a duration in seconds. */
typedef struct ActorSeqRecord {
    u8 enabled; /* 0x00 */
    u8 pad01[0x13 - 0x1];
    u8 seconds; /* 0x13 */
    u8 pad14[0x60 - 0x14];
} ActorSeqRecord;

extern ActorSeqRecord D_0071A05E[];
extern u8 D_24B1D0;

/* REWRITE | 43 words off (107 vs 116) | confidence high | next: write the record index out as the original does (index * 0x60 in two shifts) and test the step byte last.
   Four-step task of an actor of the scripted-sequence kind: wait for its record, time the pause, then hand over to the next action. */
void f2_func_00680AB0(ActorM *a) {
    ActorSeqRecord *rec;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unkBBD = 1;
    a->unkCB0 |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        ((u8 *)&a->unkBB8)[3] = 0;
        func_00678E60(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        rec = &D_0071A05E[a->unkBB0];
        if (rec->enabled != 0) {
            a->act[2]++;
            a->unkE = (rec->seconds * 0x3C) / D_24B1D0;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(a, 1);
        }
        break;
    case 2:
        a->unkE--;
        if (a->unkE <= 0) {
            a->act[2]++;
            a->visible = 1;
            construct_actor_attached_type32_effect_unless_definition_excludes_candidate(a, 3);
            a->unkE = a->unkBC9 * 10;
            func_00678E60(a, 3, 0);
            activate_actor_animation_track_banks(a);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->unkE--;
        if (a->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(a);
        }
        break;
    }
}

/* The display environment of the GS list (File 2 layout), named by offset. */
typedef struct GsPacketList {
    u8 pad00[0xA0];
    s32 unkA0; /* 0xA0 */
    u8 *unkA4; /* 0xA4 */
    u8 *unkA8; /* 0xA8 */
    u8 *unkAC[2]; /* 0xAC */
    u32 *unkB4[2]; /* 0xB4 */
    s32 unkBC; /* 0xBC */
    u32 *unkC0; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    s32 unkCC; /* 0xCC */
    s32 unkD0; /* 0xD0 */
} GsPacketList;

extern GsPacketList D_00720AA0;
extern s32 D_00720B44;
extern s32 D_007671A4;
extern s32 D_007671A8;
extern s32 D_007671AC;
extern s32 D_007671B0;
extern s32 D_007671B8;
extern s32 D_0076A6E8;
u32 *func_006B8810(GsPacketList *list, u32 *cursor);

/* REWRITE | 83 words off (124 vs 135) | confidence medium | next: the original builds the two GIF packets with doubleword stores from a register pair; try u64 locals.
   Lays out the two display packets of the GS list (one per buffer) in the given memory and returns the 64-byte aligned end; halves the palette's alpha first in video mode 2. */
u32 f2_func_006B5740(s32 unused0, u8 *buf, s32 unused2, s32 base) {
    GsPacketList *list = &D_00720AA0;
    u8 *cursor = buf;
    u8 *alpha;
    s32 stride;
    s32 i;

    D_007671A4 = 0x80;
    D_007671AC = 0x4000;
    D_007671A8 = 7;
    D_007671B0 = 7;
    D_00720B44 = D_0076A6E8;
    D_007671B8 = (D_0076A6E8 + D_007671AC * D_007671A8 + 0x3F) & ~0x3F;
    if (*(u8 *)0x49134C == 2) {
        alpha = list->unkA8 + 3;
        for (i = 0; i < (list->unkA0 << 8); i++) {
            if (*alpha != 0) {
                if (*alpha == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha >>= 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
            alpha += 4;
        }
    }
    list->unkC4 = base;
    list->unkC8 = base + 0x40;
    stride = (list->unkA0 * 0x90 + 0x1BF) & ~0x3F;
    for (i = 0; i < 2; i++) {
        u64 *packet = (u64 *)cursor;

        list->unkAC[i] = cursor;
        cursor += stride;
        ((u32 *)packet)[0] = 0x10000004;
        ((u32 *)packet)[1] = 0;
        ((u32 *)packet)[2] = 0;
        ((u32 *)packet)[3] = 0x51000004;
        packet[2] = 3 | ((u64)0x10000000 << 32);
        packet[3] = 0xE;
        packet[4] = 0x3000F;
        packet[5] = 0x47;
        packet[6] = 0x44;
        packet[7] = 0x42;
        packet[8] = 5;
        packet[9] = 8;
        list->unkB4[i] = func_006B8810(list, (u32 *)((u8 *)packet + 0x50));
    }
    list->unkD0 = 0;
    list->unkBC = 0;
    list->unkC0 = list->unkB4[0];
    list->unkCC = cursor - list->unkA4;
    return ((u32)cursor + 0x3F) & ~0x3F;
}

/* A 12-byte draw record for the sprite and rectangle drawer; the popup sets only its position. */
typedef struct UiRect {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
    f32 unk8; /* 0x08 */
} UiRect;

typedef struct UiPoint {
    s16 x;
    s16 y;
} UiPoint;

extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_007671F2;
extern u8 *D_0073F330[];
extern UiPoint D_0073FB60[];
extern UiRect D_0073FB80;
extern UiRect D_0073FB8C;

/* The item screen's work block (File 2 layout), named by offset. */
typedef struct ItemMenuState {
    u8 pad000[0x20];
    u8 slotArea[0x3038 - 0x20]; /* 0x20: PanelSlot records */
    u8 unk3038; /* 0x3038 */
    u8 pad3039[0x3074 - 0x3039];
    u8 unk3074; /* 0x3074 */
    u8 unk3075; /* 0x3075 */
    u8 unk3076; /* 0x3076: cursor row */
    u8 unk3077; /* 0x3077 */
    u8 pad3078[0x307A - 0x3078];
    s16 unk307A; /* 0x307A: entry count */
    s16 unk307C; /* 0x307C: first visible entry */
    u8 unk307E; /* 0x307E: choice count */
    u8 unk307F; /* 0x307F: choice */
    u8 pad3080[0x3109 - 0x3080];
    u8 unk3109[4]; /* 0x3109 */
} ItemMenuState;

/* The item screen's input block: its step and the pad words (File 2 layout). */
typedef struct ItemMenuInput {
    u8 step; /* 0x0000 */
    u8 pad0001[0x32C0 - 0x1];
    u16 pressed; /* 0x32C0 */
    u8 pad32C2[0x32C4 - 0x32C2];
    u16 repeated; /* 0x32C4 */
    u8 pad32C6[0x33C0 - 0x32C6];
    s8 unk33C0; /* 0x33C0 */
} ItemMenuInput;

extern ItemMenuState *D_24B22C;
extern ItemMenuInput D_00720BE0;
extern s8 D_00720BA4;
void set_active_font_line_and_glyph_advance_size_candidate(s32 a);
void set_active_font_packed_rgba_candidate(u32 color);
void set_active_font_cursor_xy_candidate(s32 x, s32 y);
void draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(UiRect *rect, s32 n, u32 color);
char *func_001C1740(s32 n);
s32 measure_text_width(char *s);
void func_001B43C0(char *s);

/* REWRITE | 94 words off (115 vs 137) | confidence high | next: the original copies the second record as three halfword pairs and keeps the entry
   position in saved registers across both draws.
   Draws the inventory action popup: a box for each action in the 0xFF-terminated list, a highlight on the chosen one and
   the action's name centred in the box. */
void draw_inventory_action_popup_from_ff_terminated_numeric_action_list_candidate(void) {
    u8 *action;
    UiRect box;
    UiRect highlight;
    s32 i;

    if (D_00720BA0 == 0) {
        return;
    }
    action = D_0073F330[D_00720BA1];
    if (action == NULL || D_24B22C->unk3038 >= 5) {
        return;
    }
    set_active_font_line_and_glyph_advance_size_candidate(0x10);
    set_active_font_packed_rgba_candidate(0x80808080);
    box = D_0073FB80;
    highlight = D_0073FB8C;
    for (i = 0; *action != 0xFF; i++, action++) {
        s32 x = D_0073FB60[i].x;
        s32 y = D_0073FB60[i].y;
        char *name;
        s32 offset;

        box.x = x;
        box.y = y;
        draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&box, 1, -1);
        if (D_007671F2 == i) {
            highlight.x = x;
            highlight.y = y;
            draw_counted_ui_atlas_sprites_or_solid_rectangles_candidate(&highlight, 1, -1);
        }
        set_active_font_cursor_xy_candidate(x + 0x12, y + 4);
        if (D_00720BA1 == 9 && *action == 4) {
            name = func_001C1740(0xB);
        } else {
            name = func_001C1740(*action - 1);
        }
        offset = (0x70 - measure_text_width(name) * 8) / 2;
        set_active_font_cursor_xy_candidate(x + offset, y + 4);
        func_001B43C0(name);
    }
}

void request_bank_zero_sound_event_two_candidate(void);
void request_bank_zero_sound_event_one_candidate(void);
void request_bank_zero_sound_event_zero_candidate(void);
void func_006AE930(void);
s32 func_006AEF40(void);
s32 func_006B6C00(void);
void func_006C6520(s32 n);
void DemoCameraRequest(s32 a, s32 b);

/* REWRITE | 87 words off (199 vs 204) | confidence high | next: the original reloads the work-block pointer from the gp slot before every access
   (do not cache it in a local), and tests the held-pad bits in the order 1, 2 with fall-through between them.
   Pad handling of the item screen: step 0 sets the lists up, step 1 waits for the entries, step 2 moves the row cursor and
   picks, step 3 moves the choice cursor or goes back; in steps 1 and 2 the pad bits 0x400 and 0x800 request the previous or next screen. */
void func_006C2D90(void) {
    ItemMenuInput *in = &D_00720BE0;
    u8 step;

    if (func_006AEF40() == 1) {
        return;
    }
    step = in->step;
    if (step == 1 || step == 2) {
        if (in->pressed & 0x400) {
            in->unk33C0 = 1;
            return;
        }
        if (in->pressed & 0x800) {
            in->unk33C0 = 2;
            return;
        }
    }
    switch (step) {
    case 0:
        D_00720BA4 = 1;
        D_24B22C->unk3074 = 0;
        D_24B22C->unk3075 = 0;
        D_24B22C->unk3076 = 0;
        D_24B22C->unk3077 = 0xFF;
        D_24B22C->unk307A = func_006B6C00() & 0xFF;
        D_24B22C->unk307C = 0;
        in->step++;
        break;
    case 1:
        if (D_24B22C->unk307A != 0) {
            in->step++;
            return;
        }
        if (in->pressed & 0x8010) {
            func_006AE930();
        }
        break;
    case 2:
        if (in->repeated & 1) {
            if (D_24B22C->unk3076 != 0) {
                D_24B22C->unk3076--;
                request_bank_zero_sound_event_two_candidate();
                return;
            }
            if (D_24B22C->unk307C != 0) {
                D_24B22C->unk307C--;
                request_bank_zero_sound_event_two_candidate();
                return;
            }
        }
        if (in->repeated & 2) {
            if (D_24B22C->unk3076 != 5) {
                if (D_24B22C->unk3076 != D_24B22C->unk307A - 1) {
                    D_24B22C->unk3076++;
                    request_bank_zero_sound_event_two_candidate();
                    return;
                }
            } else if (D_24B22C->unk307C + 5 != D_24B22C->unk307A - 1) {
                D_24B22C->unk307C++;
                request_bank_zero_sound_event_two_candidate();
                return;
            }
        }
        if (in->pressed & 0x8010) {
            func_006AE930();
            return;
        }
        if (in->pressed & 0x20) {
            D_24B22C->unk307F = 0;
            in->step++;
            func_006C6520(D_24B22C->unk3076 + D_24B22C->unk307C);
            request_bank_zero_sound_event_zero_candidate();
        }
        break;
    case 3:
        if (in->pressed & 0x8000) {
            func_006AE930();
            return;
        }
        if (in->pressed & 0x10) {
            in->step--;
            request_bank_zero_sound_event_one_candidate();
            return;
        }
        if (in->repeated & 8) {
            if (D_24B22C->unk307F != D_24B22C->unk307E - 1) {
                D_24B22C->unk307F++;
                DemoCameraRequest(0xA, 0);
                return;
            }
        }
        if (in->repeated & 4) {
            if (D_24B22C->unk307F != 0) {
                D_24B22C->unk307F--;
                DemoCameraRequest(0xA, 0);
            }
        }
        break;
    }
}

/* One 0x98-byte record of the panel slots at 0x20 of the work block; bit 7 of its first byte marks a full-width entry. */
typedef struct PanelSlot {
    u8 flags; /* 0x00 */
    u8 pad01[0x98 - 0x1];
} PanelSlot;

/* A slot of the actor table (0x1100 bytes each). */
typedef struct ActorSlot {
    u8 pad000[0x1E2];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1100 - 0x1E4];
} ActorSlot;

/* Where the two player panels of the lobby overlay sit (File 2 layout), named by offset. */
typedef struct PanelPlacement {
    u8 pad00[0xC];
    s8 unkC; /* 0x0C */
    s8 unkD; /* 0x0D */
    s16 unkE; /* 0x0E */
    s16 unk10; /* 0x10 */
    s8 unk12; /* 0x12 */
    s8 unk13; /* 0x13 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    u8 pad18[0x23 - 0x18];
    s8 unk23; /* 0x23 */
} PanelPlacement;

extern PanelPlacement D_00720B80;
extern s16 D_00740A90[];
extern s16 D_00740A92[];
extern ActorSlot D_00476DD0[];
extern u32 D_24AFCC;
s32 test_any_room_owner_by_session_mode_candidate(s32 player);

/* REWRITE | 226 words off (259 vs 266) | confidence high | next: the original keeps the slot flag pointer and both coordinates across the three
   layout loops (one loop copy per mode), and each coordinate step is a separate s16 truncation.
   Works out where a panel of the given player goes (the cell for its place among the other players, then a column of
   entries laid two to a row, a full-width entry taking a whole row) and stores it, with the entry count, in the
   placement record chosen by which; also returns the count through out. */
void func_006BE460(s8 count, s8 *out, s32 who, s32 mode, s32 which) {
    PanelSlot *slots = (PanelSlot *)D_24B22C->slotArea;
    PanelSlot *slot;
    s16 rank = 0;
    s16 x;
    s16 y;
    s16 startX;
    s32 column;
    s32 i;
    u32 player;

    if (who != *(u8 *)0x4912BD) {
        for (player = 0; player < D_24AFCC; player++) {
            if (player == *(u8 *)0x4912BD) {
                continue;
            }
            if (test_any_room_owner_by_session_mode_candidate(player) == 1 && *(u16 *)0x3137BC == D_00476DD0[player].unk1E2) {
                rank++;
            }
            if (player == who) {
                break;
            }
        }
    }
    if (mode == 0) {
        s32 col = 0;

        slot = &slots[who * 12];
        startX = D_00740A90[rank * 2] - 2;
        y = D_00740A92[rank * 2] + 0x30;
        x = startX;
        if ((count & 0xFF) >= 4) {
            x = (s16)(D_00740A90[0] - 2) + 0x34;
            y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
        } else {
            for (i = 0; i < (count & 0xFF); i++) {
                column = col & 1;
                if (slot->flags & 0x80) {
                    x = startX;
                    y += 0x34;
                    col += 2;
                } else {
                    if (column == 0) {
                        x += 0x34;
                    } else {
                        x = startX;
                        y += 0x34;
                    }
                    col += 1;
                }
                slot++;
            }
        }
    } else if (mode == 1) {
        slot = &slots[49];
        x = (s16)(D_00740A90[0] - 2) + 0x34;
        y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
    } else {
        s32 col = 0;

        slot = &slots[50];
        startX = D_00740A90[0] - 2;
        x = startX;
        y = D_00740A92[0] + 0x30;
        for (i = 0; i < (count & 0xFF); i++) {
            column = col & 1;
            if (slot->flags & 0x80) {
                x = startX;
                y += 0x34;
                col += 2;
            } else {
                if (column == 0) {
                    x += 0x34;
                } else {
                    x = startX;
                    y += 0x34;
                }
                col += 1;
            }
            slot++;
        }
    }
    if (which == 0) {
        D_00720B80.unkC = count;
        D_00720B80.unkD = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unkE = x;
        D_00720B80.unk10 = y;
    } else {
        D_00720B80.unk12 = count;
        D_00720B80.unk13 = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unk14 = x;
        D_00720B80.unk16 = y;
        D_00720B80.unk23 = 1;
    }
    *out = count;
}

void deactivate_all_queued_messages_matching_text_candidate(char *text);
char *get_resident_interaction_prompt_string_unchecked_candidate(s32 id);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_005436F0(void *task);

/* A task that shows a text bank after a delay (File 2 layout), named by offset. */
typedef struct TextShowTask {
    u8 pad00[5];
    u8 unk5; /* 0x05 */
    u8 pad06[8 - 6];
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 timer; /* 0x0C: frames the text stays up */
    s16 unkE; /* 0x0E: bank kind */
    s16 delay; /* 0x10: frames before it shows */
    s16 unk12; /* 0x12: bank entry */
    u8 pad14[0x70 - 0x14];
    f32 unk70; /* 0x70 */
    f32 unk74; /* 0x74 */
} TextShowTask;

/* REWRITE | 25 words off (47 vs 50) | confidence high | next: the original loads the bank pointer in the switch arms and falls into a shared
   loop, and keeps the entry header pointer in a0; move the loop under one label by using a pointer local per arm.
   Deactivates every queued message of one text bank entry (kind 0 or 1) or the single prompt string named by the entry (kind 2). */
void clean_text_bank_entries_or_single_resolved_text_key_candidate(s32 kind, s32 entry) {
    u8 *bank;
    s32 *header;
    s32 *keys;
    s32 count;
    s32 i;

    if (kind == 2) {
        deactivate_all_queued_messages_matching_text_candidate(get_resident_interaction_prompt_string_unchecked_candidate(entry));
        return;
    }
    if (kind == 0) {
        bank = *(u8 **)0x31382C;
    } else if (kind == 1) {
        bank = *(u8 **)0x313828;
    } else {
        return;
    }
    header = (s32 *)(bank + 4 + entry * 8);
    count = header[1];
    keys = (s32 *)(bank + header[0]);
    for (i = 0; i < count; i++) {
        deactivate_all_queued_messages_matching_text_candidate((char *)bank + keys[i]);
    }
}

/* REG-ONLY | 7 words off (66 vs 67) | confidence high | next: the original converts the two floats with raw cvt.w.s words (a hand-coded asm form); the C cast gives the same value.
   Task of a delayed text display: waits the delay, applies the bank's layout, keeps the text up for its timer, and ends the
   task early when the global flag byte clears or the other flag byte is set. */
void tick_delayed_spk_text_display_then_cancel_or_delete_task_candidate(TextShowTask *t) {
    if (*(u8 *)0x4912DA == 0 || *(u8 *)0x4912BE != 0) {
        clean_text_bank_entries_or_single_resolved_text_key_candidate(t->unkE, t->unk12);
        *(u8 *)0x4912DA = 0;
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(t->unkE, t->unk12, (s32)t->unk70, (s32)t->unk74, t->timer, t->unk5);
        t->step++;
    case 1:
        t->timer--;
        if (t->timer <= 0) {
            t->step++;
            *(u8 *)0x4912DA = 0;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}

void create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(s32 a, s32 b, s32 c, s32 d, s32 e, char *text);

/* A request to draw the texts of one bank entry: which bank, the entry and the message parameters. */
typedef struct TextBankDraw {
    s32 kind; /* 0x00 */
    s32 entry; /* 0x04 */
    s32 unk8; /* 0x08 */
    s32 unkC; /* 0x0C: first line's value */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
    s32 spacing; /* 0x18: added to unkC for each further line */
} TextBankDraw;

/* REWRITE | 25 words off (69 vs 71) | confidence high | next: share the bank-and-loop tail between the two bank kinds as the original does (one label).
   Creates one text message for every line of a bank entry (kind 0 or 1), each one further down by the request's spacing, or one
   message for the single prompt string (kind 2). The kind 0 and 1 path returns the address of the entry's key list, which the callers ignore. */
s32 draw_resolved_text_bank_entries_with_per_entry_vertical_spacing_candidate(TextBankDraw *req, s32 owner) {
    u8 *bank;
    s32 *header;
    s32 *keys;
    s32 count;
    s32 i;

    if (req->kind == 2) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(
            owner, req->unk8, req->unkC, req->unk10, req->unk14,
            get_resident_interaction_prompt_string_unchecked_candidate(req->entry));
        return 0;
    }
    if (req->kind == 0) {
        bank = *(u8 **)0x31382C;
    } else if (req->kind == 1) {
        bank = *(u8 **)0x313828;
    } else {
        return 0;
    }
    header = (s32 *)(bank + 4 + req->entry * 8);
    count = header[1];
    keys = (s32 *)(bank + header[0]);
    for (i = 0; i < count; i++) {
        create_text_message_unless_gameplay_modal_ui_suppresses_low_priority_class_candidate(
            owner, req->unk8, req->unkC + i * req->spacing, req->unk10, req->unk14, (char *)bank + keys[i]);
    }
    return (s32)keys;
}

/* An auxiliary actor (File 2 layout), named by offset. */
typedef struct AuxActor {
    s8 active; /* 0x000 */
    u8 pad001[0x2 - 0x1];
    s8 type; /* 0x002 */
    u8 kind; /* 0x003 */
    u8 unk4; /* 0x004 */
    u8 pad005[0x14 - 0x5];
    void *unk14; /* 0x014 */
    void *unk18; /* 0x018 */
    u8 pad01C[0x34 - 0x1C];
    u8 *model; /* 0x034 */
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x90 - 0x44];
    s16 rot[3]; /* 0x090 */
    u8 pad096[0xB4 - 0x96];
    f32 scale[3]; /* 0x0B4 */
    u8 pad0C0[0xD8 - 0xC0];
    f32 unkD8[6]; /* 0x0D8 */
    f32 unkF0; /* 0x0F0 */
    u8 flags[0x1A8 - 0xF4]; /* 0x0F4 */
    s32 unk1A8; /* 0x1A8 */
    f32 unk1AC[4]; /* 0x1AC */
    f32 unk1BC[4]; /* 0x1BC */
    u8 pad1CC[0x1D8 - 0x1CC];
    s32 unk1D8; /* 0x1D8 */
    void *unk1DC; /* 0x1DC */
    u8 pad1E0[0x1E2 - 0x1E0];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x514 - 0x1E4];
    void *unk514; /* 0x514 */
    void *unk518; /* 0x518 */
    void *unk51C; /* 0x51C */
    u8 pad520[0x522 - 0x520];
    s8 unk522; /* 0x522 */
    u8 pad523[0x540 - 0x523];
    u16 unk540; /* 0x540 */
    s16 unk542; /* 0x542 */
    u8 pad544[0x549 - 0x544];
    u8 unk549; /* 0x549 */
    u8 pad54A[0xAA8 - 0x54A];
    f32 unkAA8; /* 0xAA8 */
    u8 padAAC[0xAB0 - 0xAAC];
    s32 unkAB0; /* 0xAB0 */
    u8 padAB4[0xAEC - 0xAB4];
    u8 unkAEC[4]; /* 0xAEC */
    u8 padAF0[0xBB0 - 0xAF0];
    u8 unkBB0; /* 0xBB0 */
    u8 unkBB1; /* 0xBB1 */
    u8 padBB2[0xBBC - 0xBB2];
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xBC8 - 0xBC0];
    s16 unkBC8; /* 0xBC8 */
    u8 padBCA[0xCC8 - 0xBCA];
    void *unkCC8; /* 0xCC8 */
    u8 padCCC[0xFD0 - 0xCCC];
    u8 unkFD0; /* 0xFD0 */
    u8 padFD1[0xFF5 - 0xFD1];
    s8 unkFF5; /* 0xFF5 */
} AuxActor;

/* One 0x14-byte record of the auxiliary actor table at D_006E2490. */
typedef struct AuxRecord {
    u8 pad00[2];
    u8 variant; /* 0x02: 0 or 1 */
    u8 pad03;
    u8 unk4; /* 0x04 */
    u8 pad05;
    u16 unk6; /* 0x06 */
    f32 unk8; /* 0x08: scale */
    f32 unkC; /* 0x0C */
    u8 pad10[0x14 - 0x10];
} AuxRecord;

extern AuxRecord D_006E2490[];
extern s32 D_00724130[];
extern s32 D_00729430;
extern f32 **D_00729450;
extern u8 D_003F3090[];
extern u8 D_0048D990[];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004A8180[];
AuxActor *Npc_Alloc(s32 back);
u8 claim_first_of_four_auxiliary_actor_attachment_slots(void);
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b);
void reset_player_frame_and_step(AuxActor *a);
void func_00341EB0(AuxActor *a);

/* REWRITE | 60 words off (176 vs 176) | confidence high | next: the original re-reads the table record for every field and keeps two copies of the four-float block (reads it back from the actor).
   Builds an auxiliary actor of a table record (kind 5 or 3 by its variant byte), with its model, resources, flags,
   zeroed pose and the shared tables; returns NULL when no actor is free. */
AuxActor *construct_auxiliary_actor_with_alternate_behavior_and_optional_child_slot(u16 id, u8 attachFlag) {
    AuxActor *a = Npc_Alloc(1);
    AuxRecord *rec;
    f32 *block;
    s32 i;

    if (a == NULL) {
        return NULL;
    }
    rec = &D_006E2490[id];
    a->active = 1;
    a->unkBB0 = rec->variant ? 5 : 3;
    a->unkBC8 = id;
    a->unk4 = rec->variant ? 5 : 3;
    a->type = 1;
    a->unk14 = reset_player_frame_and_step;
    a->unk18 = func_00341EB0;
    a->model = D_003F3090 + a->kind * 0x1468;
    a->unk549 = attachFlag;
    if (attachFlag == 1) {
        a->unkFD0 = claim_first_of_four_auxiliary_actor_attachment_slots();
    } else {
        a->unkFD0 = 0xFF;
    }
    compact_resource_heap_around_two_parameterized_load_calls_candidate(a->kind, a->unkBC8, a->unk549, a->unkFD0);
    a->unkBB1 = rec->variant;
    a->unk540 = rec->unk6;
    a->unk542 = a->unk540;
    a->unkAA8 = rec->unkC;
    for (i = 0; i < *(u16 *)(a->model + 0x812); i++) {
        a->flags[i] = 1;
    }
    if (a->unk549 != 1) {
        a->flags[1] = 0;
    }
    a->pos[0] = 0.0f;
    a->pos[1] = 0.0f;
    a->pos[2] = 0.0f;
    a->rot[0] = 0;
    a->rot[1] = 0;
    a->rot[2] = 0;
    a->scale[0] = rec->unk8;
    a->scale[1] = rec->unk8;
    a->scale[2] = rec->unk8;
    for (i = 0; i < 6; i++) {
        a->unkD8[i] = 0.0f;
    }
    a->unkF0 = 1.0f;
    a->unk1A8 = D_00729430;
    block = *D_00729450;
    a->unk1AC[0] = block[0];
    a->unk1AC[1] = block[1];
    a->unk1AC[2] = block[2];
    a->unk1AC[3] = block[3];
    a->unk1BC[0] = a->unk1AC[0];
    a->unk1BC[1] = a->unk1AC[1];
    a->unk1BC[2] = a->unk1AC[2];
    a->unk1BC[3] = a->unk1AC[3];
    a->unkCC8 = *D_00729450;
    a->unkAB0 = *(s32 *)0x249E38;
    a->unk1D8 = D_00724130[rec->unk4];
    a->unk1DC = a->unkAEC;
    a->unkBBC |= 2;
    a->unk514 = D_0048D990;
    a->unk518 = a->unkBB1 ? D_004B7BA0 : D_004B9AF0;
    a->unk522 = 1;
    a->unk51C = D_004A8180 + a->unk4 * 0x1F48;
    a->unk1E2 = *(u16 *)0x3137BC;
    a->unkFF5 = 1;
    return a;
}

u8 *address_file_icon_pixels_by_texture_stride(GsPacketList *list, s32 y);
u32 *build_file_icon_packet(GsPacketList *list, u32 *cursor, u32 src, s32 clutIndex);

/* REWRITE | 26 words off (33 vs 28) | confidence high | next: the original keeps the clut index in a3 across the first call and reads the list pointer into a saved register.
   Appends the upload and sprite packets of a file icon to the GS list when icons are on and the file mode byte is 1. */
void append_file_icon_upload_and_sprite_candidate(s32 clutIndex) {
    GsPacketList *list = &D_00720AA0;
    u32 *cursor;
    u8 *pixels;

    if (D_00720B44 != 0 && *(u8 *)0x3137F5 == 1) {
        cursor = list->unkC0;
        pixels = address_file_icon_pixels_by_texture_stride(list, clutIndex);
        list->unkC0 = build_file_icon_packet(list, cursor, (u32)pixels, clutIndex);
        list->unkD0 = 1;
    }
}

void func_00340560(f32 *out, const f32 *a, const f32 *b);
f32 flvecCalcLength(const f32 *v);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5, f32 *kind);

/* REWRITE | 24 words off (44 vs 42) | confidence high | next: the original returns through a single exit with the result in v0 set at the top; try the flag-first form.
   For an actor in saved-transform state 1 with one of four sub-actions (8, 9, 12, 13): stores the vector from its position to the
   saved point and the yaw difference to the saved yaw, and tells whether the saved point is within 500 units. */
s32 prepare_variant_e_delta(ActorM *a) {
    if (a->unkCDA[0] != 1) {
        return 0;
    }
    if (a->unkCDA[1] != 0xD && a->unkCDA[1] != 0xC && a->unkCDA[1] != 9 && a->unkCDA[1] != 8) {
        return 0;
    }
    func_00340560(a->unkCC8, a->unkCBC, a->pos);
    a->unkCD8 = a->unkCD6 - a->rot[1];
    if (flvecCalcLength(a->unkCC8) < 500.0f) {
        return 1;
    }
    return 0;
}

/* REG-ONLY | 11 words off (79 vs 80) | confidence high | next: the original reads each pair of operands in the order velocity first, position second.
   Advances an actor that flies on its own: turns by its rotation speeds, moves by its velocity (which grows by its acceleration),
   fades its value at 0x214 once the timer runs out, and ends the action when the value reaches zero or its path hits the floor grid. */
void integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate(ActorM *a) {
    f32 hit[4];
    f32 normal[4];
    f32 kind[2];

    a->rot[0] += a->rotVel[0];
    a->rot[1] += a->rotVel[1];
    a->rot[2] += a->rotVel[2];
    a->prevPos[0] = a->pos[0];
    a->prevPos[1] = a->pos[1];
    a->prevPos[2] = a->pos[2];
    a->pos[0] += a->vel[0];
    a->pos[1] += a->vel[1];
    a->pos[2] += a->vel[2];
    a->vel[0] += a->accel[0];
    a->vel[1] += a->accel[1];
    a->vel[2] += a->accel[2];
    a->unkC--;
    if (a->unkC < 0) {
        a->unk214 -= a->unkF0;
        if (a->unk214 < 0.0f) {
            a->unk214 = 0.0f;
            a->act[0] = 2;
            a->visible = 0;
        }
    }
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(a->prevPos, a->pos, hit, normal, 0, 0, kind) != 0) {
        a->act[0] = 2;
        a->visible = 0;
    }
}

s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 func_00346C50(const f32 *a, const f32 *b);
f32 flvecCalcDistance(const f32 *a, const f32 *b);
extern f32 D_0071D960[12];
extern f32 D_0071D990[12];

/* REWRITE | 112 words off (147 vs 157) | confidence high | next: the original zeroes a 12-byte local first (unused afterwards) and copies the two probe tables with 16-byte moves.
   Casts four probe segments (offsets from two tables) from the actor's position and picks the nearest hit that is a wall (kind bits 1 and 0x100000);
   gives back the hit's normal and point through the two outputs when given, and returns the yaw from the actor to the hit relative to its facing (0 when none). */
s32 probe_four_cardinal_surfaces_and_return_selected_yaw_difference_candidate(ActorM *a, f32 *outNormal, f32 *outPoint) {
    f32 starts[4][3];
    f32 ends[4][3];
    f32 hits[4][3];
    f32 normal[3];
    f32 bestNormal[3];
    f32 best = 10000.0f;
    s32 kind;
    s8 i;
    s8 bestIndex = -1;

    for (i = 0; i < 12; i++) {
        ((f32 *)starts)[i] = D_0071D960[i];
        ((f32 *)ends)[i] = D_0071D990[i];
    }
    for (i = 0; i < 4; i++) {
        f32 distance;

        func_003404F0(starts[i], starts[i], a->pos);
        func_003404F0(ends[i], ends[i], a->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(ends[i], starts[i], hits[i], normal, -1, 0, &kind) == 0) {
            continue;
        }
        if ((kind & 1) && (kind & 0x100000)) {
            distance = flvecCalcDistance(a->pos, hits[i]);
            if (distance < best) {
                best = distance;
                bestIndex = i;
                bestNormal[0] = normal[0];
                bestNormal[1] = normal[1];
                bestNormal[2] = normal[2];
            }
        }
    }
    if (bestIndex < 0) {
        return 0;
    }
    {
        s16 yaw = func_00346C50(a->pos, hits[bestIndex]) - a->rot[1];

        if (outNormal != NULL) {
            outNormal[0] = bestNormal[0];
            outNormal[1] = bestNormal[1];
            outNormal[2] = bestNormal[2];
        }
        if (outPoint != NULL) {
            outPoint[0] = hits[bestIndex][0];
            outPoint[1] = hits[bestIndex][1];
            outPoint[2] = hits[bestIndex][2];
        }
        return yaw;
    }
}

/* A key of a scripted curve: the value at a frame. A key whose frame is -1 ends the list. */
typedef struct CurveKey {
    f32 value; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveKey;

/* A sound cue of a scripted curve: the sound to play once the task's frame passes the cue's frame. A cue whose frame is -1 ends the list. */
typedef struct CurveCue {
    s32 id; /* 0x00 */
    s32 frame; /* 0x04 */
} CurveCue;

/* A task that moves a model along scripted curves (File 2 layout), named by offset. */
typedef struct CurveTask {
    u8 pad00[4];
    u8 track; /* 0x04 */
    u8 pad05;
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 keyIndex; /* 0x0E */
    s16 cueIndex; /* 0x10 */
    u8 pad12[0x28 - 0x12];
    ActorM *owner; /* 0x28 */
    u8 pad2C[0x30 - 0x2C];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} CurveTask;

extern u8 D_00470090[];
extern u8 D_00472F10[];
extern CurveKey *D_249F50[];
extern CurveCue **D_249F60[];
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 slot);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);

/* REWRITE | 150 words off (200 vs 210) | confidence high | next: the original copies the matrix with 8-byte moves from a pointer pair it advances; keep the key and cue pointers in saved registers.
   Task that moves an actor's model along a scripted curve along its local z axis (one or two passes per frame by option),
   plays the curve's sound cues, and on the last key hands the slot's matrix back and ends. */
void tick_actor_variant_local_z_curve_matrix_task_and_cleanup_candidate_00692020(CurveTask *t) {
    ActorM *owner = t->owner;
    f32 *source = (f32 *)(D_00470090 + (t->slot << 6) + 0x5540);
    CurveCue **cues;
    s32 passes;
    s32 pass;
    s32 i;

    switch (t->step) {
    case 0:
        t->frame = 0;
        t->keyIndex = 0;
        t->cueIndex = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->mat[i] = source[i];
        }
    case 1:
        cues = D_249F60[D_00472F10[t->slot]];
        passes = (*(u8 *)0x3137AC == 0) ? 1 : 2;
        for (pass = 0; pass < passes; pass++) {
            CurveKey *key = D_249F50[owner->unkBB1 + t->track * 2] + t->keyIndex;
            CurveCue *cue;
            f32 local[3];
            f32 moved[3];

            for (i = 0; i < 16; i++) {
                t->mat[i] = source[i];
            }
            local[0] = 0.0f;
            local[1] = 0.0f;
            local[2] = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value;
            flvecApplyMat33(moved, local, t->mat);
            t->mat[12] += moved[0];
            t->mat[14] += moved[2];
            if (cues[owner->unkBB1 + t->track * 2] != NULL && t->cueIndex != -1) {
                cue = cues[owner->unkBB1 + t->track * 2] + t->cueIndex;
                if (cue->frame < t->frame) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->mat[12], cue->id);
                    if (cue[1].frame == -1) {
                        t->cueIndex = -1;
                    } else {
                        t->cueIndex++;
                    }
                }
            }
            t->frame++;
            if (key[1].frame < t->frame) {
                t->keyIndex++;
                if (key[2].frame == -1) {
                    t->step++;
                    return;
                }
            }
        }
        break;
    case 2:
        if (t->track == 0) {
            f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);

            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}

/* The task's list of ten channel entries: the offset of the channel's keys (0 when the channel is unused). */
typedef struct CurveChannel {
    s32 keyOffset; /* 0x00 */
    s32 unk4; /* 0x04 */
} CurveChannel;

/* A task that drives a model's matrix from ten scripted curves (File 2 layout), named by offset. */
typedef struct ChannelTask {
    u8 pad00[6];
    u8 slot; /* 0x06: model slot */
    u8 pad07;
    u8 step; /* 0x08 */
    u8 pad09[0xC - 0x9];
    s16 frame; /* 0x0C */
    s16 unkE; /* 0x0E */
    s16 delay; /* 0x10 */
    u8 pad12[0x24 - 0x12];
    CurveChannel *channels; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    f32 mat[16]; /* 0x30: the model slot's matrix */
} ChannelTask;

void build_matrix_basis_yxz_rotation_candidate(f32 rx, f32 ry, f32 rz, f32 *m);
void flmatInit(f32 *m);
void flmatMul33(f32 *out, const f32 *a, const f32 *b);

/* REWRITE | 158 words off (178 vs 212) | confidence high | next: the original clears the ten values with a byte loop and keeps the channel pointer and count in saved registers.
   Task that drives a model's matrix from ten scripted curves (three rotations, a position offset and a sound id on the last
   channel), and ends once every curve has reached its last key. */
void tick_ten_channel_scene_curve_matrix_task_and_release_bound_slot_candidate(ChannelTask *t) {
    f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);
    f32 value[10];
    f32 rot[16];
    s32 finished;
    s32 ch;
    s32 i;

    switch (t->step) {
    case 0:
        t->delay--;
        if (t->delay >= 0) {
            return;
        }
        t->frame = 0;
        t->unkE = 0;
        t->delay = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->mat[i] = saved[i];
        }
    case 1:
        finished = 0;
        for (i = 0; i < 10; i++) {
            value[i] = 0.0f;
        }
        for (ch = 0; ch < 10; ch++) {
            CurveKey *key;

            if (t->channels[ch].keyOffset == 0) {
                finished++;
                continue;
            }
            key = (CurveKey *)(t->channels[ch].keyOffset + *(s32 *)0x313814 + 0x8000);
            while (key[1].frame != -1 && t->frame >= key[1].frame) {
                key++;
            }
            if (key[1].frame == -1) {
                finished++;
                value[ch] = key[0].value;
            } else {
                value[ch] = (key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value;
            }
            if (ch == 9 && t->frame == key[0].frame) {
                request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->mat[12], (s32)value[9]);
            }
        }
        t->frame++;
        flmatInit(rot);
        build_matrix_basis_yxz_rotation_candidate(value[0], value[1], value[2], rot);
        flmatInit(t->mat);
        flmatMul33(t->mat, rot, saved);
        t->mat[12] = saved[12] + value[3];
        t->mat[13] = saved[13] + value[4];
        t->mat[14] = saved[14] + value[5];
        t->mat[15] = saved[15];
        if (finished == 10) {
            t->step = 2;
        }
        break;
    case 2:
        if (t->channels[0].unk4 != 0) {
            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        func_005436F0(t);
        break;
    }
}

extern CurveKey *D_006EED60[];
extern CurveCue **D_006EEE98[];
extern s32 D_00472D10[];
u32 flConvertRtoS(f32 rad);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);

/* REWRITE | 134 words off (245 vs 257) | confidence high | next: the original reads the owner pointer and the pass count once before the loop and keeps the matrix pointers in saved registers.
   Task that turns a model slot's matrix about the vertical axis along a scripted curve (one or two passes per frame by option),
   plays the curve's sound cues, and ends when the curve reaches its last key, or at once when the owner's flag word has bit 0x04000000. */
void tick_actor_variant_yaw_curve_matrix_task_with_owner_and_binding_cleanup_candidate(CurveTask *t) {
    ActorM *owner = t->owner;
    f32 *source = (f32 *)(D_00470090 + (t->slot << 6) + 0x5540);
    CurveCue **cues;
    s32 passes;
    s32 pass;
    s32 i;

    if (t->track == 1 && (owner->unkBB8 & 0x04000000)) {
        t->step = 2;
    }
    switch (t->step) {
    case 0:
        t->frame = 0;
        t->keyIndex = 0;
        t->cueIndex = 0;
        t->step++;
        for (i = 0; i < 16; i++) {
            t->mat[i] = source[i];
        }
    case 1:
        cues = D_006EEE98[D_00472F10[t->slot]];
        passes = (*(u8 *)0x3137AC == 0) ? 1 : 2;
        for (pass = 0; pass < passes; pass++) {
            CurveKey *key = D_006EED60[owner->unkBB1 + t->track * 2] + t->keyIndex;
            CurveCue *cue;
            f32 rot[16];

            func_00340310(0, flConvertRtoS((key[1].value - key[0].value) * (f32)(t->frame - key[0].frame) / (f32)(key[1].frame - key[0].frame) + key[0].value) & 0xFFFF, 0, rot);
            flmatInit(t->mat);
            flmatMul33(t->mat, rot, source);
            t->mat[12] = source[12];
            t->mat[13] = source[13];
            t->mat[14] = source[14];
            t->mat[15] = source[15];
            t->frame++;
            if (cues[owner->unkBB1 + t->track * 2] != NULL && t->cueIndex != -1) {
                cue = cues[owner->unkBB1 + t->track * 2] + t->cueIndex;
                if (cue->frame < t->frame) {
                    request_scenario_remapped_bank_two_sound_with_optional_position_candidate(&t->mat[12], cue->id);
                    if (cue[1].frame == -1) {
                        t->cueIndex = -1;
                    } else {
                        t->cueIndex++;
                    }
                }
            }
            if (key[1].frame < t->frame) {
                t->keyIndex++;
                if (key[2].frame == -1) {
                    if (t->track == 1) {
                        t->step = 3;
                    } else {
                        t->step++;
                    }
                    return;
                }
            }
        }
        break;
    case 3:
        if (D_00472D10[t->slot] != (s32)t->mat) {
            func_005436F0(t);
        }
        break;
    case 2:
        if (t->track == 0 || t->track == 6) {
            f32 *saved = (f32 *)(D_00470090 + (t->slot << 6) + 0xB20);

            for (i = 0; i < 16; i++) {
                saved[i] = t->mat[i];
            }
        }
        if (D_00472D10[t->slot] == (s32)t->mat) {
            unbind_model_slot_and_clear_external_pose_pointer(t->slot);
        }
        func_005436F0(t);
        break;
    }
}

void func_003405D0(f32 *out, const f32 *v, f32 s);
extern f32 D_249320;

/* REG-ONLY | 11 words off (48 vs 47) | confidence high | next: the original keeps both radii in float registers across the distance call (f20 and f21).
   Tests two spheres: when they overlap, writes the vector that pushes sphere A out of sphere B (zero when the centres coincide) and returns 1. */
s32 resolve_two_sphere_centers_into_penetration_vector_candidate(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *out) {
    f32 away[3];
    f32 distance = flvecCalcDistance(centerA, centerB);
    f32 reach = radiusA + radiusB;

    if (distance > reach) {
        return 0;
    }
    if (distance <= D_249320) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        func_00340560(away, centerA, centerB);
        func_003405D0(out, away, (reach - distance) / distance);
    }
    return 1;
}

extern ItemSlot D_003967D0[];
extern char D_007514D0[];
extern char D_00751510[];
extern char D_00751520[];
void func_005657C0(void);
s32 func_00565B10(u16 room);
s32 func_00565CF0(u16 room);
void func_00565E60(u16 room);
void func_00566280(void);
s32 is_idle(void);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
s32 Item_LoadTypes(s32 *p);
s32 Item_LoadSpots(s32 *p);
s32 copy_counted_resource_property_rows_candidate(s32 *p);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
s32 load_current_scenario_member_by_name(const char *name, void *buf);

/* REWRITE | 22 words off (62 vs 58) | confidence high | next: the original keeps the room number in a saved register through the three calls and the loop counter in another.
   Reloads the room's item data: runs the two loaders for the current room, and, when bit 0 of the option byte is set, gives every
   owned item that can be picked up and has no count a count of one. */
void func_00565A20(void) {
    u16 room = *(u16 *)0x3137BA;
    s32 i;

    func_005657C0();
    if (is_idle() == 1) {
        func_00565CF0(room);
    } else {
        func_00565B10(room);
    }
    func_00565E60(room);
    if (*(u8 *)0x491366 & 1) {
        for (i = 0; i < 0x100; i++) {
            ItemSlot *slot = &D_003967D0[i];

            if (slot->active != 0 && slot->unk6 != 0x20 && ItemSlot_TestFlags(i, 1) != 0 && ItemSlot_TestFlags(i, 0x6000) != 0 && slot->unk24 <= 0) {
                slot->unk24 = 1;
            }
        }
    }
    func_00566280();
}

/* REG-ONLY | 2 words off (66 vs 66) | confidence high | next: the original re-reads the header pointer at 0x313810 before the second and third loader call.
   Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands its three
   tables (item types, item spots, property rows) to their loaders when present. */
void func_00565E60(u16 room) {
    char name[0x40];
    void *buffer = *(void **)0x3137FC;
    s32 *header;

    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_00751510, D_007514D0, room);
        if (gfx_decode_image_dispatch(name, buffer, 1, 0) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00751520, room);
        if (load_current_scenario_member_by_name(name, buffer) == 0) {
            return;
        }
    }
    header = *(s32 **)0x313810;
    if (header[0] != 0 && header[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)header + header[0]));
    }
    if (header[2] != 0 && header[3] != 0) {
        Item_LoadSpots((s32 *)(*(u8 **)0x313810 + header[2]));
    }
    if (header[4] != 0 && header[5] != 0) {
        copy_counted_resource_property_rows_candidate((s32 *)(*(u8 **)0x313810 + header[4]));
    }
}

/* An entry of the content property table at D_00716100 (8 bytes). */
typedef struct ItemPropEntry {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
} ItemPropEntry;

extern ItemPropEntry D_00716100[];
extern u8 D_007177A0[];
extern u8 D_007175A0[];
extern u8 D_00716770[];
extern u8 D_491146[];
extern s16 D_0048AC10[];
extern s32 D_24B0B8;
extern s16 D_24B1C0;

/* REG-ONLY | 1 words off (68 vs 68) | confidence high | next: the original clears the table headers in the order slots, counters, combos, then the loop, and walks the four entries downward.
   Clears every item table of the room (slots, types, combinations, property rows, the 0xFF-filled placement table) and resets the
   128 property entries to their defaults. */
void func_005657C0(void) {
    s32 i;

    memset(D_003967D0, 0, 0x3C00);
    D_24B0B8 = 0;
    D_24B1C0 = 0;
    memset(D_007177A0, 0, 0x300);
    memset(D_007175A0, 0, 0x40);
    memset(D_00716980, 0, 0xC18);
    memset(D_00716770, 0, 0x204);
    memset(D_00716510, 0xFF, 0x258);
    for (i = 0; i < 0x81; i++) {
        D_00716100[i].unk0 = 0x32;
        D_00716100[i].unk4 = 0;
        D_00716100[i].unk2 = 0;
        D_00716100[i].unk6 = 0;
    }
    memset(D_491146, 0, 0x20);
    for (i = 3; i >= 0; i--) {
        D_0048AC10[0x1318 / 2 + i] = 0;
    }
    *(s16 *)0x491190 = 0xFFFF;
}

/* The actor members the local-player publishing code touches (File 2 layout), named by offset. */
typedef struct PlayerFlagsView {
    u8 pad000[3];
    u8 kind; /* 0x003 */
    u8 pad004[8 - 4];
    u8 act[4]; /* 0x008 */
    u8 pad00C[0x1E2 - 0xC];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 unkBB8; /* 0xBB8 */
    u32 unkBBC; /* 0xBBC */
    u8 padBC0[0xD96 - 0xBC0];
    u16 unkD96; /* 0xD96 */
} PlayerFlagsView;

s32 is_locally_controlled_actor_candidate(PlayerFlagsView *a);
void request_room_owner_by_session_mode_candidate(u8 player);
void Char_SaveStart(void *a);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(PlayerFlagsView *a, s32 kind);
void Char_DropHeldItems(PlayerFlagsView *a, s32 flag);

/* REG-ONLY | 10 words off (66 vs 66) | confidence high | next: the original keeps the actor in s6 and the five saved fields in s0 to s5; declare the saved values in the order flags, act[0..3], unk1E2.
   For a locally controlled player: announces its terminal state to the others. It is shown for the moment in action 1 / 0x30 with room 0, saved,
   a second event is sent when it dropped items, and then the action bytes, flags and room are put back. */
void publish_authority_actor_terminal_snapshot_with_temporary_room_zero_and_action_one_thirty_candidate(PlayerFlagsView *a) {
    u32 flags;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
    u16 room;

    if (is_locally_controlled_actor_candidate(a) == 0) {
        return;
    }
    a->unkBB8 |= 0x200;
    a->unkBBC |= 0x20000000;
    request_room_owner_by_session_mode_candidate(a->kind);
    flags = a->unkBB8;
    act0 = a->act[0];
    act1 = a->act[1];
    act2 = a->act[2];
    act3 = a->act[3];
    room = a->unk1E2;
    a->unk1E2 = 0;
    a->act[0] = 1;
    a->act[1] = 0x30;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a);
    send_local_player_actor_full_or_auxiliary_state_event_candidate(a, 1);
    a->unkD96 = 0;
    Char_DropHeldItems(a, 0);
    if (a->unkD96 != 0) {
        send_local_player_actor_full_or_auxiliary_state_event_candidate(a, 7);
        a->unkD96 = 0;
    }
    a->unkBB8 = flags;
    a->act[0] = act0;
    a->act[1] = act1;
    a->act[2] = act2;
    a->act[3] = act3;
    a->unk1E2 = room;
}

/* The record of a room object being pushed against (File 2 layout), named by offset. */
typedef struct PushRecord {
    u8 pad00[0x34];
    struct PushActor *actor; /* 0x34 */
    u8 pad38[0x40 - 0x38];
    struct PushObject *object; /* 0x40 */
    u8 unk44; /* 0x44 */
} PushRecord;

typedef struct PushActor {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 pad03[0x38 - 0x3];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x92 - 0x44];
    s16 yaw; /* 0x92 */
    u8 pad94[0xBD1 - 0x94];
    u8 unkBD1; /* 0xBD1 */
    u8 padBD2[0xCB8 - 0xBD2];
    s8 unkCB8; /* 0xCB8 */
    u8 padCB9[0xCC0 - 0xCB9];
    u8 unkCC0; /* 0xCC0 */
} PushActor;

typedef struct PushObject {
    u8 pad000[0x200];
    f32 pos[3]; /* 0x200 */
    u8 pad20C[0x240 - 0x20C];
    u8 unk240; /* 0x240 */
} PushObject;

extern f32 D_006D6DA0[3];
void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 func_00340100(s16 a);
s32 RoomObj_IsAtPushSide(PushActor *o, u8 item);

/* REWRITE | 33 words off (71 vs 69) | confidence high | next: the original reads the facing constant into the stack with an 8-byte move then a word; keep the object pointer in s2.
   When the pushed object lies in front of the pushing actor (within the facing cone), is at its push side, adds one to the actor's push counter (capped at 0xFF) and
   stores the record's byte; type 2 actors get their flag at 0xCB8 set instead. */
void collision_proxy_publish_room_grid_contact_after_facing_admission_candidate(PushRecord *rec) {
    f32 forward[3];
    f32 toObject[3];
    f32 world[3];
    f32 rot[16];
    PushActor *actor;
    PushObject *object;
    f32 facing;

    forward[0] = D_006D6DA0[0];
    forward[1] = D_006D6DA0[1];
    forward[2] = D_006D6DA0[2];
    actor = rec->actor;
    switch (actor->type) {
    case 0:
        object = rec->object;
        func_00340410(toObject, object->pos, actor->pos);
        flvecNormalize(toObject);
        func_00340310(0, actor->yaw, 0, rot);
        flvecApplyMat33(world, forward, rot);
        facing = flvecInnerProduct(toObject, world);
        if (!(facing < func_00340100(0x2000)) && RoomObj_IsAtPushSide(actor, object->unk240) != 0) {
            if (actor->unkBD1 != 0xFF) {
                actor->unkBD1++;
            }
            actor->unkCC0 = rec->unk44;
        }
        break;
    case 2:
        actor->unkCB8 = 1;
        break;
    }
}

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Actor6c *a, s32 motion, f32 start);
s32 build_up_alignment_quaternion_for_one_or_two_modes_candidate(u8 *a, u8 *b, s8 mode);

/* REWRITE | 127 words off (104 vs 159) | confidence high | next: the original writes the three turn cases out in full (jump table) instead of sharing one block with a test of the step.
   Plays a 0x6C-kind actor's transition between two surfaces: steps 0 to 3 pick the motion and move to step 4, 5 or 6, which wait for
   the motion to finish and then restore the saved action bytes and motion and set the up-vector side (steps 5 and 6 flip it). */
void play_actor_6c_surface_transition_then_restore_saved_secondary_and_motion_candidate(Actor6c *a) {
    u8 step = a->act[2];

    a->unkBBD = 1;
    switch (step) {
    case 0:
        a->act[2] = 4;
        a->unkC9E = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 9, 0.0f);
        break;
    case 1:
        a->act[2] = 4;
        a->unkC9E = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 0xA, 0.0f);
        break;
    case 2:
        a->act[2] = 5;
        a->unkC9E = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 9, 0.0f);
        break;
    case 3:
        a->act[2] = 6;
        a->unkC9E = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, 9, 0.0f);
        break;
    case 4:
    case 5:
    case 6:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->unkC9E = 1;
            a->unkBFC = a->act[0];
            a->unkBFD = a->act[1];
            a->act[1] = a->act[3];
            a->act[2] = 1;
            a->act[3] = 0;
            if (step == 5) {
                a->unkBBB = (a->unkBBB == 1) ? 0 : 1;
            } else if (step == 6) {
                a->unkBBB = (a->unkBBB == 1) ? 2 : 1;
            }
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(a, a->unkD5E, 0.0f);
            activate_actor_animation_track_banks(a);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(a->unkD30, a->unkD18, a->unkBBB);
            a->unkC54 = 7;
        }
        break;
    }
    a->pos80[0] = a->pos[0];
    a->pos80[1] = a->pos[1];
    a->pos80[2] = a->pos[2];
}

u16 func_001ADEF0(s32 n);
s16 func_00603480(void);
void variant_e_transition_field_reads_without_state_mutation_candidate_006979A0(Actor6c *a);

/* REWRITE | 119 words off (148 vs 174) | confidence high | next: the original tests the second byte with a compare chain (16, 15, 11, 14, 8, 4, 1, 0) and writes the 15 and 16 blocks out twice.
   Sets the two timers of a 0x6C-kind actor starting an action of kind 1: the wait (random or fixed, in frames at the game's
   rate) and the saved yaw, chosen by the action's second byte; then lets the shared start routine read the fields. */
void initialize_actor_6c_action_timers_and_saved_yaw_parameter_candidate(Actor6c *a) {
    a->unkE = 0;
    a->unkC = 0;
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 0:
            a->unkE = func_00603480();
            break;
        case 1:
            a->unkE = (func_001ADEF0(1) % 600 + 300) / D_24B1D0;
            break;
        case 4:
            if (a->unkBFC == 1 && (a->unkBFD == 0xB || a->unkBFD == 4 || a->unkBFD == 0xF)) {
                a->unkC = a->yawVel;
            } else {
                a->unkC = a->yaw;
            }
            a->unkE = 0x1E;
            break;
        case 8:
            a->unkC = func_001ADEF0(1) & 1;
            a->unkE = (func_001ADEF0(1) & 1) * 0x1E + 0x1E;
            break;
        case 14:
            if (a->unkBFC == 1 && a->unkBFD == 0xF) {
                a->unkC = a->yawVel;
            } else {
                a->unkC = a->yaw;
            }
            a->unkE = ((func_001ADEF0(1) % 6 + 3) * 0x1E) / D_24B1D0;
            break;
        case 11:
            if (a->unkBFC == 1 && a->unkBFD == 4) {
                a->unkC = a->yawVel;
            } else {
                a->unkC = a->yaw;
            }
            break;
        case 15:
        case 16:
            a->unkC = a->yawVel;
            a->unkE = (func_001ADEF0(1) % 3 + 1) * 10;
            break;
        }
    }
    variant_e_transition_field_reads_without_state_mutation_candidate_006979A0(a);
}

void route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(u8 a, ActorSaved *b);
void func_34A530(f32 radius, f32 *pos, u16 yaw);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(ActorSaved *a, s32 kind);
f32 Char_GetFloorDistance(ActorSaved *a, f32 *to);

/* Marks the actor as resting in the given mode: its action bytes are cleared when the mode changes. */
static void set_resting_mode(ActorSaved *a, u8 mode) {
    if (a->unkFD3 != mode) {
        a->act[0] = 0;
        a->act[1] = 0;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unkFD4 = 0;
    }
    a->unkFD3 = mode;
    a->visible = 1;
}

/* STATIC-HELPER | 98 words off (155 vs 194) | confidence high | next: the original writes set_resting_mode out in each of its four places and tests the already-cleared bit 0x08000000 again.
   Restore sequence of an actor that goes back to its saved pose: puts it at the saved position and yaw, waits five frames, then waits until
   the floor under it is within 20 units (or the 0x08000000 flag is set), and ends by clearing its work bytes. */
void tick_actor_saved_transform_restore_sequence_candidate(ActorSaved *a) {
    f32 distance;

    switch (a->step) {
    case 0:
        a->visible = 0;
        a->step++;
        a->unk1048 = 0;
        a->flags |= 0x4000;
        a->flags &= ~0x08000000;
        set_resting_mode(a, 0);
        route_encoded_interaction_id_to_kind0_or_kind1_actor_placement(a->unk1170, a);
        a->pos[0] = a->savedPos[0];
        a->pos[1] = a->savedPos[1];
        a->pos[2] = a->savedPos[2];
        a->yaw = a->savedYaw;
        a->restoreYaw = a->yaw;
        a->restorePos[0] = a->pos[0];
        a->restorePos[1] = a->pos[1];
        a->restorePos[2] = a->pos[2];
        a->unkFE0 = 5;
        func_34A530(150.0f, a->restorePos, a->restoreYaw);
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        return;
    case 1:
        a->step++;
    case 2:
        a->flags &= ~0x08000000;
        if (a->unkFE0 != 0) {
            a->unkFE0--;
            return;
        }
        a->step++;
        set_resting_mode(a, 1);
    case 3:
        distance = Char_GetFloorDistance(a, a->restorePos);
        if (a->flags & 0x08000000) {
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        } else if (distance < 20.0f) {
            a->flags &= ~0x4000;
            a->step++;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
            return;
        } else {
            set_resting_mode(a, 1);
            return;
        }
    case 4:
        a->flags &= ~0x4000;
        a->unkFEB = 2;
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    case 10:
        a->unkFEB = 2;
        a->visible = 1;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(a, 1);
        a->unkFEF = 0;
        a->unkFEE = 0;
        a->unkFED = 0;
        a->step = 0;
        memset(a->unk1018, 0, 0x10);
        break;
    }
}

s32 Char_TakeMotionChange(void *a);
void Char_StartMotion(void *a, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(void *a, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(void *a);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, void *root);
void interpolate_xyz_with_actor_alignment_curve_candidate(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *out, s16 *v, s16 *to, f32 a, f32 b);
void func_00590380(void *a);
extern u8 D_006D5970[];
extern f32 D_2491B4;

/* Ends the alignment: back to the idle action with its motion. */
static void finish_alignment(ActorAlign *a) {
    a->unk54B = 0;
    a->unk544 &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(a);
    Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
    activate_actor_animation_track_banks(a);
}

/* STATIC-HELPER | 92 words off (177 vs 205) | confidence high | next: the original writes finish_alignment out in both places; the motion constants f12 and f13 are loaded in its middle.
   Action 0x30 of an actor: walks it to a saved goal position and yaw (the goal moved on by the first motion's travel) over 10 or 20 frames,
   then plays out the motion and returns it to the idle action. A motion change in between ends it at once. */
void align_action30_pose_to_saved_goal_plus_motion_delta_then_complete_event(ActorAlign *a) {
    f32 delta[3];
    f32 total;
    s32 i;

    a->unk546 |= 0x1F;
    a->unk32 = 0xFF;
    if (Char_TakeMotionChange(a) != 0) {
        finish_alignment(a);
        return;
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk54B = 0x30;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->unk4E4[0] = 0.0f;
        a->unk4E4[1] = 0.0f;
        a->unk4E4[2] = 0.0f;
        a->goal[0] = a->savedPos[0];
        a->goal[2] = a->savedPos[2];
        a->goal[1] = a->pos[1];
        a->goalYaw = a->savedYaw;
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_006D5970, 0.0f, 10.0f);
        a->start[0] = a->pos[0];
        a->start[1] = a->pos[1];
        a->start[2] = a->pos[2];
        a->startYaw = a->yaw;
        a->timer = (*(u8 *)0x3137AC == 0) ? 0x14 : 0xA;
        flCalcTransVelocity(0.0f, 20.0f, delta, *(void **)((u8 *)a->model + 0x824));
        flvecRotY(delta, D_2491B4 * (f32)a->goalYaw / 65536.0f);
        a->goal[0] += delta[0];
        a->goal[1] += delta[1];
        a->goal[2] += delta[2];
        break;
    case 2:
        if (a->timer != 0) {
            total = (*(u8 *)0x3137AC == 0) ? 0x14 : 0xA;
            a->timer--;
            interpolate_xyz_with_actor_alignment_curve_candidate(a->pos, a->start, a->goal, total - (f32)a->timer, total);
            Angle_Ease(&a->yaw, &a->startYaw, (s16 *)&a->goalYaw, total - (f32)a->timer, total);
            a->unk4E4[0] = 0.0f;
            a->unk4E4[1] = 0.0f;
            a->unk4E4[2] = 0.0f;
            if (a->timer == 0) {
                a->pos[0] = a->goal[0];
                a->pos[1] = a->goal[1];
                a->pos[2] = a->goal[2];
                a->yaw = a->goalYaw;
            }
        }
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            a->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        func_00590380(a);
        finish_alignment(a);
        break;
    }
}

/* A collision proxy record (File 2 layout), named by offset. */
typedef struct ProxyRec {
    u8 pad00[0x24];
    s32 unk24; /* 0x24 */
    u8 pad28[0x30 - 0x28];
    s8 type; /* 0x30 */
    s8 value; /* 0x31 */
    u8 unk32; /* 0x32 */
    u8 pad33[0x3C - 0x33];
    s8 unk3C; /* 0x3C */
    s8 unk3D; /* 0x3D */
    u8 pad3E;
    s8 index; /* 0x3F: place in the list, from 1 */
    s32 unk40; /* 0x40 */
    s32 unk44; /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 unk4C; /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 unk54; /* 0x54 */
    s32 unk58; /* 0x58 */
    s32 unk5C; /* 0x5C */
    s32 unk60; /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 unk68; /* 0x68 */
    s32 unk6C; /* 0x6C */
    u8 pad70[0x74 - 0x70];
    s32 unk74; /* 0x74 */
    s32 unk78; /* 0x78 */
    u8 pad7C[0x86 - 0x7C];
    s16 unk86; /* 0x86 */
} ProxyRec;

extern u8 D_00718E30[];
ProxyRec *func_00590BF0(s32 a);
ProxyRec *create_type84_proxy_by_extending_model_local_depth_sides_candidate(ProxyRec *p);
ProxyRec *create_inactive_type85_proxy_with_model_local_depth_plus_minus_sixty_candidate(ProxyRec *p);
void reset_collision_proxy_type_five_contact_status_fields_candidate(ProxyRec *p);
void reproject_only_proxy_corners_one_and_two_through_selected_model_basis_candidate(ProxyRec *p);

/* JUMP-TABLE | 145 words off (213 vs 224) | confidence high | next: the original tests the type through a 14-entry jump table whose cases 11 to 13 share one store with case 8; keep the switch dense.
   Creates a collision proxy for each record of a room's proxy list (kinds 0 to 10 set their own state, kinds 0 and 2 also build the
   model-side proxy), copying the record's three blocks into it. */
void load_relative_collision_proxy_records_and_type_specific_room_state_candidate(u8 *list) {
    u32 count = *(u32 *)(list + 4);
    u8 *table = *(u8 **)(*(u8 **)0x313814 + 0x8000);
    u32 i;

    for (i = 0; i < count; i++) {
        u8 *rec = list + ((u32 *)(list + 8))[i];
        ProxyRec *proxy = func_00590BF0(0);
        s32 kind = *(s32 *)rec;

        proxy->type = kind;
        proxy->value = *(s32 *)(rec + 4);
        proxy->unk3D = 0;
        proxy->index = i + 1;
        proxy->unk32 = D_00718E30[kind];
        memcpy(proxy, rec + 8, 0x20);
        memcpy((u8 *)proxy + 0x20, rec + 0x28, 8);
        memcpy((u8 *)proxy + 0x40, rec + 0x30, 0x80);
        switch (kind) {
        case 0:
            proxy->unk4C = table[proxy->unk40];
            D_00470090[proxy->unk4C + 0x2E80] = proxy->unk5C;
            *(s16 *)&proxy->unk68 = 0xFFFF;
            proxy->unk3C = 1;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_type84_proxy_by_extending_model_local_depth_sides_candidate(proxy);
            break;
        case 1:
            proxy->unk3C = 1;
            proxy->unk86 = 0xFFFF;
            if (proxy->unk6C == 8 || proxy->unk6C == 7 || proxy->unk6C == 0) {
                proxy->unk68 = (proxy->unk58 - 0x8000) & 0xFFFF;
            }
            break;
        case 2:
            proxy->unk44 = table[proxy->unk40];
            *(s16 *)&proxy->unk68 = 0xFFFF;
            D_00470090[proxy->unk44 + 0x2E80] = proxy->unk54;
            proxy->unk6C = -1;
            D_00470090[proxy->unk40 * 0x60 + 0x4F54] = *(s32 *)rec;
            create_inactive_type85_proxy_with_model_local_depth_plus_minus_sixty_candidate(proxy);
            proxy->unk3C = 1;
            if (*(u16 *)0x3137BA == 1 && *(u16 *)0x3137BC == 1) {
                proxy->unk3C = 0;
            }
            break;
        case 3:
            proxy->unk3C = 0;
            *(u16 *)&proxy->unk58 = 0xFFFF;
            break;
        case 4:
            proxy->unk3C = 0;
            proxy->unk68 = -1;
            break;
        case 5:
            reset_collision_proxy_type_five_contact_status_fields_candidate(proxy);
            break;
        case 6:
            proxy->unk3C = 1;
            proxy->unk60 = table[proxy->unk40 + 0x20];
            reproject_only_proxy_corners_one_and_two_through_selected_model_basis_candidate(proxy);
            break;
        case 7:
            proxy->unk3C = 1;
            if (proxy->unk4C == 0x21) {
                proxy->unk78 = table[proxy->unk40];
            } else {
                proxy->unk78 = table[proxy->unk40 + 0x20];
            }
            if (proxy->unk4C == 0xD || proxy->unk4C == 0xE || proxy->unk4C == 4 || proxy->unk4C == 3 || proxy->unk4C == 2) {
                D_00470090[proxy->unk78 + 0x2E80] = proxy->unk74;
            }
            break;
        case 8:
        case 11:
        case 12:
        case 13:
            proxy->unk3C = 0;
            break;
        case 10:
            *(f32 *)0x47507C = proxy->unk24;
            proxy->unk3C = 0;
            break;
        }
    }
}

extern f32 D_006D5890[][3];
extern f32 D_249230;
extern f32 D_249234;
s32 func_00620530(void *task);

/* REWRITE | 51 words off (82 vs 70) | confidence high | next: the original copies the three position floats through f0 to f2 loaded together and keeps the step byte in a1.
   Task of a fixed-position room prop: places it at its table position with unit scale, then slides it along z each frame and wraps it back
   after 150 frames once it has gone past zero; step 2 hides it and step 3 runs the common task end. */
void scroll_room_work_effect(ActorM *a) {
    switch (a->act[0]) {
    case 0:
        a->unk200 = 0x2C003;
        a->pos[0] = D_006D5890[a->unk4][0];
        a->pos[1] = D_006D5890[a->unk4][1];
        a->pos[2] = D_006D5890[a->unk4][2];
        a->vel[2] = D_249230;
        a->scale[2] = 1.0f;
        a->scale[1] = 1.0f;
        a->scale[0] = 1.0f;
        a->unkC = 0x96;
        a->visible = 1;
        a->act[0]++;
    case 1:
        a->pos[2] += a->vel[2];
        a->unkC--;
        if (a->unkC <= 0) {
            a->unkC = 0x96;
            if (a->pos[2] <= 0.0f) {
                a->pos[2] = D_249234;
            }
        }
        break;
    case 2:
        a->act[0]++;
        a->visible = 0;
        break;
    default:
        func_00620530(a);
        break;
    }
}

extern f32 D_006FD8E0[3];
void Npc_WalkTo(ActorSaved *a, f32 *to);
f32 Char_GetDistance(ActorSaved *a, f32 *pos);
void advance_actor_6d6de0_scenario_sequence_clear_substates(ActorSaved *a);

/* REWRITE | 46 words off (59 vs 70) | confidence high | next: the original copies the target vector with an 8-byte move and a word; keep it in a local array and copy it to the actor first.
   Walks the actor towards a fixed scenario position; within 20 units of it, sets its facing and rest mode 13 and goes to the next step of the scenario sequence. */
void tick_actor_6d6de0_approach_fixed_scenario_position_candidate(ActorSaved *a) {
    f32 target[3];

    target[0] = D_006FD8E0[0];
    target[1] = D_006FD8E0[1];
    target[2] = D_006FD8E0[2];
    a->goalPos[0] = target[0];
    a->goalPos[1] = target[1];
    a->goalPos[2] = target[2];
    Npc_WalkTo(a, target);
    if (!(a->flags & 0x08000000)) {
        set_resting_mode(a, 1);
    }
    if (Char_GetDistance(a, a->goalPos) < 20.0f) {
        a->restoreYaw = 0x5780;
        a->unkFE8 = 1;
        if (!(a->flags & 0x08000000)) {
            set_resting_mode(a, 0xD);
        }
        advance_actor_6d6de0_scenario_sequence_clear_substates(a);
    }
}

extern f32 D_24918C;
u8 func_00633B30(void *actor);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 a, s32 id, s32 b, s32 c, void *update);
void release_render_work_child_matrix_records_candidate(void *task);
void request_class_zero_actor_sound_from_identity_bank_candidate(void *actor, s32 id);
void func_00628840(void *task);

/* The target of the effect task, as the task reads it (File 2 layout), named by offset. */
typedef struct EffectTarget {
    u8 pad000[0x38];
    f32 pos[3]; /* 0x038 */
    u8 pad044[0x170 - 0x44];
    f32 unk170; /* 0x170 */
    u8 pad174[0x184 - 0x174];
    f32 unk184; /* 0x184 */
    u8 unk188; /* 0x188 */
    u8 pad189[0x1E2 - 0x189];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0xBB8 - 0x1E4];
    u32 flags; /* 0xBB8 */
} EffectTarget;

/* The effect task: its timer and the actor it follows. */
typedef struct EffectTask {
    u8 pad00[0xC];
    s16 timer; /* 0x0C */
    u8 pad0E[0x24 - 0xE];
    EffectTarget *target; /* 0x24 */
} EffectTask;

/* REWRITE | 28 words off (80 vs 83) | confidence high | next: the original builds the effect position in three stack floats stored in the order x, z, y, and keeps the task in s1.
   Task that, while its target actor is alive and in the current room, spawns the type-7 effect at the target's feet every 30 to 37 frames and
   plays a sound; it releases its effects and ends when the target is gone or loses flag 2. */
void periodically_emit_effect7_at_owner_floor_when_status_and_room_admit(EffectTask *task) {
    EffectTarget *target = task->target;
    f32 pos[3];
    Obj250L *effect;

    if (target == NULL || !(target->flags & 2)) {
        release_render_work_child_matrix_records_candidate(task);
        func_00620530(task);
        return;
    }
    if (!func_00633B30(target)) {
        return;
    }
    if (target->unk1E2 != *(u16 *)0x3137BC) {
        return;
    }
    if (target->unk188 == 1 && target->pos[1] <= target->unk184) {
        return;
    }
    task->timer--;
    if (task->timer >= 0) {
        return;
    }
    pos[0] = target->pos[0];
    pos[2] = target->pos[2];
    pos[1] = 5.0f + target->unk170;
    effect = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, -1, 7, -1, 0x1A193, func_00628840);
    if (effect != NULL) {
        effect->unk12 = 0x5A;
        effect->unkF0 = D_24918C;
    }
    task->timer = (func_001ADEF0(1) & 7) + 0x1E;
    request_class_zero_actor_sound_from_identity_bank_candidate(target, 0x16);
}

extern char D_007514B0[];
extern char D_007514F0[];
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);

/* One entry of a room's item placement file: the item id (0xFFFF for none), its count and a chance weight. */
typedef struct ItemPlacement {
    u16 id; /* 0x00 */
    u8 count; /* 0x02 */
    u8 weight; /* 0x03 */
} ItemPlacement;

/* Fills a freshly made item slot from a placement entry. */
static void fill_item_slot(ItemSlot *slot, ItemPlacement *entry) {
    slot->unk6 = entry->id;
    slot->unk24 = entry->count;
    slot->flags = 0x800;
    if (slot->unk6 == 0xA0) {
        *(s16 *)slot->unk26 = (*(u8 *)0x3137AC == 0) ? 0x258 : 0x12C;
    }
}

/* STATIC-HELPER | 57 words off (79 vs 90) | confidence high | next: the original writes fill_item_slot out in each loop; the second loop's pointers sit in s0 and s2.
   Loads the room's fixed item placement file and creates an item slot for every entry that names an item; stops quietly when the slots run out. */
s32 func_00565CF0(u16 room) {
    char name[0x40];
    s32 *file = *(s32 **)0x3137FC;
    ItemPlacement *entry;
    ItemSlot *slot;
    s32 count;
    s32 i;

    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, *(u8 *)0x49135A + 0x10);
        if (gfx_decode_image_dispatch(name, file, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, *(u8 *)0x49135A + 0x10);
        if (load_current_scenario_member_by_name(name, file) == 0) {
            return 0;
        }
    }
    count = file[1];
    if (file[0] != 4 || count == 0) {
        return 0;
    }
    entry = (ItemPlacement *)(file + 2);
    for (i = 0; i < count; i++, entry++) {
        if (entry->id != 0xFFFF) {
            slot = ItemSlot_New(0, i + 1, 0);
            if (slot == NULL) {
                break;
            }
            fill_item_slot(slot, entry);
        }
    }
    return 1;
}

/* STATIC-HELPER | 69 words off (108 vs 120) | confidence high | next: the original draws the two random numbers in the order variant, roll and keeps the roll in s0 across the call to sprintf.
   Loads the room's random item placement file for a random variant and, for each group of three entries, rolls once and creates the one entry
   its weight range covers. */
s32 func_00565B10(u16 room) {
    char name[0x40];
    s32 variant = *(u8 *)0x49135A * 4 + (func_001ADEF0(2) & 3);
    s32 *file = *(s32 **)0x3137FC;
    s32 roll = func_001ADEF0(0) % 100;
    ItemPlacement *group;
    ItemSlot *slot;
    s32 count;
    s32 i;
    s32 j;

    if (*(s8 *)0x3137B7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, variant);
        if (gfx_decode_image_dispatch(name, file, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, variant);
        if (load_current_scenario_member_by_name(name, file) == 0) {
            return 0;
        }
    }
    count = file[1];
    if (file[0] != 4 || count == 0) {
        return 0;
    }
    group = (ItemPlacement *)(file + 2);
    for (i = 0; i < count; i++, group += 3) {
        s32 left = roll;

        for (j = 0; j < 3; j++) {
            left -= group[j].weight;
            if (left < 0) {
                if (group[j].id != 0xFFFF) {
                    slot = ItemSlot_New(0, i + 1, 0);
                    if (slot != NULL) {
                        fill_item_slot(slot, &group[j]);
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* The effect source of a class-zero owner (File 2 layout), named by offset. */
typedef struct EffectSource {
    u8 pad00[0xD];
    u8 unkD; /* 0x0D */
    u8 pad0E[0x1B - 0xE];
    u8 unk1B; /* 0x1B: which basis to build */
    f32 pos[3]; /* 0x1C */
    u8 pad28[0x2C - 0x28];
    struct EffectOwner *owner; /* 0x2C */
} EffectSource;

typedef struct EffectOwner {
    u8 pad00[2];
    u8 type; /* 0x02 */
} EffectOwner;

void build_orthonormal_basis_from_zy_inputs_candidate(f32 *m, const f32 *dir, const f32 *up);
void flmatMakeLookAt(f32 *m, const f32 *eye, const f32 *at, const f32 *up);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(EffectOwner *o, f32 *m, f32 *pos, s32 a);
void spawn_table_selected_actor_effect_and_position_notification_candidate(EffectOwner *o, s32 a, f32 *pos, s32 b);

/* REWRITE | 59 words off (91 vs 90) | confidence high | next: the original stores the up vector and the cleared matrix translation as raw words (sw $zero); set them through s32 views.
   Spawns the contact effect of an owner of class zero with the orientation its source asks for: kind 1 builds the basis from the given direction
   and an up vector, kind 2 looks from the summed point at the contact point and, with both flag bits 0x81, spawns the table effect one unit above it. */
void dispatch_class_zero_owner_contact_effect_basis_by_scene_event_candidate(EffectSource *src, f32 *contact, f32 *dir, f32 *offset, u32 flags) {
    f32 m[16];
    f32 up[3];
    f32 eye[3];
    f32 point[3];

    if (src->owner == NULL || src->owner->type != 0) {
        return;
    }
    switch (src->unk1B) {
    case 1:
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        build_orthonormal_basis_from_zy_inputs_candidate(m, dir, up);
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(src->owner, m, src->pos, src->unkD);
        break;
    case 2:
        func_003404F0(eye, contact, offset);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(m, eye, contact, up);
        m[12] = 0.0f;
        m[13] = 0.0f;
        m[14] = 0.0f;
        if ((flags & 0xFF & 0x81) == 0x81) {
            point[0] = contact[0];
            point[1] = contact[1];
            point[2] = contact[2];
            point[1] += 1.0f;
            spawn_table_selected_actor_effect_and_position_notification_candidate(src->owner, 0, point, src->unkD);
        } else {
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(src->owner, m, contact, src->unkD);
        }
        break;
    }
}

/* A scene slot record (File 2 layout): what is placed in it and by which actor. */
typedef struct SceneSlot {
    s8 unk0; /* 0x00 */
    s8 index; /* 0x01: the table entry copied, or -1 */
    s8 unk2; /* 0x02 */
    s8 unk3; /* 0x03 */
    ActorScene *actor; /* 0x04 */
} SceneSlot;

extern u8 D_0035FFD0[];
extern u8 D_3618D0[];
void release_actor_model_resource_slot_candidate(s32 slot, void *obj);

/* REWRITE | 27 words off (97 vs 98) | confidence high | next: the original keeps the found index as an s8 in s4 and tests it again after the stores (dsll32/dsra32 pairs).
   Fills a scene slot's actor: copies the table actor whose id matches the actor's id (or marks the slot as new), resets its action and state,
   and ties the slot to it; when the slot is of kind 1 and a table actor was copied, releases that table actor's resource slot. */
void configure_scene_actor_from_matching_primary_or_default_candidate(ActorScene *actor, SceneSlot *slot, s8 kind) {
    u8 wanted = actor->unkBB0;
    s8 found = -1;
    u8 keepKind;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_0035FFD0[0xF0 + i] == wanted) {
            slot->unk2 = 0;
            keepKind = actor->kind;
            memcpy(actor, &D_00476DD0[i], 0x1100);
            actor->kind = keepKind;
            found = i;
            break;
        }
    }
    if (i >= 8) {
        slot->unk2 = 1;
    }
    actor->active = 1;
    actor->visible = 0;
    actor->act[0] = 6;
    actor->act[3] = 0;
    actor->act[2] = 0;
    actor->act[1] = 0;
    actor->unkB50 = 0;
    actor->unkBC8 = 0;
    actor->unkBB0 = wanted;
    actor->unk1E2 = *(u16 *)0x3137BC;
    memset(actor->unkB54, 0, 0x50);
    slot->unk0 = 0;
    slot->actor = actor;
    slot->unk3 = kind;
    actor->unk549 = kind;
    slot->index = found;
    if (found != -1 && slot->unk3 == 1) {
        slot->unk2 = 1;
        release_actor_model_resource_slot_candidate(found, &D_00476DD0[found]);
        D_3618D0[found] = 0xFF;
    }
}

/* The door record the scene slot is chosen from; its kind decides which bytes carry the model and the variant. */
typedef struct DoorRecView {
    u8 pad00[0x30];
    u8 type; /* 0x30 */
    u8 pad31[0x44 - 0x31];
    u8 unk44; /* 0x44 */
    u8 pad45[0x4C - 0x45];
    u8 unk4C; /* 0x4C */
    u8 pad4D[0x58 - 0x4D];
    u8 unk58; /* 0x58 */
    u8 pad59[0x60 - 0x59];
    u8 unk60; /* 0x60 */
} DoorRecView;

/* One 0x60-byte scene slot record of the table at D_00470090 + 0x4F40. */
typedef struct SceneProgramSlot {
    u8 pad0;
    u8 unk1; /* 0x01 */
    u8 pad2;
    s8 unk3; /* 0x03 */
    s8 unk4; /* 0x04 */
    u8 pad5;
    u8 model; /* 0x06 */
    u8 anim; /* 0x07: which program list */
    u8 step; /* 0x08 */
    s8 unk9; /* 0x09 */
    u8 unkA; /* 0x0A */
    u8 padB[0x20 - 0xB];
    u8 pose[0x40]; /* 0x20 */
} SceneProgramSlot;

extern u8 *D_006ED840[];
extern u8 D_006ED780[];
extern u16 D_0048AFB6[][6];
DoorRecView *Zone_FindDoor(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 model, void *pose);

/* REWRITE | 44 words off (107 vs 109) | confidence high | next: the original keeps the program list pointer in v1 across the stores and reloads the step byte each time.
   Chooses a scene slot's program from the door it belongs to: takes the model and variant from the door (kinds 0 and 2), picks the program list
   from the variant, binds the model's pose and sets the first two steps of the list. Other door kinds do nothing here (the original reads
   whatever the model and variant registers held). */
void choose_scene_slot_program_from_resource_type_and_room_variant_candidate(u8 id) {
    SceneProgramSlot *slot = (SceneProgramSlot *)(D_00470090 + id * 0x60 + 0x4F40);
    DoorRecView *door = Zone_FindDoor(id);
    u8 *list;
    u8 variant;
    u8 model;

    if (door == NULL) {
        return;
    }
    switch (door->type) {
    case 0:
        variant = door->unk60;
        model = door->unk4C;
        break;
    case 2:
        model = door->unk44;
        variant = door->unk58;
        break;
    default:
        return;
    }
    if (variant == 3 || variant == 1) {
        slot->anim = 0x1C;
    } else if (variant == 0) {
        slot->anim = 0x10;
    }
    bind_model_slot_to_external_pose_and_copy_current_pose(model, slot->pose);
    slot->model = model;
    slot->unk3 = 1;
    slot->unk4 = 1;
    list = D_006ED840[slot->anim];
    slot->step = 0;
    slot->unkA = list[slot->step];
    slot->step++;
    slot->unk1 = D_006ED780[list[slot->step] * 2];
    if (D_0048AFB6[*(u16 *)0x3137BC][0] & (1 << id)) {
        slot->unk9 = list[slot->step] * 4 + 2;
    } else {
        slot->unk9 = list[slot->step] * 4;
    }
}

void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void Char_UpdateMatrix(ActorScript *a);
void build_rotated_actor_displacement_candidate_0062CA30(ActorScript *a);
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(ActorScript *a);

/* REWRITE | 48 words off (99 vs 110) | confidence high | next: the original zeroes the two displacement words with raw stores and converts the zero angle through dsll32/dsra32.
   Tick of an actor owned by a cutscene (while the cutscene flag is set): in step 6 it moves by the scripted displacement for a set number of
   frames, turns by its yaw step, switches to action 0x23 on request, and then runs the scripted motion and matrix update. */
void tick_cutscene_owned_actor_script_motion_and_action_23_callbacks_candidate(ActorScript *a) {
    f32 mat[16];
    f32 step[3];
    f32 moved[3];

    if (*(s8 *)0x4912C8 == 0) {
        return;
    }
    if (a->act[0] != 6) {
        return;
    }
    switch (a->unkB50) {
    case 1:
        a->visible = 1;
        a->unkB50++;
    case 2:
        if (a->unkB54 & 2) {
            a->act[1] = 0x23;
            a->unkB54 &= ~2;
            a->unkB5A = 0;
            a->act[3] = 0;
            a->act[2] = 0;
        }
        if (a->unkB59 == 0) {
            a->unk546 |= 8;
        }
        if (a->unkB90 != 0) {
            flmatInit(mat);
            func_00340310(a->unkB84, a->unkB86, 0, mat);
            step[0] = 0.0f;
            step[1] = 0.0f;
            step[2] = a->unkB88;
            flvecApplyMat33(moved, step, mat);
            a->pos[0] += moved[0];
            a->pos[1] += moved[1];
            a->pos[2] += moved[2];
            a->yaw += a->unkB8C;
            a->unkB90--;
            if (a->unkB90 == 0) {
                a->unkB8C = 0;
                a->unkB86 = 0;
                a->unkB84 = 0;
                a->unkB88 = 0.0f;
            }
        }
        if (a->act[1] != 0x23) {
            return;
        }
        initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(a);
        build_rotated_actor_displacement_candidate_0062CA30(a);
        Char_UpdateMatrix(a);
        break;
    }
}

extern u32 D_0048AD90[];
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(ActorM *a, s32 motion);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorM *a, s32 flag);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(ActorM *a);

/* REWRITE | 52 words off (119 vs 126) | confidence high | next: the original reads the bitmap word through a separate shift and index in each of the two tests; read the word into a local first.
   Actor of the 0x60F710 kind in action 5: idles in step 0, then waits for its table record, sets a countdown from it (step 1), waits until the
   room's flag bit is set (step 2) and picks its next idle or roaming action when the countdown ends (step 3). */
void tick_actor_60f710_primary_five_scene_bit_and_timer_activation_candidate(ActorM *a) {
    u32 word;
    u8 id;
    ActorSeqRecord *rec;

    a->unk546 = 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 1;
        request_actor_motion_without_blend_or_advance_when_already_current_candidate_005F0D10(a, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        rec = &D_0071A05E[a->unkBB0];
        if (rec->enabled != 0) {
            a->unkE = (rec->seconds * 0x3C) / D_24B1D0;
            id = a->unkBC9;
            word = D_0048AD90[id >> 5];
            if (id == 0 || (word & (1 << (id & 0x1F)))) {
                a->act[2] = 3;
            } else {
                a->act[2]++;
            }
            a->unkC48 = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        id = a->unkBC9;
        word = D_0048AD90[id >> 5];
        if (word & (1 << (id & 0x1F))) {
            a->act[2]++;
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        a->unkE--;
        if (a->unkE <= 0) {
            choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(a);
        }
        break;
    }
}

extern GameState D_0048BF60;
extern u8 D_0048AEB0[];
void clear_resident_text_queue_work_only_candidate(void);
void zero_scene_auxiliary_sixteen_record_pool_and_two_pointer_banks_candidate(void);
s32 start_float_overlay_rise_with_session_shifted_duration_candidate(s16 frames, u32 color);
void configure_stream_channel_level_ramp_candidate(s32 a, s32 b, s32 c);
s32 func_1BB080(void);
void set_rgb_palette_entry_and_publish_opaque_color(s32 a);
void pause_ADXT_channel_and_set_engine_pause_flag_candidate(s32 n);
void flSndAllStop(void);
void func_1B90E0(void);
void func_1B82A0(s32 a);
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void);
void func_006ABD70(u8 room, s32 a, s32 b, s32 c);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void func_00345480(void);
void flCompact(void);
s32 start_float_overlay_fall_with_session_shifted_duration_candidate(s16 frames, u32 color);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
void AdxDelete__Fv(void);
void func_006ABBA0(void);
void select_font_six_then_reset_text_render_workspace_and_register_draw_callback(void);

/* REWRITE | 111 words off (140 vs 128) | confidence high | next: the original tests the phase with a jump table and gives case 5 and 6 the same increment as two separate stores.
   Eight-phase room change: fade out and start the sound level ramps, wait for the fade, stop sound and tear down the old room, switch to the
   destination room, reload the scene, finish loading, then fade back in and return to normal play. */
void sequence_eight_phase_scenario_room_destination_resource_transition_candidate_005CF3D0(void) {
    switch (*(s8 *)0x4912A1) {
    case 0:
        clear_resident_text_queue_work_only_candidate();
        zero_scene_auxiliary_sixteen_record_pool_and_two_pointer_banks_candidate();
        start_float_overlay_rise_with_session_shifted_duration_candidate(0x20, 0xFF000000);
        D_0048BF60.step++;
        configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
        configure_stream_channel_level_ramp_candidate(0, 0, 0xA);
    case 1:
        if (func_1BB080() != 0) {
            set_rgb_palette_entry_and_publish_opaque_color(0);
            D_0048BF60.step++;
            *(s8 *)0x3137B2 = 1;
        }
        break;
    case 2:
        pause_ADXT_channel_and_set_engine_pause_flag_candidate(0);
        pause_ADXT_channel_and_set_engine_pause_flag_candidate(0);
        flSndAllStop();
        func_1B90E0();
        func_1B82A0(0);
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        *(u16 *)0x3137BA = *(u16 *)0x3137C0;
        *(u16 *)0x3137BC = *(u16 *)0x3137C2;
        *(s16 *)0x3137BE = D_0048AEB0[*(u16 *)0x3137C2];
        D_0048BF60.step++;
        break;
    case 3:
        func_006ABD70(*(u16 *)0x3137BC, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
        D_0048BF60.step++;
        break;
    case 4:
        finalize_room_loading_and_recreate_actor_resource_instances_candidate();
        func_00345480();
        flCompact();
        D_0048BF60.step++;
        *(s8 *)0x3137B2 = 0;
        break;
    case 5:
        D_0048BF60.step++;
    case 6:
        D_0048BF60.step++;
        break;
    case 7:
        func_1B82A0(1);
        start_float_overlay_fall_with_session_shifted_duration_candidate(0x78, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        *(s8 *)0x3137B8 = 0;
        AdxDelete__Fv();
        func_006ABBA0();
        select_font_six_then_reset_text_render_workspace_and_register_draw_callback();
        break;
    }
}

/* REWRITE | 20 words off (44 vs 44) | confidence high | next: the original keeps both float arguments in f12 and f13 through the clamp and converts with a raw cvt.w.s.
   Works out a positive counter from half of an integer input plus a float scale (divided by ten, clamped to 1 to 100) times twice the negated modifier;
   never returns less than 1. */
s32 derive_positive_counter(s32 input, f32 scale, f32 modifier) {
    f32 factor = scale / 10.0f;
    s16 half;
    s16 adjust;
    s16 sum;

    if (factor < 1.0f) {
        factor = 1.0f;
    }
    if (!(factor <= 100.0f)) {
        factor = 100.0f;
    }
    half = (s16)input / 2;
    adjust = (s32)(2.0f * factor * -modifier);
    sum = adjust + half;
    if (sum <= 0) {
        return 1;
    }
    return sum;
}

extern f32 D_006D58F0[][6];
s32 Player_GetHealthLevel(u8 player);
void serialize_actor_state_message_candidate(ActorM *a, s32 flag);

/* REWRITE | 27 words off (88 vs 94) | confidence high | next: the original tests the 120 and 130 bounds in a compare chain that ends at the same two stores; write the 120 test first.
   For an actor in step 2 of its action: with the chance table active (byte 0xBB4), rolls against the chance for its health level (or levels 4 and 5 by flags)
   and goes to phase 3 or 4; otherwise, inside the frame window 120 to 130 with flag 0x20 set, goes to phase 3 (or 4 below 120) and sends its state.
   Returns 1 when it sent the state. */
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window(ActorM *a) {
    s32 level;

    if (a->act[2] != 2) {
        return 0;
    }
    if (a->unkBB4 != 0) {
        if (a->unkBB8 & 1) {
            level = 4;
        } else if (a->unkBB8 & 2) {
            level = 5;
        } else {
            level = Player_GetHealthLevel(a->kind);
        }
        if ((f32)(func_001ADEF0(1) % 100) < D_006D58F0[a->unkBB1][level]) {
            a->act[2] = 3;
        } else {
            a->act[2] = 4;
        }
        return 0;
    }
    if (a->unk1E4 < 130.0f && (a->unkF88 & 0x20)) {
        if (a->unk1E4 < 120.0f) {
            a->act[2] = 4;
        } else {
            a->act[2] = 3;
        }
        serialize_actor_state_message_candidate(a, 1);
        return 1;
    }
    return 0;
}

/* The part of a followed actor the child effect reads: its kind byte and position. */
typedef struct EffectFollowed {
    u8 pad00[2];
    u8 type; /* 0x02 */
    u8 kind; /* 0x03 */
    u8 pad04[0x38 - 0x4];
    f32 pos[3]; /* 0x38 */
    u8 pad44[0x1F0 - 0x44];
    f32 unk1F0[3]; /* 0x1F0: the point the child follows */
} EffectFollowed;

void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(EffectFollowed *t, s32 id, f32 *pos);
void request_class_one_actor_sound_in_bank_thirteen_candidate(EffectFollowed *t, s32 id);
void attenuate_spatial_sound_then_request_or_change_candidate(s32 a, s32 b, s32 c, f32 *pos, s32 e, s32 f, s32 g);
s8 sample_child_transform_into_matrix_work_candidate(EffectChild *e, s32 part, s16 id);
void delay_effect_sampling_and_fire_variant_specific_parent_sound_once(EffectChild *e);

/* REWRITE | 16 words off (48 vs 49) | confidence high | next: the original reads the owner pointer into a1 first and keeps the task in s0; the stores of the variant and the sound id are in separate branches.
   Task of a child effect: on its first frame picks its variant and sound (by the followed actor's type) and shortens its life counters, ends when it has no owner,
   then follows the owner's point 0x1F0 and runs the delayed sampling and sound routine. */
void follow_owner_point_1f0_and_initialize_class_dependent_effect_sound_once(EffectChild *e) {
    EffectFollowed *owner = e->owner;
    EffectFollowed *followed;

    if (e->initialised == 0) {
        if (owner == NULL) {
            release_render_work_child_matrix_records_candidate(e);
            func_00620530(e);
            return;
        }
        e->initialised = 1;
        followed = e->target;
        if (followed->type == 0) {
            e->variant = 1;
            e->soundId = 4;
        } else {
            e->variant = 3;
            e->soundId = 7;
        }
        e->soundDelay = 0x18;
        e->unkE -= 2;
        e->unk10 += 2;
    }
    e->followPos[0] = owner->unk1F0[0];
    e->followPos[1] = owner->unk1F0[1];
    e->followPos[2] = owner->unk1F0[2];
    delay_effect_sampling_and_fire_variant_specific_parent_sound_once(e);
}

/* REWRITE | 62 words off (96 vs 100) | confidence high | next: the original writes the fall-through from the delay phase into the sound phase as a jump into the second test.
   Child effect update: counts its delay down (hidden until it ends), then after the sound delay plays the variant's sound once, ends when its life
   counter drops below zero, and otherwise samples each part's transform into the matrix work and ages its counters. */
void delay_effect_sampling_and_fire_variant_specific_parent_sound_once(EffectChild *e) {
    EffectFollowed *target;
    s32 i;

    if (e->started == 0) {
        e->delay--;
        if (e->delay >= 0) {
            e->visible = 0;
            return;
        }
        e->visible = 1;
        e->started = 1;
        e->sounded = 0;
    }
    if (e->sounded == 0) {
        e->soundDelay--;
        if (e->soundDelay < 0) {
            switch (e->variant) {
            case 0:
                break;
            case 1:
                target = e->target;
                attenuate_spatial_sound_then_request_or_change_candidate(target->kind + 8, e->soundId, target->kind, target->pos, 1, 0, 0);
                break;
            case 2:
                request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(e->target, e->soundId, e->pos);
                break;
            case 3:
                request_class_one_actor_sound_in_bank_thirteen_candidate(e->target, e->soundId);
                break;
            }
            e->sounded = 1;
        }
    }
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    for (i = 0; i < e->count; i++) {
        e->unkF4[i] = sample_child_transform_into_matrix_work_candidate(e, e->unk134[i], e->unk114[i]);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

/* A capsule collision shape (File 2 layout): two end points, a radius and the unit direction between them. */
typedef struct CapsuleShape {
    f32 start[3]; /* 0x00 */
    f32 end[3]; /* 0x0C */
    f32 radius; /* 0x18 */
    f32 axis[3]; /* 0x1C */
} CapsuleShape;

f32 flAbs(f32 x);

/* REWRITE | 51 words off (143 vs 142) | confidence high | next: the original keeps the sum of radii in f21 and the distance in f20 across the vector calls, and negates the axis one component at a time.
   Tests a sphere against a capsule: finds the closest point of the capsule's axis to the sphere's centre (the side wall, or one of the two end caps) and,
   when they overlap, writes the vector that pushes the sphere out and returns 1. */
s32 resolve_capsule_against_sphere_center_using_segment_projection_candidate(CapsuleShape *capsule, const f32 *center, f32 *out, f32 radius) {
    f32 axis[3];
    f32 toCenter[3];
    f32 side[3];
    f32 normal[3];
    f32 foot[3];
    f32 reach;
    f32 distance;
    f32 length;
    f32 push;

    axis[0] = capsule->axis[0];
    axis[1] = capsule->axis[1];
    axis[2] = capsule->axis[2];
    func_00340560(toCenter, capsule->start, center);
    flvecOuterProduct(side, axis, toCenter);
    flvecOuterProduct(normal, axis, side);
    flvecNormalize(normal);
    reach = capsule->radius + radius;
    distance = flvecInnerProduct(normal, toCenter);
    if (!(flAbs(distance) <= reach)) {
        return 0;
    }
    func_003405D0(side, normal, distance);
    func_003404F0(foot, center, side);
    func_00340560(toCenter, foot, capsule->start);
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        func_00340560(toCenter, capsule->start, center);
        length = flvecCalcLength(toCenter);
        if (!(length <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        func_003405D0(out, toCenter, reach - length);
        return 1;
    }
    func_00340560(toCenter, foot, capsule->end);
    axis[0] = -axis[0];
    axis[1] = -axis[1];
    axis[2] = -axis[2];
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        func_00340560(toCenter, capsule->end, center);
        length = flvecCalcLength(toCenter);
        if (!(length <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        func_003405D0(out, toCenter, reach - length);
        return 1;
    }
    push = reach - distance;
    if (distance < 0.0f) {
        push = -reach - distance;
    }
    func_003405D0(out, normal, push);
    return 1;
}

extern f32 D_006E5820[8];
extern f32 D_006E5840[4];
extern f32 D_006E5850[4];

/* A room object as the quad builder reads it (File 2 layout), named by offset. */
typedef struct RoomObjView {
    s8 active; /* 0x00 */
    u8 pad01[0x14 - 0x1];
    u16 unk14; /* 0x14: quarter turns of its yaw */
    u8 pad16[0x1D - 0x16];
    s8 unk1D; /* 0x1D: width in cells */
    u8 pad1E;
    s8 unk1F; /* 0x1F: depth in cells */
} RoomObjView;

void RoomObj_GetPos(f32 *out, RoomObjView *obj);

/* OTHER | 74 words off (144 vs 136) | confidence medium | next: the original uses the EE multiply-add (adda.s / madd.s) for the ten-times terms; the C form has the same value but not the same rounding of the product.
   Builds the two offset quads (four corners each, as integer x and z pairs) around a room grid object: the corner offsets are scaled by the object's
   size in 50-unit cells, turned by its yaw and added to its position plus the offset tables. */
void build_room_grid_object_pair_of_offset_quads_candidate(RoomObjView *obj, s32 (*quadA)[2], s32 (*quadB)[2]) {
    f32 corner[8];
    f32 tableC[4];
    f32 tableB[4];
    f32 pos[3];
    f32 offset[3];
    f32 mat[16];
    f32 scaleX;
    f32 scaleZ;
    s32 i;

    for (i = 0; i < 8; i++) {
        corner[i] = D_006E5820[i];
    }
    for (i = 0; i < 4; i++) {
        tableC[i] = D_006E5840[i];
        tableB[i] = D_006E5850[i];
    }
    if (obj == NULL) {
        return;
    }
    if (obj->active == 0) {
        return;
    }
    scaleX = 50.0f * (f32)obj->unk1D;
    scaleZ = 50.0f * (f32)obj->unk1F;
    RoomObj_GetPos(pos, obj);
    for (i = 0; i < 4; i++) {
        func_00340310(0, obj->unk14 << 14, 0, mat);
        offset[0] = scaleX * corner[i * 2];
        offset[1] = 0.0f;
        offset[2] = scaleZ * corner[i * 2 + 1];
        flvecApplyMat33_2(offset, mat);
        quadA[i][0] = pos[0] + offset[0] + 10.0f * corner[i * 2];
        quadA[i][1] = pos[2] + offset[2] + tableC[i];
        quadB[i][0] = pos[0] + offset[0] + tableB[i];
        quadB[i][1] = pos[2] + offset[2] + 10.0f * corner[i * 2 + 1];
    }
}

void request_actor_sound_on_primary_animation_frame_crossing_candidate(f32 step, s32 frame, ActorM *a, s32 sound, s32 range);

/* REWRITE | 55 words off (171 vs 170) | confidence high | next: the original passes the speed through f12 for the first call and a saved copy (f20) for the later ones; keep the calls in the written order.
   Asks for the sounds of the primary motion of a 0x61C3E0-kind actor: for each motion id, a list of (frame, sound, random range) crossings. */
void dispatch_actor_61c3e0_motion_primary_track_sound_crossings_candidate(ActorM *a, f32 step) {
    switch (a->unk1F2) {
    case 0x64:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x32, a, 8, 2);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0xB4, a, 8, 2);
        break;
    case 0xFA:
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x10, a, 0xC, 0);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 5, 0);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x28, a, 0xA, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x2E, a, 0xA, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x38, a, 0xA, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x44, a, 0xA, 0);
        break;
    case 0xFE:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0xA, a, 0xA, 0);
        break;
    case 0x131:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 2, a, 4, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x12, a, 4, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x20, a, 4, 0);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 7, 0);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 8, a, 0, 3);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x1C, a, 0, 3);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x32, a, 0, 3);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x9E, a, 4, 0);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x10, a, 0xC, 0);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x32, a, 0xD, 0);
        break;
    case 0x160:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x20, a, 0xC, 0);
        break;
    }
}

/* REWRITE | 47 words off (126 vs 131) | confidence medium | next: as the first dispatcher; the shared range constant 2 is loaded once before the compare chain.
   Asks for the sounds of the secondary motion of a 0x61C3E0-kind actor: for each motion id, a list of (frame, sound, random range) crossings. */
void dispatch_actor_61c3e0_secondary_motion_sound_crossings_candidate(ActorM *a, f32 step) {
    switch (a->unk1F2) {
    case 0x6E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 0, 2);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x16, a, 0, 2);
        break;
    case 0x6F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 6, a, 0, 2);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x10, a, 0, 2);
        break;
    case 0xC8:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 8, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x10, a, 0xA, 0);
        break;
    case 0xCA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x4E, a, 0xB, 4);
        break;
    case 0xCB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 6, a, 2, 2);
        break;
    case 0x130:
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 6, a, 7, 2);
        break;
    case 0x133:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 5, 2);
        break;
    case 0x134:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0xE, a, 4, 2);
        break;
    case 0x135:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x16, a, 4, 2);
        break;
    case 0x136:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 5, 2);
        break;
    }
}

/* REWRITE | 16 words off (189 vs 189) | confidence medium | next: as the first dispatcher.
   Asks for the sounds of the primary motion of an actor for fourteen motion ids, as a list of (frame, sound, random range) crossings per id. */
void request_sound_crossings_for_fourteen_primary_clip_ids_candidate(ActorM *a, f32 step) {
    switch (a->unk1F2) {
    case 0x69:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 6, a, 8, 2);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x2C, a, 8, 0);
        break;
    case 0x96:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x21, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x3E, a, 1, 0);
        break;
    case 0x97:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0xE, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x1C, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x26, a, 2, 0);
        break;
    case 0xFA:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 0, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x18, a, 0, 0);
        break;
    case 0xFB:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 0, 0);
        break;
    case 0xFC:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 0, 0);
        break;
    case 0xFD:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0xA, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x26, a, 1, 0);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0, a, 6, 0);
        break;
    case 0x130:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 2, a, 4, 0);
        break;
    case 0x132:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x26, a, 0, 0);
        break;
    case 0x15E:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 2, a, 0xA, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 6, a, 0xC, 0);
        break;
    case 0x15F:
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 4, a, 1, 0);
        request_actor_sound_on_primary_animation_frame_crossing_candidate(step, 0x1E, a, 1, 0);
        break;
    }
}

#endif
