/* GAME.BIN (File 2): small helpers of the characters' motions and the enemy set table. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
void flmatInit(f32 *m);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_0057CC60(DrawObjFull *o, s16 motion, f32 start, f32 blend);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void flmatRotY33(f32 a, f32 *m);
f32 turn65536_units_to_radians_single_wrap(u32 a);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);

/* Keeps motion id playing on o: advances it when it is already the second motion of a character in state 1, otherwise
   starts it (with a slower blend for 0x15F). */
void func_0056A560(DrawObjFull *o, s32 id) {
    f32 blend = 20.0f;

    if (o->act[0] != 1 || o->unk1F2 != id) {
        if (id == 0x15F) {
            blend = -26.0f;
        }
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, id, 0.0f, blend);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

typedef struct {
    s32 unk0;
    DrawObjFull *unk4;
    s32 unk8[0x20];
} Unk3896D0;

extern Unk3896D0 D_3896D0;
extern u8 D_0071A05A[];

/* Steps by one the counter of the current character's enemy set entry (dir 1 up, 0 down), unless it is unused (0xFF). */
void func_0058FD10(u8 dir) {
    Unk3896D0 *slots = &D_3896D0;
    u8 *counter;

    if (*(u8 *)0x491367 != 0) {
        counter = &D_0071A05A[slots->unk4->unkB98 * 0x60];
        if (*counter != 0xFF) {
            switch (dir) {
            case 0:
                (*counter)--;
                break;
            case 1:
                (*counter)++;
                break;
            }
        }
    }
}

/* The members of a callback task that func_00595390 fills in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;            /* 0x04 */
    u8 pad5[0x10 - 5];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 pad14[0x70 - 0x14];
    f32 unk70;          /* 0x70 */
} TaskArgs;

void func_005AAB90(void *task);

/* Starts the callback task that runs func_005AAB90 with the given arguments, flagging byte 0x3B31F7 while it exists. */
void func_00595390(s16 a, u8 b, f32 d, s16 c) {
    TaskArgs *task;

    *(u8 *)0x3B31F7 = 1;
    task = create_callback_task(NULL, func_005AAB90);
    if (task != NULL) {
        task->unk4 = b;
        task->unk10 = a;
        task->unk12 = c;
        task->unk70 = d;
    } else {
        *(u8 *)0x3B31F7 = 0;
    }
}

/* The two members of an effect that the link helpers set: who it follows and what it follows. */
typedef struct {
    u8 pad0[0x24];
    void *unk24;        /* 0x24 */
    void *unk28;        /* 0x28 */
} FxLinks;

u16 func_001ADEF0(s32 a);
void func_00629910(void *fx);
extern u8 D_0071F5CB[];

/* Makes a child effect (id 0x24 or 0x25 by a coin toss) at other's 0x200 offset and links it to this and other. */
void f2_func_005B3B70(void *self, DrawObjFull *other) {
    FxLinks *fx;

    if (other != NULL && self != NULL) {
        fx = (FxLinks *)create_child_render_work_and_optional_parent_matrix_candidate(NULL, (f32 *)((u8 *)other + 0x200), 0, 0x24 + (func_001ADEF0(1) & 1), 0, 0x1A193, func_00629910);
        if (fx != NULL) {
            fx->unk28 = self;
            fx->unk24 = other;
        }
    }
}

/* Makes the effect with id 0x8B at self's position, turned to other's heading, and links it to both. */
void f2_func_005B3E00(DrawObjFull *self, DrawObjFull *other) {
    Mat44 m;
    FxLinks *fx;

    flmatInit((f32 *)&m);
    flmatRotY33(turn65536_units_to_radians_single_wrap((u16)other->unk92), (f32 *)&m);
    fx = (FxLinks *)create_child_render_work_with_default_callback_tail_adapter_candidate(&m, self->unk38, D_0071F5CB[0], 0x8B, 0, 0x1A193);
    if (fx != NULL) {
        fx->unk24 = self;
        fx->unk28 = other;
    }
}

/* Starts motion id on o unless it is already the current one, which it then just advances; the blend is 20 for the
   states 5 and 6 excepted, 10 for motion 0xB in action 2. */
