// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* GAME.BIN (File 2): per-frame updates of two kinds of effects. */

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

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(f32 *at, f32 *size, s32 a);
s16 func_001ADEF0(s32 n);
void func_00620530(Obj250L *e);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
s8 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s16 id, s16 flags);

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
        return;
    }
}

typedef struct {
    s16 id[16];         /* 0x114 */
    void *part[16];     /* 0x134 */
} PartList;

/* Starts an effect on its first frame (copies its offset to its position and picks a random yaw when its flag 0x80 is
   set), then samples all its children each frame until its signed lifetime in unkE runs out and its render work is
   released. */
void sample_effect_children_until_signed_lifetime_expires_with_optional_random_yaw(Obj250L *e) {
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
