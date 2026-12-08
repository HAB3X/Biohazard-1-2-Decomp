/* GAME.BIN (File 1 only): the scripted actor motion tick and the two factor selectors above it. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"

#ifdef NON_MATCHING /* initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion: 21 words differ
                       (the pending track id lands in a2 instead of a1, and the original sign-extends it); 11 attempts.
                       The selectors must be moved here as statics. */
typedef struct {
    u8 pad0[0xA];
    u8 step;            /* 0xA */
    u8 pad0B[0xB43 - 0xB];
    s8 mode;            /* 0xB43 */
    f32 blend;          /* 0xB44 */
    u8 padB48[0xB7C - 0xB48];
    s16 pendingTrack;   /* 0xB7C */
} ScriptedView;

extern u8 D_0048CD00[];
extern u8 D_0048D990[];
extern u8 D_004B9AF0[];

void activate_actor_animation_track_banks(DrawObjFull *o);
void configure_actor_motion_with_node_layout_admission_candidate(f32 blend, DrawObjFull *o, s8 mode);
void advance_actor_motion_with_temporary_node_track_ids_candidate(f32 tick, DrawObjFull *o);
s32 configure_actor_animation_track_candidate(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* Returns the animation speed factor: 1 normally, 0.5 when the actor's flag is set. */
static f32 select_scripted_animation_tick_factor_one_or_half_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 0.5f;
}

/* Returns the blend length factor: 1 normally, 2 when the actor's flag is set. */
static f32 select_scripted_blend_duration_factor_one_or_two_from_b40(DrawObjFull *o) {
    return o->unkB40 == 0 ? 1.0f : 2.0f;
}

/* Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track
   motion. */
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion(DrawObjFull *o) {
    s32 pending;
    ScriptedView *v = (ScriptedView *)o;

    o->unk54A |= 0x17;
    switch (v->step) {
    case 0:
        v->step++;
        o->unk54F = 0x14;
        o->unkBA8 = 1.0f;
        if (o->unkB40 == 1) {
            o->motions[0] = D_0048D990;
        } else {
            o->motions[0] = D_004B9AF0;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        configure_actor_motion_with_node_layout_admission_candidate(v->blend * select_scripted_blend_duration_factor_one_or_two_from_b40(o), o, v->mode);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        advance_actor_motion_with_temporary_node_track_ids_candidate(select_scripted_animation_tick_factor_one_or_half_from_b40(o), o);
        break;
    }
    pending = v->pendingTrack;
    if (pending != 0 && o->unk54D != 1) {
        configure_actor_animation_track_candidate(o, D_0048CD00, (s16)pending, 2, 0.0f, 0.0f);
        v->pendingTrack = 0;
    }
}
#endif
