/* GAME.BIN: actor state routines shared by both games (terminal state, probes and turns). */

#include "common.h"
#include "ver.h"
#include "object.h"

/* The members of an oscillating-turn actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x10];
    s16 timer;
    u8 pad12[0x9A - 0x12];
    s16 bias;
    u8 pad9C[VER(0xC37, 0xC55) - 0x9C];
    u8 swing;
} TurnView;

static inline s32 IdS32(s32 v) {
    return v;
}

extern u8 D_0023BF7C;

void Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 is_locally_controlled_actor(DrawObjFull *o);
void request_room_owner_by_session_mode(s32 id);
s16 S16_ClampAbs(s16 v, s16 limit);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(DrawObjFull *o, s32 kind);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

/* Publishes the local actor's terminal state to the network: briefly marks it as in room 0 and in action 1/0x30, sends the full state and any dropped item, then restores the saved status, action and room. */
void publish_terminal_state(DrawObjFull *o) {
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;
    s32 status;
    u16 room;

    if (is_locally_controlled_actor(o) != 0) {
        o->unkBA0 |= VER(4, 0x200);
        o->unkBA4 |= 0x20000000;
        request_room_owner_by_session_mode(o->kind);
        status = o->unkBA0;
        act0 = o->act[0];
        act1 = o->act[1];
        act2 = o->act[2];
        act3 = o->act[3];
        room = o->unk1E2;
        o->unk1E2 = 0;
        o->act[0] = 1;
        o->act[1] = 0x30;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 1);
        o->unkD92 = 0;
        Char_DropHeldItems(o, 0);
        if (o->unkD92 != 0) {
            send_local_player_actor_full_or_auxiliary_state_event_candidate(o, 7);
            o->unkD92 = 0;
        }
        o->unkBA0 = status;
        o->act[0] = act0;
        o->act[1] = act1;
        o->act[2] = act2;
        o->act[3] = act3;
        o->unk1E2 = room;
    }
}

/* Traces a segment of the given reach from the actor at a yaw offset from its heading; on a hit copies the hit normal and point out and returns 1. */
s32 probe_along_yaw_offset(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->unk92 + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, to, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Same probe as probe_along_yaw_offset, but a hit whose kind has bit 2 set is ignored. */
s32 probe_along_yaw_offset_solid(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    s16 yaw;

    yaw = o->unk92 + yawOffset;
    to[0] = reach * func_3400C0(yaw);
    to[2] = reach * func_340100(yaw);
    to[1] = 0;
    func_3404F0(to, to, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, to, hit, normal, 0x20FFFF, 0, &kind) != 0 && !(kind & 2)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Turns the actor towards a target yaw with a bias that swings back and forth every 120 / frame-factor frames; each frame's turn is clamped to a step that scales with the limit. */
void update_swinging_turn(DrawObjFull *o, s32 yaw, s32 limit) {
    TurnView *v = (TurnView *)o;
    s16 step;
    s16 target;
    s32 count;

    step = (s16)limit / 120 * D_0023BF7C - 1;
    count = v->timer - 1;
    v->timer = count;
    if ((s16)count < 0) {
        v->swing ^= 1;
        v->timer = 120 / D_0023BF7C;
    }
    /* match: the heading is read through an identity inline so it is loaded after the yaw offset. */
    target = (s16)yaw + IdS32(o->unk92);
    v->bias += (v->swing & 1) ? step : -step;
    o->unk92 += S16_ClampAbs(target + v->bias - o->unk92, step);
}
