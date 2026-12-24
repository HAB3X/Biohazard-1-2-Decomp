// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_change_motion_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: Dog_ChangeMotion, its own version. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "giant_spider_decls.h"
#include "enums/act_dog.h"

/* File 2's version of the function that starts a motion. It blends into the new motion over 10 frames in action 1
   (except from motions 0xC, 0xD and 0x1A), when the new motion is 0x25, and when it is 0x14, 0x26 or comes after
   0x25; for those last three it also sets a flag on the animation tracks. A motion that is playing already plays on.
   File 2 only. */
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == DOG_ACT_RUN_MOVE_ACTION_F2 && cur != 0x1A && cur != 0xD && cur != 0xC) {
            blend = 10.0f;
        } else if (cur == 0x10 && motion == 0x11) {
            blend = 0.0f;
        } else if (motion == 0x25) {
            blend = 10.0f;
        } else if (motion == 0x14) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(t);
            blend = 10.0f;
        } else if (cur == 0x25 || motion == 0x26) {
            /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
            or_primary_motion_track_flags_82(t);
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}
