// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): per-frame updates of effects: the landing effect, the effects that sample child records, the splash
   that starts where an effect meets the floor, a spinning particle and the pose arc that ends in four landing children. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"

/* The parts of the thing that the landing-effect update reads. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0xCFC - 0x44];
    s16 timer;          /* 0xCFC */
    u8 padCFE[2];
    u8 step;            /* 0xD00 */
} LandingFx;

/* The effect's child records: their ids, then their parts. */
typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    f32 base[3];        /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x098 */
    u8 pad9E[0xC0 - 0x9E];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    f32 off[3];         /* 0x0D8 */
    u8 padE4[0xF0 - 0xE4];
    f32 fade;           /* 0x0F0 */
    u8 padF4[0x214 - 0xF4];
    f32 opacity;        /* 0x214 */
    u8 pad218[0x234 - 0x218];
    s32 spin;           /* 0x234 */
} SpinFx;

typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x008 */
    u8 pad9[0x24 - 9];
    Thing *target;      /* 0x024 */
    void *owner;        /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} PoseFx;

extern f32 D_00239D5C;
extern f32 D_00239CCC;
extern f32 D_00476E08[];

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2;
    u8 kind;            /* 0x003 */
    u8 pad4[4];
    u8 state;           /* 0x008 */
    u8 delay;           /* 0x009 */
    u8 padA;
    u8 flightTime;      /* 0x00B */
    u8 padC[2];
    s16 life;           /* 0x00E */
    s16 age;            /* 0x010 */
    u8 pad12[0x31 - 0x12];
    u8 nparts;          /* 0x031 */
    u8 pad32[0x38 - 0x32];
    Vec3 pos;           /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    u8 pad50[0x90 - 0x50];
    s16 rot[3];         /* 0x090 */
    u8 pad96[0x9A - 0x96];
    s16 yawVel;         /* 0x09A */
    u8 pad9C[0xC0 - 0x9C];
    f32 vel[3];         /* 0x0C0 */
    f32 acc[3];         /* 0x0CC */
    u8 padD8[0xF4 - 0xD8];
    s8 sampled[0x20];   /* 0x0F4 */
    PartList list;      /* 0x114 */
    u8 pad174[0x1F4 - 0x174];
    u8 *def;            /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 pad1FC[4];
    u32 flags;          /* 0x200 */
} DropFx;

/* match: IdU32 is an identity inline; it makes the model pointer load after the node shift. */
static inline u32 IdU32(u32 v) {
    return v;
}

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *at, f32 *size, s32 a);
s16 func_001ADEF0(s32 n);
void func_00620530(Obj250L *e);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s16 id, s16 flags);
s8 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s16 id);
void adjust_child_position_relative_to_camera_candidate(f32 dist, Obj250L *e, void *part);
void flmatGetTrans(f32 *out, const f32 *m);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
void request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(Thing *t, s32 a, f32 *pos);
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *t, s32 kind, f32 *pos);
void flmatInit(f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
void build_render_work_matrix_from_short_angles_and_position_candidate(SpinFx *e);
void func_00346CD0(s16 *angle, f32 *from, f32 *to);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 id, u8 flag);
void func_00548520(void *owner, void *fx, s32 a, s32 b, s32 c);
void func_005524F0(Thing *t, f32 *m, f32 *pos, s16 *rot, s32 a, s32 b);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void request_spatial_actor_sound_in_bank_twelve_candidate(void *owner, s32 a, s32 b);
void add_rotated_local_velocity_to_pose_work_xyz(Obj250L *t);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

/* In step 1 counts its timer down; when it runs out, spawns the surface 0x81 effect 120 units ahead of the thing and
   moves on to step 2. */
void func_0055F130(LandingFx *t) {
    f32 off[3];
    f32 out[3];
    f32 at[3];
    f32 size[3];
    s16 timer;

    switch (t->step) {
    case 0:
        return;
    case 1:
        timer = t->timer - 1;
        t->timer = timer;
        if (timer <= 0) {
            *(Vec3 *)at = *(Vec3 *)t->pos;
            off[0] = 0;
            off[1] = 0;
            off[2] = 120.0f;
            Thing_RotateVector((Thing *)t, off, out);
            at[0] += out[0];
            at[2] += out[2];
            at[1] = -800.0f;
            size[0] = 1.0f;
            size[1] = 1.0f;
            size[2] = 1.0f;
            t->step++;
            spawn_surface81_effect_at_query_height_with_optional_scale_candidate(at, size, 6);
        }
        return;
    case 2:
        break;
    }
}

