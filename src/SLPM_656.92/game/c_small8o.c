/* GAME.BIN (File 2): per-frame motion of thrown things and falling effects. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "game.h"

void flmatInit(f32 *m);
void func_00340210(s16 rx, s16 ry, s16 rz, Mat44 *m);
void build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(s16 rx, s16 ry, s16 rz, Mat44 *m);
void flvecApplyMat33(f32 *out, f32 *v, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);

/* The parts of a moving thing that the step uses. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    u8 padC[0x38 - 0xC];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x50 - 0x44];
    f32 mtx[16];        /* 0x50 */
    s16 rot[3];         /* 0x90 */
    u8 pad96[0xD8 - 0x96];
    f32 velocity[3];    /* 0xD8 */
    f32 push[3];        /* 0xE4 */
} StepView;

/* Moves a thing by its velocity turned to its heading plus its push (both then cleared), and copies the new position
   into its matrix. */
void func_005BA330(StepView *t) {
    f32 *m = t->mtx;
    f32 turned[3];

    flmatInit(m);
    if (t->act[0] == 2) {
        func_00340210(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    } else {
        build_variant_e_rotation_from_three_unsigned_turn_angles_candidate(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    }
    flvecApplyMat33(turned, t->velocity, m);
    t->pos[0] = t->pos[0] + (turned[0] + t->push[0]);
    t->pos[1] = t->pos[1] + (turned[1] + t->push[1]);
    t->pos[2] = t->pos[2] + (turned[2] + t->push[2]);
    t->velocity[2] = 0.0f;
    t->velocity[1] = 0.0f;
    t->velocity[0] = 0.0f;
    t->push[2] = 0.0f;
    t->push[1] = 0.0f;
    t->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* The effect's child records: their ids, then their parts. */
typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

void func_00620530(Obj250L *e);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s16 id, s16 flags);

/* Moves a falling effect by its velocity and keeps its follow-up point; ends it (and its children) when its owner is
   hidden or the effect reaches the owner's floor level, otherwise samples its children and ages it by 2. */
void func_0055FD20(Obj250L *e) {
    Obj250L *owner = e->target;
    PartList *list;
    s32 i;

    func_003404F0((f32 *)&e->pos, (f32 *)&e->pos, (f32 *)((u8 *)e + 0xC0));
    FIELD(e, f32, 0xC4) += FIELD(e, f32, 0xD0);
    *(Vec3 *)e->ofs = e->pos;
    if (owner->unk1 == 0 || e->pos.y <= FIELD(owner, f32, 0x170)) {
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
        return;
    }
    if (e->unkE >= 0) {
        list = (PartList *)e->partIds;
        for (i = 0; i < e->nparts; i++) {
            s32 id = list->id[i];

            e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, list->part[i], id, e->unk23E);
        }
        e->unkE -= 2;
        e->unk10 += 2;
    }
}
