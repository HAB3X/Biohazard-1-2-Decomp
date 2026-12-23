/* BOTH GAMES | game > player > scripted_actor_motion.c */
/* A scripted actor's motion: started on its first step, advanced after. */

#include "common.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "thing.h"
#include "ver.h"
#include "gamedecl.h"
#include "vu0.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "scripted_actor_motion_decls.h"

s32 Actor_StartMotionTrack(DrawObjFull *o, void *ms, s32 motion, u16 layer, f32 start, f32 blend);

/* A scripted actor as its motion step sees it. */
typedef struct {
    u8 pad0[0xA];
    u8 step;            /* 0xA */
#ifdef VERSION_F2 /* File 2's actors have 0x18 more bytes before these */
    u8 pad0B[0xB5B - 0xB];
    s8 mode;            /* 0xB5B */
    f32 blend;          /* 0xB5C */
    u8 padB60[0xB94 - 0xB60];
    s16 pendingTrack;   /* 0xB94 */
#else
    u8 pad0B[0xB43 - 0xB];
    s8 mode;            /* 0xB43 */
    f32 blend;          /* 0xB44 */
    u8 padB48[0xB7C - 0xB48];
    s16 pendingTrack;   /* 0xB7C */
#endif
} ScriptedView;

/* Starts a scripted actor's motion on its first step and advances it afterwards, applying a pending second track
   motion.
   Both games. */
void Char_StepScriptedMotion(DrawObjFull *o) {
    s32 pending;
    ScriptedView *v = (ScriptedView *)o;

    o->moveFlags |= 0x17;
    switch (v->step) {
    case 0:
        v->step++;
        o->motionKind = 0x14;
        o->motionSpeed = 1.0f;
        o->motions[0] = o->unkB40 == 1 ? D_0048D990 : D_004B9AF0;
        o->rootMove[0] = 0;
        o->rootMove[1] = 0;
        o->rootMove[2] = 0;
        configure_actor_motion_with_node_layout_admission_candidate(v->blend * Char_BlendTimeFactor(o), o, v->mode);
        Actor_SetTrackRestartMarks(o);
        break;
    case 1:
        advance_motion_with_temp_track_ids(Char_MotionSpeedFactor(o), o);
        break;
    }
    pending = v->pendingTrack;
    if (pending != 0 && o->form != 1) {
        Actor_StartMotionTrack(o, D_0048CD00, (s16)pending, 2, 0.0f, 0.0f);
        v->pendingTrack = 0;
    }
}
