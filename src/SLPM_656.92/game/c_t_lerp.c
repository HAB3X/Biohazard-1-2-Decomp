#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

void func_3404F0(f32 *out, f32 *a, f32 *b);
void activate_actor_animation_track_banks(DrawObjFull *o);
typedef struct {
    u8 pad0[0xCBC];
    f32 savedPos[3];    /* 0xCBC */
    f32 delta[3];       /* 0xCC8 */
    s16 count;          /* 0xCD4 */
    s16 savedYaw;       /* 0xCBE */
    s16 turn;           /* 0xCC0 */
    u8 saved[4];        /* 0xCC2 */
    s16 savedC;         /* 0xCC6 */
    s16 savedE;         /* 0xCC8 */
    u8 flag;            /* 0xCCA */
} ActorLerp;
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(DrawObjFull *o, s32 id, f32 blend);

/* Everyone has seen the message to its end (offline: we have). */
void interpolate_received_actor_transform_over_twenty_ticks_and_restore_command_state_candidate(DrawObjFull *o) {
    ActorLerp *l = (ActorLerp *)o;

    o->unk54A = 5;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 7, 0.0f);
            activate_actor_animation_track_banks(o);
        } else {
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(o, 5, 0.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        func_3404F0((f32 *)((u8 *)o + 0x38), l->delta, (f32 *)((u8 *)o + 0x38));
        o->unk92 = o->unk92 + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)o->unk38 = *(Vec3 *)l->savedPos;
            o->unk92 = l->savedYaw;
            o->act[0] = l->saved[0];
            o->act[1] = l->saved[1];
            o->act[2] = l->saved[2];
            o->act[3] = l->saved[3];
            o->unkC = l->savedC;
            o->unkE = l->savedE;
        }
        break;
    }
}
