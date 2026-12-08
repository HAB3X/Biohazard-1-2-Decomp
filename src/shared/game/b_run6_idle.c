/* GAME.BIN: room entity unregister, idle actor waits and a slot allocator */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    u8 used;
    u8 kind;
    u8 pad2[2];
    s16 id;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} RoomEntity;

extern RoomEntity D_0070F9F8[0x40];

typedef struct {
    u8 pad0[1];
    s8 mode;
    u8 pad2[6];
    s8 action;
    s8 step;
    s8 sub;
    s8 flag;
    u8 padC[2];
    s16 timer;
    u8 pad10[0xBA0 - 0x10];
    s32 bits;
    u8 padBA4[0xFB7 - 0xBA4];
    u8 pending;
    s8 pendingB;
    u8 padFB9[0xFD2 - 0xFB9];
    u8 phase;
} IdleView;

u16 func_001ADEF0(s32 n);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);

extern s16 D_0023AFF0[4];
extern u8 D_0023BF7C;

void func_006BBF30(Thing *t, s32 motion);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Removes the first room entity with the given kind and id from the registry. */
void unregister_first_room_entity_matching(s32 kind, s64 id) {
    s32 i;
    s32 found;
    RoomEntity *e;

    found = 0;
    i = 0;
    e = D_0070F9F8;
    while (i < 0x40) {
        if (e->used != 0 && e->kind == (u8)kind && e->id == (s16)id) {
            found = 1;
            break;
        }
        i++;
        e++;
    }
    if (found != 0) {
        e->used = 0;
        e->kind = 0;
        e->id = 0;
        e->unk16 = 0;
        e->unk14 = 0;
        e->unk12 = 0;
        e->unk10 = 0;
    }
}

s32 enter_idle_action_with_random_timer_when_global_640640_disallows_candidate(Thing *t) {
    IdleView *v = (IdleView *)t;

    if (!(test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) & 0xFF)) {
        v->action = 1;
        v->step = 0;
        v->sub = 0;
        v->flag = 0;
        v->timer = D_0023AFF0[func_001ADEF0(1) & 3];
        v->timer = v->timer / D_0023BF7C;
        return 1;
    }
    return 0;
}

void func_006BB450(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, s8, VER(0xB1E, 0xB36)) = 0;
        t->parts[33] &= 0xFE;
        t->unkE = 0;
        func_006BBF30(t, func_001ADEF0(1) % 3);
        activate_actor_animation_track_banks(t);
    }
}
