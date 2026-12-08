/* GAME.BIN (File 2): per-frame helpers of characters, room items and effect starters. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"

extern u8 D_00387670[];

f32 func_00341860(f32 x);
u16 func_001ADEF0(s32 a);
DrawObjFull *func_0063E0D0(u8 id);
void func_003404F0(f32 *out, f32 *a, f32 *b);
/* The members of a turning thing that the turn functions use. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    s16 unkC;           /* 0x0C */
    s16 timer;          /* 0x0E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 unkCC[3];       /* 0xCC */
    u8 padD8[0xD18 - 0xD8];
    f32 unkD18[3];      /* 0xD18 */
} TurnView;

void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_005B8020(TurnView *t);
s8 tick_actor_animation_tracks_candidate(TurnView *t, f32 speed);
void func_005B9FC0(TurnView *t, s32 a, f32 b);
void activate_actor_animation_track_banks(TurnView *t);
void func_005BA1A0(f32 *v, f32 a, f32 b, f32 c);
extern f32 D_00239D7C;

/* Moves a thing along its two vectors, then, once its animation ends, flips its heading and restarts the track banks. */
void func_005B7F70(TurnView *t) {
    func_003404F0(t->pos, t->pos, t->unkD18);
    func_003404F0(t->unkD18, t->unkD18, t->unkCC);
    func_005B8020(t);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->rot[1] = t->rot[1] + 0x7FFF + 1; /* match: split like this the half turn is two adds, as in the original */
        func_005B9FC0(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        func_005B9AF0(t, 1, 8);
    }
}

f32 Thing_UpdateTargetDistance(Thing *t, void *target);
s16 Thing_GetTargetAngle(Thing *t, void *target);
extern void (*D_00715C60[])(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* Starts a thing's action group: refreshes its distance and direction to its target, runs the action's handler, and
   flags it by whether it still has hp. */
void func_00548740(Thing *t) {
    void *target;

    t->unk54A = 0x17;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC36 = 0;
    target = t->target;
    if (target != NULL) {
        t->unkBD4 = Thing_UpdateTargetDistance(t, target);
        t->unkBD8 = Thing_GetTargetAngle(t, target);
    }
    D_00715C60[t->act[0]](t);
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

extern u8 D_0023BF7C;

/* Enters action state `state`, remembering the previous one; in action 1 it also picks a random variant and wait. */
void func_00548D70(Thing *t, u8 state) {
    t->unkBE8[0] = t->act[0];
    t->act[0] = state;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        t->act[3] = func_001ADEF0(1) & 3;
        *(s16 *)t->unkC = ((t->act[3] >> 1) & 1) + 1;
        t->unkE = (func_001ADEF0(1) % 0x3C + 0x3C) / D_0023BF7C;
    }
    t->unkC36 = 0x18;
}

void func_00551560(Thing *t);
void func_00551360(Thing *t);
s32 get_first_room_owner_with_local_room_fallback_candidate(u16 room);

/* Counts a thing's wait down while this machine owns its room, then restarts it with a random wait (3 to 5 seconds of
   frames, halved when the game runs at double rate). */
void func_005510E0(Thing *t) {
    u8 me;

    t->unk32 = 0xFF;
    func_00551560(t);
    me = D_0048BF60.unk1D;
    if (me == get_first_room_owner_with_local_room_fallback_candidate(FIELD(t, u16, 0x1E2)) && t->act[1] == 0) {
        if (--*(s16 *)t->unk10 < 0) {
            func_00551360(t);
            *(s16 *)t->unk10 = (func_001ADEF0(1) % 0x78 + 0xB4) / D_0023BF7C;
            t->unkC36 = 1;
        }
    }
}

/* Stops a player's movement when it is the local one, not frozen, holding button 1 and within 20 of its target. */
void func_00557760(DrawObjFull *o) {
    DrawObjFull *target;
    f32 dx;
    f32 dz;

    if (o->kind == D_0048BF60.unk1D && !(o->unkBA0 & 0x800000) && (o->ctrl.cur & 1) && o->unkCDC != 0xFF) {
        target = func_0063E0D0(o->unkCDC);
        if (target != NULL) {
            dx = target->unk38[0] - o->unk38[0];
            dz = target->unk38[2] - o->unk38[2];
            if (func_00341860(dx * dx + dz * dz) < 20.0f) {
                FIELD(o, s32, 0x4EC) = 0;
            }
        }
    }
}

s32 func_001AF0A0(void);
void func_0058A830(u8 index);

/* While the scene state at 0x3137BA is 0xF, counts down each active actor of kind 0x2CF7 and triggers it at zero. */
void func_00566DA0(void) {
    s32 i;
    ItemSlot *a;

    if (*(u16 *)0x3137BA == 0xF) {
        a = D_003967D0;
        for (i = 0; i < 256; i++, a++) {
            if (a->active != 0 && (a->flags & 1) && a->unk6 == 0x2CF7) {
                if (a->unk24 > 0) {
                    a->unk24--;
                }
                if (func_001AF0A0() != 0 && a->unk24 == 0) {
                    func_0058A830(i);
                }
            }
        }
    }
}

extern f32 D_00239D44;
void flmatRotZ33(f32 a, f32 *m);

/* The members of a thing that the bone turn uses. */
typedef struct {
    u8 pad0[0x34];
    u8 *model;          /* 0x34 */
    u8 pad38[0xC57 - 0x38];
    u8 count;           /* 0xC57 */
} BoneTurnView;

/* Steps counter 0xC57 up (flag 0) to 10 or down (flag 1) to 0, and turns the model's bone 3 about Z by it. */
void func_0057A790(BoneTurnView *t, s32 down) {
    u8 *bone;

    if (down == 0) {
        if (t->count < 10) {
            t->count++;
        }
        if (t->count > 10) {
            t->count = 10;
        }
    } else {
        if (t->count > 0) {
            t->count--;
        }
        if (t->count == 0xFF) {
            t->count = 0;
        }
    }
    if (t->count > 0) {
        bone = *(u8 **)(t->model + 0x82C);
        flmatRotZ33(D_00239D44 * (u32)t->count, (f32 *)(bone + 0x40));
    }
}

/* One entry of a character kind's motion table (12 bytes): which motion bank, and the start frames of two layers. */
typedef struct {
    s8 bank;            /* 0x00 */
    u8 pad1[7];
    s16 frame1;         /* 0x08 */
    s16 frame0;         /* 0x0A */
} MotEntry;

extern MotEntry *D_006F4B70[];
s32 configure_actor_animation_track_candidate(Thing *t, void *ms, s32 frame, u16 layer);

/* Starts motion idx of the thing's kind on layer `layer`: points the layer at its bank with the entry's start frame. */
void func_0057CD80(Thing *t, s16 idx, s8 layer) {
    MotEntry *table = D_006F4B70[t->kind];
    MotEntry *entry;
    void *bank;
    s32 frame;

    if (table != NULL) {
        entry = &table[idx];
        bank = t->motions[entry->bank];
        t->unk520 = idx;
        if (layer == 0) {
            frame = entry->frame0;
        } else {
            frame = entry->frame1;
        }
        configure_actor_animation_track_candidate(t, bank, frame, layer);
        *(s16 *)((layer << 5) + (s32)t + 0x1F2) = frame;
    }
}

Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life);
void set_render_work_and_children_three_float_parameter_override_candidate(Obj250L *fx, f32 a, f32 b, f32 c);