/* Starts an effect on its first frame (copies its offset to its position and picks a random yaw when its flag 0x80 is
   set), then samples all its children each frame until its signed lifetime in unkE runs out and its render work is
   released. */
void update_effect_with_random_yaw(Obj250L *e) {
    PartList *list;
    s32 i;

    if (e->unk8[0] == 0) {
        e->unk8[0]++;
        e->unk1 = 1;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        if (e->unk23E & 0x80) {
            e->unk92 = func_001ADEF0(1);
            e->unk23E |= 2;
        }
    }
    list = (PartList *)e->partIds;
    if (e->unkE < 0) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    for (i = 0; i < e->nparts; i++) {
        s32 id = list->id[i];

        e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, list->part[i], id, e->unk23E);
    }
    e->unkE -= 2;
    e->unk10 += 2;
}

/* Updates an effect with child records: its first frame takes the owner's value and copies its offset to its position;
   each frame it samples every child (moving one that follows the camera) until its lifetime in unkE runs out, then it
   is released. */
void update_camera_adjusted_effect(Obj250L *e) {
    PartList *list;
    s32 i;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0]++;
        e->unk1 = 1;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)((u8 *)e->unk1F4 + 0x18);
        e->pos.x = e->ofs[0];
        e->pos.y = e->ofs[1];
        e->pos.z = e->ofs[2];
        /* fall through */
    case 1:
        e->unkE -= 2;
        list = (PartList *)e->partIds;
        if (e->unkE < 0) {
            if (e->flags & 0x2000) {
                release_render_work_child_matrix_records_candidate(e);
            }
            func_00620530(e);
            return;
        }
        for (i = 0; i < e->nparts; i++) {
            void *part = list->part[i];
            u8 sampled = sample_child_transform_into_matrix_work_candidate(e, part, list->id[i]);

            e->unkF4[i] = sampled;
            if (sampled != 0) {
                adjust_child_position_relative_to_camera_candidate(15.0f, e, part);
            }
        }
        e->unk10 += 2;
        break;
    case 2:
        break;
    }
}

/* Plays the effect's start sound once, then casts a segment 30 units down from pos onto the floor; on the first hit it
   marks the effect and starts the splash child where the segment ended. */
