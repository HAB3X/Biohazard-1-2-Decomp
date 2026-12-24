/* BOTH GAMES | game > enemies > rusted rods > rusted_rods_hold_motion.c */
/* Cluster of rusted steel rods (type 56): the step that plays the rods' motion while the thing that spawned them is
   shown. */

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

typedef struct {
    f32 speed;
    u8 unk4[8];
} ActorSpeed;
extern ActorSpeed gEnemySpeeds[];
extern s8 *gRustedRodsOwner;

void start_motion_on_unmarked_tracks(void *t, s16 motion, u32 blend,
                                                                                         f32 start);

/* While the thing that spawned the rods is shown, plays motion 2 at its speed; otherwise hides the rods and starts
   action 5.
   Both games. */
void RustedRods_PlayHoldMotionStep(Thing *t) {
    if (gRustedRodsOwner[1] == 0) {
        t->act[0] = RUSTED_RODS_ACT_HIDE;
        t->visible = 0; /* not drawn */
    } else {
        /* match: a switch with a default gives the original's beq / b layout for the step test */
        switch (t->act[1]) {
        case 0:
            t->act[1]++;
            start_motion_on_unmarked_tracks(t, 2, 0, 0.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
            break;
        default:
            Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
            break;
        }
    }
}
