/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_hold_motion.c */
/* The rusted steel rods (enemy type 56): action 4, where the rods hold one animation while the Queen Leech is in its
   own action 4.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"
#include "gamma_hunter_f1.h"
#include "enums/act_rusted_rods.h"

/* One row of the table of enemy speeds: how fast this kind of enemy plays its animations. */
typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;
extern ActorSpeed gEnemySpeeds[];
extern s8 *gRustedRodsOwner; /* the Queen Leech; gRustedRodsOwner[1] is its
                                    "drawn" switch (Actor.visible, read as its second byte) */

void start_motion_on_unmarked_tracks(void *t, s16 motion, u32 blend,
                                                                                         f32 start);

/* Action 4: the rods play animation 2 for as long as the Queen Leech is drawn.

   What the player sees: the rods play one animation over and over; when the Queen Leech is no longer drawn, they
   vanish.
   When the game runs it: once a frame while the rods are in action 4.
   In: t, the rods. Out: nothing.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void RustedRods_HoldMotion(Thing *t) {
    if (gRustedRodsOwner[1] == 0) {
        t->act[0] = RUSTED_RODS_ACT_HIDE;
        t->visible = 0; /* not drawn */
    } else {
        /* Step 0 starts the animation; every later frame moves it on. Code note: written as a switch with a default
           so the rebuilt code tests the step the same way as the original (match: a switch with a default gives the
           original's beq / b layout for the step test). */
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            start_motion_on_unmarked_tracks(t, 2, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        default:
            /* move the animation on by one frame */
            Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
            break;
        }
    }
}
