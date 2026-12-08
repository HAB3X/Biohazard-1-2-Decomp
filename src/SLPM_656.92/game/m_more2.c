/* GAME.BIN, File 2: action handlers and dispatchers between 0x5C0000 and 0x640000, part 12. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"

/* A relocation record: a heading and a position in whole units. */
typedef struct RelocDesc {
    u8 pad0[2];
    u16 yaw; /* 0x02 */
    s32 x; /* 0x04 */
    s32 y; /* 0x08 */
    s32 z; /* 0x0C */
} RelocDesc;

/* A character's start position: whole-unit coordinates and heading. */
typedef struct SpawnPoint {
    s32 x; /* 0x00 */
    s32 z; /* 0x04 */
    s32 yaw; /* 0x08 */
    u8 pad0C[0x14 - 0x0C];
    s32 y; /* 0x14 */
    u8 pad18[0x20 - 0x18];
} SpawnPoint;


extern ActorD D_00476DD0[];
extern RenderWork *D_24AF94;
extern SpawnPoint D_48EC70[];
extern f32 D_24918C;
extern s32 D_24AFC8;
extern u32 D_24AFCC;
extern u8 D_00386310[];
extern u8 D_0048AC10[];
extern u8 D_004912BD[];
extern u8 D_0071A05A[];
extern u8 func_00343330[];
extern void (*jtbl_0071CCE0[])(ActorD *a);
extern void (*jtbl_0071CF50[])(ActorD *a);
extern void (*jtbl_0071F708[])(ActorD *a);

void Char_ClearStart(ActorD *a);
void add_matrix_translation_xyz(Mat44 *m, f32 x, f32 y, f32 z);
void adjust_child_position_relative_to_camera_candidate(f32 dist, RenderWork *rw, RenderChild *part);
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
RenderWork *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void EffectChild_Update(RenderWork *rw);
void enqueue_callback_work_by_camera_distance(void *fn, void *a, void *b);
void enqueue_callback_work_by_explicit_order(void *fn, void *a, s32 b);
void flMemcpy(void *dst, const void *src, s32 n);
void flmatCopy(Mat44 *dst, Mat44 *src);
void func_00620530(RenderWork *p);
void func_00628840(RenderWork *rw);
s32 func_00633B30(ActorD *a);
s32 get_first_room_owner(u16 slot);
RelocDesc *lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(u16 room, u16 variant, s32 slot);
void release_render_work_child_matrix_records_candidate(RenderWork *e);
void request_class0_actor_sound(ActorD *a, s32 id);
s8 sample_child_transform_into_matrix_work_candidate(RenderWork *rw, RenderChild *part, s16 id);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 x, s32 y);

/* Waits hidden: step 0 hides the actor; step 1, once this machine owns the room and the actor's slot byte is 0xFF, looks up a relocation record for the room, variant and the
actor's byte at 0xBCD and moves the actor there, otherwise sets step 0xFF. */
void relocate_actor_to_room_record(ActorD *a) {
    RelocDesc *d;
    s32 slot;

    a->unk546 |= 5;
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->visible = 0;
        a->unkC4C = 0;
        break;
    case 1:
        if (D_004912BD[0] == get_first_room_owner(a->unk1E2) &&
            D_00386310[a->unkBB0] == 0xFF) {
            d = lookup_record_relocation_descriptor_by_two_keys_and_slot_candidate(a->unk1E2, *(u16 *)0x3137BE, a->unkBCD);
            if (d != NULL) {
                a->pos[0] = d->x;
                a->pos[1] = d->y;
                a->pos[2] = d->z;
                a->rot[1] = d->yaw;
                a->unkC48 = 4;
                slot = a->unkBB0;
                D_0071A05A[slot * 0x60] = 4;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 4);
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 3);
                return;
            }
            a->act[2] = 0xFF;
        }
        break;
    }
}

/* Runs the handler for the actor's current step. */
void dispatch_step_5E68A0(ActorD *a) {
    jtbl_0071CCE0[a->act[1]](a);
}

/* Clears the actor's 0xC4A byte and runs the handler for its current step. */
void dispatch_step_5ED640(ActorD *a) {
    a->unkC4A = 0;
    jtbl_0071CF50[a->act[1]](a);
}

/* In step 0 sets the frame count at 0xCE5 to 30 and the actor's value at 0x12 to 15 or 30 by the 30-frames option. */
s32 init_actor_frame_counts(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->unkCE5 = 0x1E;
        a->unk12 = *(u8 *)0x3137AC ? 0xF : 0x1E;
    }
    return 0;
}

/* Queues every visible render work of list bank one for drawing: by explicit order when its flag 0x10000 is set, otherwise by camera distance at its position (shifted by its
parent's matrix when it has one). */
void queue_render_works_bank_one(void) {
    RenderWork *rw;
    f32 pos[4];
    Mat44 mat;

    rw = D_24AF94;
    if (rw != NULL) {
        f32 *mx = &mat.m[3][0];
        f32 *my = &mat.m[3][1];
        f32 *py = &pos[1];
        f32 *mz = &mat.m[3][2];
        f32 *pz = &pos[2];
        f32 *pw = &pos[3];

        do {
            if (rw->active != 0 && rw->visible != 0) {
                if (rw->unk1F0 != NULL) {
                    flmatCopy(&mat, (Mat44 *)rw->unk1F0);
                    add_matrix_translation_xyz(&mat, rw->pos[0], rw->pos[1], rw->pos[2]);
                    pos[0] = *mx;
                    *py = *my;
                    *pz = *mz;
                } else {
                    pos[0] = rw->pos[0];
                    *py = rw->pos[1];
                    *pz = rw->pos[2];
                }
                *pw = 1.0f;
                if (rw->flags & 0x10000) {
                    enqueue_callback_work_by_explicit_order(func_00343330, rw, 0);
                } else {
                    enqueue_callback_work_by_camera_distance(func_00343330, rw, pos);
                }
            }
            rw = rw->next;
        } while (rw != NULL);
    }
}