void func_00547E10(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->unk10 == 0 && e->unk12 != 0) {
        request_actor_bank_twelve_sound_at_explicit_position_when_actor_tags_present(actor, e->unk12, pos);
    }
    if (e->unk8[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->unk50);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (query_grid_b_first_list_with_triangle_segment_hit_candidate(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->unk8[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            create_child_render_work_with_default_callback_tail_adapter_candidate(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->unk8[2] = 1;
        }
    }
}

/* Moves a spinning particle: its rotation, its offset (turned by the spin angle) around the base position, the offset's
   speed and its acceleration; once its delay has run out it fades out and ends. */
void Effect_UpdateSpinParticle(SpinFx *e) {
    f32 m[16];
    f32 rotated[3];
    s32 left;

    e->rot[0] += e->rotVel[0];
    e->rot[1] += e->rotVel[1];
    e->rot[2] += e->rotVel[2];
    flmatInit(m);
    func_00340310(0, e->spin, 0, m);
    flvecApplyMat33(rotated, e->off, m);
    e->pos[0] = e->base[0] + rotated[0];
    e->pos[1] = e->base[1] + rotated[1];
    e->pos[2] = e->base[2] + rotated[2];
    e->off[0] += e->vel[0];
    e->off[1] += e->vel[1];
    e->off[2] += e->vel[2];
    e->vel[0] += e->acc[0];
    e->vel[1] += e->acc[1];
    e->vel[2] += e->acc[2];
    build_render_work_matrix_from_short_angles_and_position_candidate(e);
    left = e->timer - 1;
    e->timer = left;
    if ((s16)left < 0) {
        e->opacity -= e->fade;
        if (e->opacity < 0.0f) {
            e->opacity = 0.0f;
            e->state = 2;
            e->visible = 0;
        }
    }
}

/* Launches a pose effect in an arc toward the selected actor (state 0), then moves it along the arc until it reaches
   the floor (state 1): there it makes a sound, emits four landing children and ends. */
void launch_pose_arc_toward_selected_actor_then_emit_four_landing_children(PoseFx *e) {
    u8 kind;
    s16 angle[4];
    f32 m[16];
    s16 i;

    flmatInit(m);
    switch (e->state) {
    case 0:
        e->state++;
        e->vel[0] = 0;
        e->vel[1] = 15.0f;
        e->vel[2] = -9.0f;
        e->acc[0] = 0;
        e->acc[1] = D_00239D5C;
        e->acc[2] = D_00239CCC;
        func_00346CD0(angle, D_00476E08, e->pos);
        e->rot[1] = angle[1];
        e->rot[0] = 0;
        e->rot[2] = 0;
        attach_contact_descriptor_from_three_banks_to_owner_packet((Thing *)e, 0x1B, 1);
        func_00548520(e->owner, e, 0, 0, 0);
        func_00548520(e->owner, e, 1, 0, 0);
        break;
    case 1:
        add_rotated_local_velocity_to_pose_work_xyz((Obj250L *)e);
        e->vel[1] += e->acc[1];
        e->vel[2] += e->acc[2];
        if (e->vel[2] > 0.0f) {
            e->vel[2] = 0.0f;
            e->acc[2] = 0.0f;
        }
        e->floor = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        if (e->pos[1] <= e->floor) {
            e->state++;
            e->pos[1] = e->floor;
            request_spatial_actor_sound_in_bank_twelve_candidate(e->owner, 7, 0);
            for (i = 0; i < 4; i++) {
                func_005524F0(e->target, e->mtx, e->pos, e->rot, 3, (u8)i);
            }
            e->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(e);
        }
        break;
    }
}

/* Spawns the actor-owned surface effect where the node of the thing's model is, if the floor under it is surface 0x81 (or any
   for mode 1); mat, when given, turns the node's offset first, and scale is copied into the effect's speed. */
void spawn_node_surface_effect(Thing *t, s32 node, f32 *mat, f32 *scale, s32 kind, s32 mode) {
    Vec3 pos;
    Vec3 rot;
    u8 surface;
    Obj250L *e;
    f32 **slot = (f32 **)((node << 2) + IdU32((s32)t->model) + 0x820);

    pos.x = (*slot)[12];
    pos.y = (*slot)[13];
    pos.z = (*slot)[14];
    if (mat != NULL) {
        flvecApplyMat33(&rot.x, *slot, mat);
        pos.x += rot.x;
        pos.y += rot.y;
        pos.z += rot.z;
    }
    if (mode == 0) {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0x81);
    } else {
        pos.y = Coll_GetFloorHeight(&pos.x, &surface, 0xFF);
    }
    if (surface == 0x81 || (mode == 1 && surface != 0xFF)) {
        e = allocate_actor_owned_surface_effect_from_mode_table_candidate(NULL, kind, &pos.x);
        if (scale != NULL) {
            *(Vec3 *)e->unkB4 = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* A particle that waits a random delay, then spins and falls under gravity; an optional sideways flight runs for flightTime
   frames and re-rolls the fall speed when it ends. It is released when its life runs out. */
void update_spinning_fall_effect(DropFx *e) {
    PartList *list;
    s32 i;

    switch (e->state) {
    case 0:
        e->state++;
        e->delay = (u16)func_001ADEF0(1) % 5;
        e->kind = 0x12;
        e->visible = 0;
        e->flags |= 0x8000;
        e->unk1F8 = *(s32 *)(e->def + 0x18);
        e->pos = *(Vec3 *)e->ofs;
        e->rot[2] = 0;
        e->rot[0] = 0;
        e->rot[1] = func_001ADEF0(1);
        e->yawVel = ((u16)func_001ADEF0(1) & 0xFFF) - 0x800;
    case 1:
        if (e->delay != 0) {
            e->delay--;
            return;
        }
        e->state = 2;
        e->visible = 1;
    case 2:
        if (e->life < 0) {
            release_render_work_child_matrix_records_candidate((Obj250L *)e);
            func_00620530((Obj250L *)e);
            return;
        }
        e->rot[1] += e->yawVel;
        e->ofs[1] += e->vel[1];
        e->vel[1] += e->acc[1];
        if (e->flightTime != 0) {
            e->ofs[0] += e->vel[0];
            e->vel[0] += e->acc[0];
            e->ofs[2] += e->vel[2];
            e->vel[2] += e->acc[2];
            if (--e->flightTime == 0) {
                e->vel[1] = (f32)(((u16)func_001ADEF0(1) & 0x3F) + 0x30) / -30.0f;
                e->acc[1] = (f32)((u16)func_001ADEF0(1) & 0x3F) / -300.0f;
            }
        }
        list = &e->list;
        for (i = 0; i < e->nparts; i++) {
            s32 id = list->id[i];

            e->sampled[i] = sample_child_transform_with_flags_and_actor_offsets_candidate((Obj250L *)e, list->part[i], id, 0xA);
        }
        e->life -= 2;
        e->age += 2;
        break;
    }
}