/* Starts child effect id (see func_005B2910), scaled by scale unless that is 1, and tinted by tint (three values, then a
   strength that is used unless it is 1) when given. */
void func_005B2850(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint) {
    Obj250L *fx;

    fx = func_005B2910(id, m, ofs, life);
    if (fx != NULL) {
        if (scale != 1.0f) {
            fx->unkB4[2] = scale;
            fx->unkB4[1] = scale;
            fx->unkB4[0] = scale;
            fx->unk23E = 4;
        }
        if (tint != NULL) {
            set_render_work_and_children_three_float_parameter_override_candidate(fx, tint[0], tint[1], tint[2]);
            if (tint[3] != 1.0f) {
                fx->unk23E |= 0x100;
                FIELD(fx, f32, 0xA8) = tint[3];
            }
        }
    }
}

extern u32 D_00718828[];
void func_00590010(u8 *req, Thing *t);

/* Finds the pose request of the thing's kind that waits on the key at D_00718828 and marks it ready. */
void func_00590380(Thing *t) {
    u8 *req;
    s32 i;
    u32 key;

    req = D_00387670 + (is_idle() == 1 ? t->kind : 0) * 0xAA0;
    key = D_00718828[0];
    for (i = 0; i < 10; req += 0x110, i++) {
        if (req[0] != 0 && *(u32 *)(req + 0x1C) == key && t->kind == req[0x100]) {
            req[7] = 1;
            func_00590010(req, t);
            return;
        }
    }
}

extern Vec3 D_00718728;
extern Vec3 D_00718738;
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void spawn_surface_effect89(f32 *pos);

/* Drops a marker effect where the point D_00718728 turned by the model's matrix (plus D_00718738) lands, unless the
   thing's own level (0x184) is below the floor there. */
