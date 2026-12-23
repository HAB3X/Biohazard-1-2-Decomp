/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_check_saved_pose_f2.c */
/* File 2's tentacle tip: whether it can glide to the pose another player sent. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

void Vec3_Sub();

/* Tells whether the tentacle tip can glide to the pose another player sent: the saved action is 1 with one of the
   first seven steps and the place is more than 10 and less than 500 units away. Keeps the way there, the turn and
   whether it is more than 200 away.
   File 2 only. */
s32 TentacleTip_CheckSavedPose(Thing *t) {
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0;
    f32 d;

    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1];
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}
