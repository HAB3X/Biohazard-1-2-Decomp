/* GAME.BIN, File 2: actor helpers that search, pick or probe, between 0x5C0000 and 0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"

/* Four signed step ids picked at random. */
typedef struct SignedBytes4 {
    s8 v[4];
} SignedBytes4;

extern ActorD *D_24AFAC;
extern SignedBytes4 D_249B20;
extern u8 D_00766730[];
extern u8 D_0071A030[];

u16 func_001ADEF0(s32 n);
void func_005DD730(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
void func_005E9140(ActorD *a);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(void);
s32 lookup_record_route_sequence_for_type_bank_and_selector_candidate(u8 *row);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(u8 *row, s32 seq);
void sample_first_route_point_with_unrestricted_following_node_candidate(Vec3 *out, s32 node, s8 scen);
void update_actor_record_position_from_resolved_interaction_descriptor_candidate(ActorD *a, s32 x, s32 c, s16 d);
s8 func_005DA7D0(u8 *row);
void func_005DA8D0(s32 x, s32 y);
s8 func_005DA960(u8 id, s32 t);
s32 f2_func_0068B150(u8 *area, f32 *pos);
s16 func_00346C50(const f32 *from, const f32 *to);
f32 flAbs(f32 x);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 flvecCalcLength(const f32 *v);
void func_003405D0(f32 *out, const f32 *v, f32 s);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Fills the 4 by 10 table of actor ids with 0xFF, then records the id byte of up to ten active actors from the list. */
void func_00613330(void) {
    ActorD *e = D_24AFAC;
    s8 i;
    s8 j;
    u8 n;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            D_00766730[i * 10 + j] = 0xFF;
        }
    }
    n = 0;
    for (; e != NULL; e = e->next) {
        if (e->active != 0) {
            D_00766730[n++] = e->unk6;
            if (n >= 10) {
                break;
            }
        }
    }
}

/* Remembers the current action and step, enters action 1 and picks the next step: 1 or 3 after step 2, otherwise one of
   four ids from a table. */
void pick_random_step(ActorD *a) {
    SignedBytes4 steps = D_249B20;

    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[1] == 2) {
        if (func_001ADEF0(1) & 1) {
            a->act[1] = 1;
        } else {
            a->act[1] = 3;
        }
    } else {
        a->act[1] = steps.v[func_001ADEF0(1) & 3];
    }
    func_005DD730(a);
    a->unkC54 = 1;
}

/* Remembers the current action and step, enters action 1 and picks the next one: when the room owner check fails it
   starts step 0, otherwise a random one of steps 0, 1 and 5 (5 only when the actor's byte at 0xBB2 is set). */
void func_005E8D90(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate() == 0) {
        a->act[0] = 1;
        a->act[1] = 0;
        func_005E9140(a);
        return;
    }
    if (a->unkBB2 != 0 && !(func_001ADEF0(1) & 3)) {
        a->unkBB8.byte[0] = 5;
    } else if (func_001ADEF0(1) & 3) {
        a->unkBB8.byte[0] = 1;
    } else {
        a->unkBB8.byte[0] = 0;
    }
    a->act[0] = 1;
    a->act[1] = a->unkBB8.byte[0];
    func_005E9140(a);
    a->unkC54 = 1;
}

/* Advances the actor's route record, samples the first point of the route for `node` and moves the actor there with a
   random one of eight offsets, then ends in action 5, step 1. */
void func_005E9730(ActorD *a, s8 node, s32 x) {
    Vec3 pos;
    s32 seq;

    seq = lookup_record_route_sequence_for_type_bank_and_selector_candidate(&D_0071A030[a->unkBB0 * 0x60]);
    if (seq != 0) {
        advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(&D_0071A030[a->unkBB0 * 0x60], seq);
    }
    sample_first_route_point_with_unrestricted_following_node_candidate(&pos, node, a->unk1E2);
    update_actor_record_position_from_resolved_interaction_descriptor_candidate(a, x, 0x23, func_001ADEF0(1) & 7);
    func_005E90D0(a, 5, 1);
}

/* Starts the actor's next route step: in room 4 with byte 0xBBB clear it goes to step 5 at once, otherwise the
   step comes from the actor's record through func_005DA7D0 and func_005DA960. Returns the step, or 0xFF when there
   is none. */
s32 func_005DA710(ActorD *a, s32 x) {
    s32 result = -1;
    s8 type;

    if (a->unkBB8.byte[3] == 0 && a->unk1E2 == 4) {
        func_005DA8D0(x, 5);
        return 5;
    }
    type = func_005DA7D0(&D_0071A030[a->unkBB0 * 0x60]);
    if (type > 0) {
        result = func_005DA960(a->unk1E2, type & 0xFF);
        if (result >= 0) {
            func_005DA8D0(x, result & 0xFF);
        }
    }
    return result & 0xFF;
}

/* Tells whether the actor is blocked when it moves `dist` along its direction vector at 0xC0 (the segment is tested on
   grid 0 with the 0x2FFFF mask); false for no distance or a zero vector. */
s32 func_005DEE60(ActorD *a, f32 dist) {
    Vec3 end;
    s32 hit;
    f32 len;

    if (dist == 0.0f) {
        return 0;
    }
    len = flvecCalcLength(a->unkC0);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0((f32 *)&end, a->unkC0, dist / len);
    func_003404F0((f32 *)&end, (f32 *)&end, a->pos);
    return Coll_IsBlockedOnGrid0(a->pos, (f32 *)&end, 0x2FFFF, 0, &hit) != 0;
}

/* Asks func_0068B150 about the point 100 units ahead of the actor (its yaw rounded to a quarter turn) on the map
   area at 0xCC0, and returns whether it says yes. */
s32 func_0063DF80(ActorD *a) {
    f32 p[3];

    p[0] = a->unkABC[0];
    p[1] = a->pos[1];
    p[2] = a->unkABC[2];
    switch (((a->rot[1] + 0x2000) & 0xC000) >> 14) {
    case 0:
        p[2] += 100.0f;
        break;
    case 1:
        p[0] += 100.0f;
        break;
    case 2:
        p[2] -= 100.0f;
        break;
    case 3:
        p[0] -= 100.0f;
        break;
    }
    return f2_func_0068B150(&a->unkCC0, p) != 0;
}

/* Returns the signed 16-bit angle from the actor's yaw to the direction of `target` (0 without a target). */
s16 func_005EB980(ActorD *a, void *target) {
    if (target == NULL) {
        return 0;
    }
    return func_00346C50(a->pos, (f32 *)((u8 *)target + 0x38)) - a->rot[1];
}

/* Looks at the direction from the origin to the point at 0x530: when `range` is non-zero and the actor's yaw is
   further than that from the opposite direction, returns 0; otherwise stores a point `dist` away from the position at
   0x524 along that direction, at the actor's height, and the opposite yaw (0xABC and 0xAC8) and returns 1. */
s32 func_0063ACA0(ActorD *a, s16 range, f32 dist) {
    f32 origin[3];
    s16 ang;

    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    ang = func_00346C50(origin, a->unk530);
    if (range != 0) {
        if (!(flAbs((s16)(a->rot[1] - (ang + 0x7FFF + 1))) <= range)) {
            return 0;
        }
    }
    a->unkABC[0] = a->unk524 + dist * func_003400C0(ang);
    a->unkABC[2] = a->unk52C + dist * func_00340100(ang);
    a->unkABC[1] = a->pos[1];
    a->unkAC8 = ang + 0x7FFF + 1;
    return 1;
}