void func_0058DBF0(Thing *t) {
    Vec3 a = D_00718728;
    Vec3 b = D_00718738;
    u8 kind;

    flvecApplyMat33_2((f32 *)&a, *(f32 **)((u8 *)t->model + 0x850));
    func_003404F0((f32 *)&a, (f32 *)&a, (f32 *)(*(u8 **)((u8 *)t->model + 0x850) + 0x30));
    func_003404F0((f32 *)&b, (f32 *)&b, (f32 *)&a);
    if (!(FIELD(t, f32, 0x184) < Coll_GetFloorHeight((f32 *)&b, &kind, 0xFF))) {
        spawn_surface_effect89((f32 *)&a);
    }
}

void ItemSlot_MakeArea(void *rec);
DrawObjFull *func_00651300(s32 n);
extern DrawObjFull D_00476DD0[];

/* Places a room item on its owner (a player, or the one func_00651300 finds), 90 above it, and makes it an area. */
void func_00588650(u8 slot) {
    ItemSlot *rec = &D_003967D0[slot];
    DrawObjFull *owner;

    if (rec->active != 0 && rec->owner != 0) {
        if (rec->owner < 5) {
            owner = &D_00476DD0[rec->owner - 1];
        } else {
            owner = func_00651300(rec->owner - 5);
        }
        if (owner != NULL) {
            *(Vec3 *)rec->pos = *(Vec3 *)owner->unk38;
            rec->pos[1] += 90.0f;
        }
        rec->unk2C = 9;
        ItemSlot_MakeArea(rec);
    }
}

/* A task that plays a sound once triggered, with an event flag bit that ends it. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 flag;           /* 0x00C: the event flag bit that ends it */
    s16 wait;           /* 0x00E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} FlagSoundFx;

extern u32 D_0048AD90[];
void request_scenario_remapped_bank_two_sound_with_optional_position_candidate(f32 *pos, s32 id);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

/* Plays sound 0x36 when triggered (at most every 15 frames) and ends when its event flag bit is set. */
void func_005540D0(FlagSoundFx *fx) {
    s16 id;
    u32 word;

    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        fx->wait = 0;
        break;
    }
    if (fx->wait > 0) {
        fx->wait--;
    }
    if (fx->wait <= 0 && fx->trigger != 0) {
        fx->trigger = 0;
        request_scenario_remapped_bank_two_sound_with_optional_position_candidate(fx->pos, 0x36);
        fx->wait = 0xF;
    }
    id = fx->flag;
    word = D_0048AD90[id >> 5];
    if (word & (1 << (id & 0x1F))) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

extern u8 D_0023BF7C;

/* Sets up a thing's wait: in action 1 step 0 a random variant (1 to 3) and a long random wait, in step 1 a coin toss. */
void func_0056A380(Thing *t) {
    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            *(s16 *)t->unkC = func_001ADEF0(1) % 3 + 1;
            t->unkE = (func_001ADEF0(1) % 0x78 + 0x12C) / D_0023BF7C;
            break;
        case 1:
            t->act[3] = func_001ADEF0(1) & 1;
            break;
        }
    }
}

Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
Obj250L *create_render_work_for_resolved_resource_candidate(s32 id);
void update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes(Obj250L *e);
void func_00563A60(Obj250L *e);
void func_00341EB0(void *e);
u16 func_001ADEF0(s32 a);
extern u8 D_0071F5AD[];
extern u8 D_0071F5C7[];
extern u8 D_0071F5D2[];

/* Starts effect 0x6D at pos, and a second effect made from resource 0x75 (kind 0x35) with a random wait of up to 9. */
void f2_func_005B3980(f32 *pos) {
    Obj250L *fx;

    create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, D_0071F5AD[0], 0x6D, 0, 0x1A193,
        update_delayed_sampled_effect_with_restart_release_or_hold_completion_modes);
    if ((fx = create_render_work_for_resolved_resource_candidate(0x75)) != NULL) {
        fx->unk0 = 1;
        fx->unk1 = 0;
        fx->update = func_00563A60;
        fx->draw = func_00341EB0;
        fx->kind = 0x35;
        fx->pos = *(Vec3 *)pos;
        fx->unkC = fx->unkE = func_001ADEF0(1) % 10;
    }
}

/* Starts three effects around pos: one 30 above it (0x87) and two at it (0x92), the last held for 3 frames. */
void func_005B3E80(f32 *pos) {
    Vec3 high;
    Obj250L *fx;

    high = *(Vec3 *)pos;
    high.y += 30.0f;
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, (f32 *)&high, D_0071F5C7[0], 0x87, 0, 0x1A193);
    create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, D_0071F5D2[0], 0x92, 0, 0x1A193);
    fx = create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, pos, D_0071F5D2[0], 0x92, 0, 0x1A193);
    if (fx != NULL) {
        fx->unkC = 3;
    }
}

