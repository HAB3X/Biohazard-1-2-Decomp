/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_glide_and_die_f2.c */
/* The tentacle tip (enemy type 55), File 2: its glide to the place another player's machine sent, and its two deaths.
   File 1's copies are in tentacle_tip_hide_and_glide_f1.c and tentacle_tip_motions.c.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "room_model_keys.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "cam_height_step.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "partner_ai_file2.h"
#include "player_movement.h"
#include "enemy_splash.h"
#include "motionm.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "tentacle_tip.h"

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
/* The part of the enemy that holds a glide: where to end up, how far to go, and the step to go back to after it.
   Online, another machine's update fills it in. */
typedef struct {
    u8 pad0[0xCBC];
    f32 savedPos[3];    /* 0xCBC */
    f32 delta[3];       /* 0xCC8 */ /* how far to move in all, then each frame */
    s16 count;          /* 0xCD4 */ /* frames left */
    s16 savedYaw;       /* 0xCD6 */
    s16 turn;           /* 0xCD8 */ /* how far to turn in all, then each frame */
    u8 saved[4];        /* 0xCDA */ /* the action, step, piece and variant to go back to */
    s16 savedC;         /* 0xCDE */ /* a second timer to put back */
    s16 savedE;         /* 0xCE0 */ /* timer1 to put back */
    u8 flag;            /* 0xCE2 */ /* not 0: crawl while gliding; 0: idle */
} ActorLerp;

/* Action 1, step 7 (File 2): the tentacle tip glides for 20 frames to the place and heading another player's machine
   sent, so it does not jump there. Then it goes back to the step it was in.

   When the game runs it: once a frame in that step. In: t, the tentacle tip. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_GlideToSentPose(Thing *t) {
    ActorLerp *l = (ActorLerp *)t;

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        /* Piece 0: split the move and the turn into 20 equal parts, and start crawling or idling. */
        t->act[2]++; /* on to the next piece */
        l->count = 0x14;
        l->delta[0] /= l->count;
        l->delta[1] /= l->count;
        l->delta[2] /= l->count;
        l->turn /= l->count;
        if (l->flag != 0) {
            Variant_KeepOrPickMotion(t, 2, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else {
            Variant_KeepOrPickMotion(t, 1, 0.0f);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        /* Piece 1: one part of the move and the turn each frame. On the last frame, stand exactly on the sent place and
           go back to the saved step and timers. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, l->delta, t->pos);
        t->rot[1] = t->rot[1] + l->turn;
        if (--l->count <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)l->savedPos;
            t->rot[1] = l->savedYaw;
            t->act[0] = l->saved[0];
            t->act[1] = l->saved[1];
            t->act[2] = l->saved[2];
            t->act[3] = l->saved[3];
            *(s16 *)t->unkC = l->savedC;
            t->timer1 = l->savedE;
        }
        break;
    }
}

/* Action 4, step 0 (File 2): the tentacle tip dies from a strong hit. It plays animation 0xA with its death effects and
   sound 0xC, then fades out (step 3).

   When the game runs it: once a frame in that step. In: o, the tentacle tip. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_DieMotionA(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xA, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74((DrawObjFull *)o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}

/* Action 4, step 1 (File 2): the tentacle tip dies from a weaker hit. As TentacleTip_DieMotionA, with animation 0xB.

   When the game runs it: once a frame in that step. In: o, the tentacle tip. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_DieMotionB(Thing *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(o, 0xB, 0.0f);
        Enemy_ForgetTargets(o);
        spawn_linked_effects_72_73_74((DrawObjFull *)o);
        request_spatial_actor_sound_bank12(o, 0xC, 0);
        o->hp = 0; /* no health left */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            TentacleTip_StartActionSavingOld(o, 4, 3);
        }
        break;
    }
}
