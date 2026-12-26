// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_change_motion_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: its own Dog_ChangeMotion.

   Games: File 2 only.
   Versions: Japanese. */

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

/* Starts one of the dog's animations ("motions", known by number), from the given frame. Most changes cut straight to
   the new one. It blends over 10 frames: while moving (action 1), except from the two turn-to-target animations (0xC
   and 0xD) and the thrown-back one (0x1A); into 0x25; into 0x14; and into 0x26 or out of 0x25. For the last three it
   also puts two marks on the main animation (what they do is not known yet). From 0x10 into 0x11 it cuts. What
   0x10, 0x11, 0x14, 0x25 and 0x26 show in File 2 is not known yet. An animation that is already playing is not
   restarted: it moves on one frame.
   Called whenever a step starts an animation. Frames are animation frames.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in dog_motion_and_actions.c, with fewer blends.

   Games: File 2 only.
   Versions: Japanese. */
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
            /* put two marks on the main animation (what they do is not known yet) */
            or_primary_motion_track_flags_82(t);
            blend = 10.0f;
        } else if (cur == 0x25 || motion == 0x26) {
            /* put two marks on the main animation (what they do is not known yet) */
            or_primary_motion_track_flags_82(t);
            blend = 10.0f;
        }
        Enemy_StartMotionF2(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}
