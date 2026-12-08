/* GAME.BIN: script ops and small functions of the item message window and the actors. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

extern u8 D_0023BDF8[4];
extern s16 D_006DF5F0[];
extern s16 D_006DF5F6[];
extern s16 D_0048B5B0[][0x80];
typedef struct {
    s32 a;
    s32 b;
} LightPair;
extern LightPair D_0035FE60[32];

void request_or_release_timed_claim_slot_using_local_session_owner(u32 i, u8 take, u32 value);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
void *ItemPlace_PutBack(s32 place, s32 a);

/* Frees one of the four actor attachment slots when the index is valid. */
void release_auxiliary_actor_attachment_slot(u8 i) {
    if (i != 0xFF && i < 4) {
        D_0023BDF8[i] = 0;
    }
}

/* Tells whether the actor's current motion is one of two reaction motions. */
s32 test_primary_motion_matches_two_owned(u8 *o) {
    u16 id = FIELD(o, u16, 0x1F2);

    if (D_006DF5F0[0] == id) {
        return 1;
    }
    return D_006DF5F6[0] == id;
}

/* Script command: requests or releases a timed claim slot for the local session owner. */
s32 script_op_three_argument_message_adapter(u32 *args) {
    request_or_release_timed_claim_slot_using_local_session_owner(*(u32 *)args, *((u8 *)args + 4), *(s32 *)((u8 *)args + 8));
    return 0;
}

/* Script command: sets one bit of the global mask. */
s32 script_op_set_global_mask_bit_4b9d0c(u32 *args) {
    D_0048AE9C[0] |= 1 << args[0];
    return 0;
}

/* Script command: clears one bit of the global mask. */
s32 script_op_clear_global_mask_bit_4b9d0c(u32 *args) {
    D_0048AE9C[0] &= ~(1 << args[0]);
    return 0;
}

/* Script command: shows a text message for 60 frames. */
s32 script_op_halfword_adapter_570120(u16 *args) {
    request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(args[0], 0x3C, 1);
    return 0;
}

/* Script command: stores a halfword in the banked table. */
s32 script_op_store_banked_halfword_4ba420(u32 *args) {
    D_0048B5B0[args[0]][args[1]] = args[2];
    return 0;
}

/* Script command: puts an item back in its place. */
s32 script_op_resource_two_halfword_adapter(s16 *args) {
    ItemPlace_PutBack(args[0], FIELD(args, s16, 4));
    return 0;
}

/* Clears the 32 start and end light records of the cutscene. */
void clear_thirty_two_cutscene_light_start_end_record_pairs(void) {
    s32 i;
    LightPair *p;

    for (i = 0; i < 0x20; i++) {
        p = &D_0035FE60[i];
        p->a = 0;
        p->b = 0;
    }
}

/* The item message window's background (its picture scrolls by scroll, a 0x200 wide wrap). */
typedef struct {
    u8 unk0[0x78];
    s32 scroll;     /* 0x78 */
} ItemMsgBg;

/* Scrolls the item message background by 16 and wraps it at 0x200. */
void advance_item_message_background_uv(ItemMsgBg *o) {
    o->scroll += 0x10;
    if (o->scroll > 0x200) {
        o->scroll -= 0x200;
    }
}

/* Puts the actor in action 7 or 4 (0xB in File 2) by its definition. */
void enter_actor_6f18a0_primary_four_or_seven(Thing *t) {
    if (t->def != 0) {
        t->act[0] = 7;
    } else {
        t->act[0] = VER(4, 0xB);
    }
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
}
