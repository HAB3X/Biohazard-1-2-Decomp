/* GAME.BIN (File 1 only): the first phase bodies of the phase dispatchers (third pass: motion starts with positions and routes) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
u16 func_001ADEF0(s32 n);

/* The actor's walk to a destination: its position, the next point on the way and the destination. */
typedef struct {
    u8 pad0[0x38];
    Vec3 pos;
    u8 pad1[0xC44 - 0x44];
    Vec3 next;
    u8 pad2[0xC9B - 0xC50];
    s8 node;
    u8 pad3[0xD6C - 0xC9C];
    Vec3 goal;
} DestView;

s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
void spawn_effect54_with_optional_local_vector_candidate(u8 *pos, Vec3 *v);
void construct_actor_surface_tagged_orange_primary_light_with_ungated_curve_callback_candidate(Thing *t, f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void request_bank_one_sound_with_optional_position_and_zero_owner_candidate(f32 *pos, s32 id);
void func_006CCC10(Thing *t, s32 a, s32 b);

void func_00667B90(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (FIELD(t, u8, 0xC37) != 0) {
        func_00678E60(t, 0xC, 0);
    } else {
        func_00678E60(t, 0xB, 0);
    }
    activate_actor_animation_track_banks(t);
}

void func_00667D90(Thing *t) {
    DestView *v = (DestView *)t;
    s32 hit;
    Vec3 a;
    Vec3 b;

    t->act[2]++;
    a = v->pos;
    b = v->goal;
    a.y += 20.0f;
    b.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&a.x, &b.x, 0x20FFFF, 0, &hit) == 1) {
        v->node = Nav_NextPoint(&v->next, &v->goal, &v->pos);
    } else {
        v->next = v->goal;
    }
    if (FIELD(t, u8, 0xC37) != 0) {
        func_00678E60(t, 0xE, 0);
    } else {
        func_00678E60(t, 0xD, 0);
    }
    activate_actor_animation_track_banks(t);
}

void func_006CCA40(Thing *t) {
    Vec3 v;
    s8 odd;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = 0x5A;
        FIELD(t, s16, 0xC) = 0xA;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        spawn_effect54_with_optional_local_vector_candidate(&FIELD(t, u8, 0x50), &v);
        construct_actor_surface_tagged_orange_primary_light_with_ungated_curve_callback_candidate(t, &t->pos[0]);
        odd = func_001ADEF0(1) & 1;
        request_bank_one_sound_with_optional_position_and_zero_owner_candidate(&t->pos[0], odd ? 0x19 : 0x18);
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->unkE = 0;
        }
        if (--FIELD(t, s16, 0xC) <= 0) {
            t->act[2]++;
            FIELD(t, u8, 0xB1E) = 0;
            FIELD(t, u8, 0x115) &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x6F, 1);
        }
        break;
    case 2:
        if (--t->unkE <= 0) {
            FIELD(t, u8, 0x115) |= 1;
            func_006CCC10(t, 1, 0);
        }
        break;
    }
}
