/* GAME.BIN: small functions of the actors, the script ops and the room grid objects: a few stores, one test or one call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

typedef struct { s8 unk0; u8 unk1[0x1D]; u8 unk1E; u8 unk1F[0x3C - 0x1F]; } RoomExtraSlot;
extern RoomExtraSlot D_00395720[32];

int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 n);

/* Clears an active room grid slot's secondary direction claim. */
void clear_room_grid_object_secondary(u8 slot) {
    RoomExtraSlot *s = &D_00395720[slot & 0x1F];

    if (s->unk0 != 0) {
        s->unk1E = 0;
    }
}

/* In an online session, sends the actor's current action record. */
void forward_actor_6f18a0_transition_code(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
    }
}

/* Hides the actor and sets the flags that make it restore its state later. */
void hide_actor_6c_and_set_restore_flags(u8 *o) {
    FIELD(o, u8, 0x1) = 0;
    FIELD(o, s16, 0x54A) = 0x1F;
    FIELD(o, u8, 0x32) = 0xFF;
    FIELD(o, u8, 0xBA5) = 1;
    FIELD(o, u32, 0xC94) |= 0x201;
    FIELD(o, u32, 0xC94) |= 0x8;
}

/* Clears 0x174 bytes of an object and marks it as in use. */
void func_006AE3D0(u8 *o) {
    memset(o, 0, 0x174);
    FIELD(o, u8, 4) = 1;
}
