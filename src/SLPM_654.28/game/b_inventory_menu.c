/* GAME.BIN (File 1 only): the inventory menu: cursor moves, the two confirm handlers, the state machine that picks up an item, and the snapshot restore */

#include "uiscreen.h"
#include "object.h"

extern DrawObjFull D_00476DD0[];
extern u8 D_0048BF7D[];
extern u8 D_00389740[];
extern u8 D_00389741[];
extern u8 D_00389743[];
extern u8 D_00389745[];
extern u8 D_0030659C[];
extern u8 D_00720B8C[];
extern u16 D_00723EA0[];

void func_006AE930(void);
void func_006AEA40(s32 a, u8 *b, u8 c, s32 d, s32 e);
void request_bank_zero_sound_event_two(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
s32 func_006AFA90(DrawObjFull *o, s32 a);
s32 move_bounded_byte_cursor(UiScreen *s, u8 *cur, s32 limit);

typedef struct {
    u8 unk0;
    u8 item;
    u16 id;
} Choice;

/* The records of a table with a 0x3C stride; the first byte tells whether one is in use. */
typedef struct {
    s8 used;
    u8 pad[0x3B];
} Slot3C;

/* A saved snapshot to copy back into D_00720990's table, the 0x80-byte table at D_007209A8 and the position records. */
typedef struct {
    u32 len;
    void *src0;
    void *src1;
    void *src2;
} Restore;

extern s8 D_00723F94[];
extern Slot3C D_003967D0[];
extern u8 D_00389744[];
extern void *D_00720990[];
extern void *D_007209A8[];
extern u8 D_00724030[];

void *memcpy(void *dst, const void *src, u32 n);
void route_or_apply_selected_actor_resource_notification_and_peer_cache();
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void clear_scene_text_counter_and_first_byte_candidate(void);
void func_006AD3A0(void *p, s32 a);
void configure_actor_ui_text(void *p);

/* Returns v. */
static inline u32 U8Val(u8 v) {
    return v;
}

s32 func_006AF7A0(UiScreen *scr, Choice *c) {
    DrawObjFull *o = &D_00476DD0[D_0048BF7D[0]];

    switch (D_00389745[0]) {
    case 0:
        o->unkC7A = c->item;
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->unkC7A);
        D_0023BFBC->unk310D = 1;
        o->unkC = D_0030659C[0] ? 0x258 : 0x4B0;
        D_00389741[0] = D_0023BFBC->sel;
        D_00389745[0]++;
        D_00389743[0] = 0;
        break;
    case 1:
        D_00389741[0] = D_0023BFBC->sel;
        if (o->unkB34 != 0 && o->unkB35 != o->unkDA7) {
            o->unkB34 = 0;
        }
        if (o->unkB34 == 1) {
            D_00389745[0]++;
        }
        if (--o->unkC != 0) {
            if (o->unkB34 != 2) {
                break;
            }
        }
        return 0;
    case 2:
        D_00389741[0] = D_0023BFBC->sel;
        if (func_006AFA90(o, 0) == 1) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        D_00389743[0] = D_00389740[0];
        if (D_00723EA0[0] & 0x20) {
            D_0023BFBC->sel = D_0048BF7D[0];
            D_0023BFBC->cursor = 0;
            D_00389740[0] = 0;
            D_00720B8C[0] = 0;
            D_00389745[0]++;
        }
        break;
    case 3:
        if (move_bounded_byte_cursor(scr, &D_0023BFBC->cursor, D_0023BFBC->unk3109[D_0023BFBC->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        /* match: the original reads the player number before the cursor; the inline makes the call load it first. */
        func_006AEA40(D_0023BFBC->cursor, &D_0023BFBC->cursor, U8Val(D_0023BFBC->sel), 0, 0);
        D_00720B8C[0] = D_0023BFBC->cursor;
        D_00389740[0] = D_0023BFBC->cursor;
        if (D_00723EA0[0] & 0x20) {
            func_006AFA90(o, 1);
            D_0023BFBC->unk310D = 0;
            if (o->unkD92 != 0) {
                serialize_actor_state_message_candidate(o, 7);
                o->unkD92 = 0;
            }
            return 0;
        }
        if (D_00723EA0[0] & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->unkC7A);
            D_0023BFBC->unk310D = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* Handles the item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0 on
   cancel and 1 otherwise. */
s32 handle_inventory_item_confirm_or_cancel(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (D_003967D0[c->item].used != 0) {
            route_or_apply_selected_actor_resource_notification_and_peer_cache(D_0048BF7D[0], D_0023BFBC->sel, c->id, c->item, 0);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        if (D_003967D0[c->item].used != 0) {
            func_006AD3A0(&D_00476DD0[D_0023BFBC->sel], 0);
            configure_actor_ui_text(&D_00476DD0[D_0048BF7D[0]]);
        }
        func_006AE930();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    }
    return 1;
}

/* Handles the second item confirmation screen: confirm applies the item and closes it, cancel closes it; returns 0
   on cancel and 1 otherwise. */
s32 handle_inventory_alternate_confirm(UiScreen *scr, Choice *c) {
    D_00723F94[0] = 1;
    if (scr->pad & 0x20) {
        if (D_003967D0[c->item].used != 0) {
            route_or_apply_selected_actor_resource_notification_and_peer_cache(D_0048BF7D[0], D_0023BFBC->sel, c->id, c->item, 1);
            request_bank_zero_sound_event_zero();
        } else {
            request_bank_zero_sound_event_one();
        }
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        if (D_003967D0[c->item].used != 0) {
            func_006AD3A0(&D_00476DD0[D_0023BFBC->sel], 1);
        }
        func_006AE930();
    }
    if (scr->pad & 0x10) {
        request_bank_zero_sound_event_one();
        D_00389744[0]--;
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    }
    return 1;
}

/* Copies three blocks of inventory menu data from a record into their work areas. */
void func_006AB0C0(Restore *r) {
    memcpy(D_00720990[0], r->src0, r->len);
    memcpy(D_007209A8[0], r->src1, 0x80);
    memcpy(D_00724030, r->src2, 0x200);
}