void func_0058D9D0(DrawObjFull *o, s32 id, f32 start) {
    f32 blend = 0.0f;

    if (o->unk520 != id) {
        if (o->act[0] == 1) {
            if (o->unk520 != 5 && o->unk520 != 6) {
                blend = 20.0f;
            }
        } else if (o->act[0] == 2) {
            if (id == 0xB) {
                blend = 10.0f;
            }
        }
        func_0057CC60(o, id, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* A zone's table entry: its state, then its index into the three tables below. */
typedef struct {
    u8 pad0[5];
    s8 done;            /* 0x05 */
    u8 pad6[0x60 - 6];
    s32 index;          /* 0x60 */
} TableZone;

/* The members of a character that a table entry copies into. */
typedef struct {
    u8 pad0[0xABC];
    f32 vec[3];         /* 0xABC */
    s32 word;           /* 0xAC8 */
} TableTarget;

extern f32 D_007518E0[][4];
extern s32 D_007518EC[][4];
extern u8 D_00751960[][2];

/* Once per zone: copies its table entry's vector and word into the character and publishes the entry's code. */
void func_0058FF80(TableZone *z, TableTarget *who) {
    if (z->done == 0) {
        z->done = 1;
        *(Vec3 *)who->vec = *(Vec3 *)D_007518E0[z->index];
        who->word = D_007518EC[z->index][0];
        publish_actor_pending_interaction_code_candidate(who, D_00751960[z->index][0]);
    }
}

typedef struct {
    u8 pad0[0x60];
    u32 flags;          /* 0x60 */
} FlagZone;

extern DrawObjFull D_00476DD0[];
extern u8 D_0047F4D0[];

/* Whether another active player is in action 1 with step 0xC5 or 0xC8 while the zone's flag bit 0 is set. */
s32 f2_func_005902F0(FlagZone *z, DrawObjFull *self) {
    DrawObjFull *p;

    if (z->flags & 1) {
        for (p = D_00476DD0; (u8 *)p < D_0047F4D0; p++) {
            if (p != self && p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

extern f32 D_00239CCC;
void func_00628840(void *fx);

/* Spawns effect 7 at the point 3 above the floor under pos, lasting 0x5A. */
void func_005B2BF0(f32 *pos) {
    f32 at[3];
    u8 kind;
    Obj250L *fx;

    at[0] = pos[0];
    at[1] = Coll_GetFloorHeight(pos, &kind, 0xFF) + 3.0f;
    at[2] = pos[2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, -1, 7, -1, 0x1A193, func_00628840);
    if (fx != NULL) {
        fx->unk12 = 0x5A;
        fx->unkF0 = D_00239CCC;
    }
}

extern u8 D_0071F59F[];
void update_effect_with_random_yaw(Obj250L *e);

/* Spawns effect 0x5F 424 below o, with the first of its parts shown without bit 16 of its flags. */
void func_005B3640(DrawObjFull *o) {
    f32 at[3];
    Obj250L *fx;
    u32 *part;

    at[0] = o->unk38[0];
    at[1] = o->unk38[1] - 424.0f;
    at[2] = o->unk38[2];
    fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, at, D_0071F59F[0], 0x5F, -1, 0x1A193, update_effect_with_random_yaw);
    if (fx != NULL && fx->parts[0] != NULL) {
        part = fx->parts[0];
        part[1] &= ~0x10000;
    }
}

extern void (*D_00717900[])(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* Starts the actor's state group: sets its flags, takes the owner's state 2 when it has the room's authority and the
   0x13F flag, then runs its state handler and flushes the changed record. */
void func_0055B250(Thing *t) {
    t->unk54A = 0x17;
    t->unk32 = 0;
    t->unkC36 = 0;
    t->unkC94 |= 0x201;
    t->unkBA5 = 1;
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0 && FIELD(t, u8, 0x13F) != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->unk32 = 0xFF;
    }
    D_00717900[t->act[0]](t);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

extern s16 D_0024B0B0;
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);

/* Starts a thing of the state group: turns its matrix to its angles, then makes it live (hp 1, state 1) with its four
   timers cleared, or ends it (state 4, hidden) when it has no hp. */
void func_0055B2F0(Thing *t) {
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    if (t->hp <= 0) {
        t->act[0] = 4;
        t->visible = 0;
    } else {
        t->hp = 1;
        t->act[0] = 1;
        t->visible = 1;
        for (D_0024B0B0 = 0; D_0024B0B0 < 4; D_0024B0B0++) {
            *(s16 *)((u8 *)t + 0xC + D_0024B0B0 * 2) = 0;
        }
        FIELD(t, s32, 0x1D8) = *(s32 *)0x249708;
    }
}

extern s8 D_0023BF4C;
void func_0068C650(void);

/* Copies pos to out, or runs func_0068C650 instead when the flag is set and ref is 50 to 250 above the level at
   0x397214. */
void func_0054B4F0(f32 *pos, f32 *ref, f32 *out) {
    f32 dy;

    if (D_0023BF4C == 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
    } else {
        dy = ref[1] - *(f32 *)0x397214;
        if (dy >= 50.0f && dy <= 250.0f) {
            func_0068C650();
        } else {
            *(Vec3 *)out = *(Vec3 *)pos;
        }
    }
}