/* Moves a thing along its two vectors and spins it; when the spin time is up, goes to the next step with both vectors
   cleared. */
void func_005B7EA0(TurnView *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    func_003404F0(t->pos, t->pos, t->unkD18);
    func_003404F0(t->unkD18, t->unkD18, t->unkCC);
    func_005B8020(t);
    t->rot[0] = t->rot[0] + t->rotVel[0];
    if (--t->timer <= 0) {
        t->act[2]++;
        t->rot[0] = 0;
        func_005BA1A0(t->unkCC, 0.0f, D_00239D7C, 0.0f);
        func_005BA1A0(t->unkD18, 0.0f, 0.0f, 0.0f);
        func_005B9FC0(t, 0xC, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

extern u32 D_006E5940[][0x11];
void Char_SaveStart(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 a);

/* Puts a character into action 2 (step 1, or 9 after a pose pitch for a weapon of class 2) when it is the local
   player or a type 1 thing. */
void func_00557680(DrawObjFull *o) {
    if (o->kind == D_0048BF60.unk1D || o->type == 1) {
        if (!(D_006E5940[(u16)o->unkCA8][0] & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* A room item as the check below sees it: only its kind. */
typedef struct {
    u8 pad0[6];
    u16 kind;           /* 0x06 */
} KindView;

s32 func_0058AC30(u8 room, s32 id);

/* Whether the room item of this kind still applies to the character: its count in the character's room is under the
   limit for kinds 0xA0 and 0x2B02, over zero for 0x2CF4, and the character is not in status bit 24. Other kinds always. */
s8 func_005870F0(KindView *actor, DrawObjFull *who) {
    switch (actor->kind) {
    case 0x2CF4:
        if ((s8)func_0058AC30(FIELD(who, u8, 0x1E2), 0x2CF7) > 0) {
            return 0;
        }
        break;
    case 0x2B02:
        if ((s8)func_0058AC30(FIELD(who, u8, 0x1E2), 0x2B01) >= 10) {
            return 0;
        }
        break;
    case 0xA0:
        if ((s8)func_0058AC30(FIELD(who, u8, 0x1E2), 0xA1) >= 10) {
            return 0;
        }
        break;
    default:
        return 1;
    }
    return !(who->unkBA0 & 0x1000000);
}


void decrement_actor_c2e_timer_when_global_tick_bit_is_set_candidate(Thing *t);
s32 func_00562710(Thing *t);
void func_00562600(Thing *t);
extern void (*D_00717C20[])(Thing *t);
extern u8 D_00717C58[];
void enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(Thing *t);
void func_00577870(Thing *t, u8 *tbl, f32 *v);

/* Starts a thing's action group: flags it, ticks its timer, handles the pending request (running func_00562600 for
   request 1), runs the action's handler, queues its render work and flushes the changed record. */
void func_00561940(Thing *t) {
    u8 req;

    t->unk54A = 0x13;
    t->unkBA5 = 1;
    t->unk32 = 0;
    t->unkC36 = 0;
    decrement_actor_c2e_timer_when_global_tick_bit_is_set_candidate(t);
    if (FIELD(t, u8, 0x13F) != 0) {
        req = func_00562710(t);
        if (req != 0) {
            if (req == 1) {
                func_00562600(t);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    D_00717C20[t->act[0]](t);
    enqueue_work_pointer_with_tags2_7_when_54a_bit4_clear_candidate(t);
    func_00577870(t, D_00717C58, (f32 *)((u8 *)t + 0xCF0));
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->unkC36);
}

/* The parts of a falling task that func_00553FE0 uses. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallTask;

void func_005B3640(FallTask *t);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 id, s32 a);

/* Drops a task by 51 a frame (starting the splash effect on its first frame); when it goes below the floor under it,
   moves its owner there for a sound, puts the owner back, and ends. */
void func_00553FE0(FallTask *t) {
    Thing *owner = t->owner;
    u8 kind;

    switch (t->state) {
    case 0:
        t->state++;
        func_005B3640(t);
    case 1:
        t->pos[1] -= 51.0f;
        t->floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (t->pos[1] < t->floor) {
            *(Vec3 *)owner->pos = *(Vec3 *)t->pos;
            request_spatial_actor_sound_in_bank_twelve_candidate(owner, 1, 0);
            *(Vec3 *)owner->pos = *(Vec3 *)owner->prevPos;
            t->state++;
            t->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(t);
        }
        break;
    }
}



void ItemSlot_UseUp(u8 i);