/* Render work that picks a random quarter-turn angle on its first tick, counts down, samples each child's transform and sets the angle on the marked child. */
void update_random_angle_effect(RenderWork *rw) {
    s16 left;
    u8 sampled;
    RenderChild **list;
    RenderChild *child;
    s32 i;

    if (rw->state == 0) {
        rw->state = 1;
        rw->visible = 1;
        rw->unk1F8 = (s32)rw->unk1F4->data;
        rw->unk9C = (func_001ADEF0(1) & 0xF) << 12;
        rw->unkC = rw->unk204 == 0x32;
    }
    left = rw->unkE - 2;
    rw->unkE = left;
    list = rw->list;
    if (left < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = sample_child_transform_into_matrix_work_candidate(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0 && rw->unkC == i) {
            child->unk34 = rw->unk9C;
        }
    }
    rw->unk10 += 2;
}

/* Render work that stays hidden for its start delay, then counts down and samples each child's transform, shifting the child positions that were sampled by the work's 0xF0 value.
*/
void tick_child_rotation_effect(RenderWork *rw) {
    RenderChild **list;
    RenderChild *child;
    s16 delay;
    u8 sampled;
    s32 i;

    if (rw->state == 0) {
        delay = rw->unkC - 1;
        rw->unkC = delay;
        if (delay > 0) {
            rw->visible = 0;
            return;
        }
        rw->state++;
        rw->visible = 1;
    }
    rw->unkE -= 2;
    list = rw->list;
    if (rw->unkE < 0) {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
        return;
    }
    for (i = 0; i < rw->count; i++) {
        child = list[i + 8];
        sampled = sample_child_transform_into_matrix_work_candidate(rw, child, *((s16 *)list + i));
        rw->unkF4[i] = sampled;
        if (sampled != 0) {
            adjust_child_position_relative_to_camera_candidate(rw->unkF0, rw, child);
        }
    }
    rw->unk10 += 2;
}

/* Render work that on its first update picks its start mode and sound from the owner's class, then keeps its offset at the owner's point 0x1F0 and runs the delayed sound step. */
void follow_parent_anchor(RenderWork *rw) {
    ActorD *owner = rw->unk28;

    if (rw->unkB == 0) {
        if (owner != NULL) {
            rw->unkB = 1;
            if (rw->unk24->type == 0) {
                rw->unk4 = 1;
                rw->unk23C = 4;
            } else {
                rw->unk4 = 3;
                rw->unk23C = 7;
            }
            rw->unk12 = 0x18;
            rw->unkE -= 2;
            rw->unk10 += 2;
        } else {
            release_render_work_child_matrix_records_candidate(rw);
            func_00620530(rw);
            return;
        }
    }
    *(Vec3 *)rw->ofs = *(Vec3 *)((u8 *)owner + 0x1F0);
    EffectChild_Update(rw);
}

/* Render work that, while its owner is flagged, in this room and not above its floor mark, creates effect 7 at the owner's floor every 30 to 37 ticks and plays sound 0x16; it ends
when the owner is gone. */
void tick_owner_floor_effect(RenderWork *rw) {
    ActorD *owner = rw->unk24;
    RenderWork *fx;
    s16 left;
    f32 pos[3];

    if (owner != NULL && (owner->unkBB8.word & 2) != 0) {
        if ((func_00633B30(owner) & 0xFF) != 0 && owner->unk1E2 == *(u16 *)0x3137BC && (owner->unk188 != 1 || !(owner->pos[1] <= owner->unk184))) {
            left = rw->unkC - 1;
            rw->unkC = left;
            if (left < 0) {
                pos[0] = owner->pos[0];
                pos[2] = owner->pos[2];
                pos[1] = owner->unk170 + 5.0f;
                fx = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, -1, 7, -1, 0x1A193, func_00628840);
                if (fx != NULL) {
                    fx->unk12 = 0x5A;
                    fx->unkF0 = D_24918C;
                }
                rw->unkC = (func_001ADEF0(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        release_render_work_child_matrix_records_candidate(rw);
        func_00620530(rw);
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its 0xCE4 to 0xCE7 bytes. */
void dispatch_step_62D530(ActorD *a) {
    a->unk546 |= 5;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F708[a->act[1]](a);
}

/* Loads the table of start positions and places every active actor that has not started yet at the position and heading its slot names. */
void load_spawn_table_and_place_actors(s32 *table) {
    u8 i;
    ActorD *actor;
    u8 *entry;
    SpawnPoint *spawn;
    u8 *started;

    D_24AFC8 = table[0];
    flMemcpy(D_48EC70, &table[1], D_24AFC8 << 5);
    for (i = 0; (u32)i < D_24AFCC; i++) { /* match: the cast keeps the loop test on the unsigned count */
        actor = &D_00476DD0[i];
        if (actor->active != 0) {
            entry = &D_0048AC10[i * 3];
            started = &entry[0x280];
            if (entry[0x280] == 0 && (actor->unkBB8.word & 0x1F0) == 0) {
                spawn = &D_48EC70[entry[0x282]];
                actor->pos[0] = spawn->x;
                actor->pos[1] = spawn->y;
                actor->pos[2] = spawn->z;
                actor->rot[0] = 0;
                actor->rot[1] = spawn->yaw;
                actor->rot[2] = 0;
                *started = 1;
                actor->unkBBC.word |= 1;
                Char_ClearStart(actor);
            }
        }
    }
}
